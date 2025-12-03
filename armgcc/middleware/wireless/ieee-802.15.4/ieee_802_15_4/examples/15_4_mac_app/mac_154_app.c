/*! *********************************************************************************
* Copyright 2025 NXP
* All rights reserved.
*
* \file
*
* SPDX-License-Identifier: BSD-3-Clause
********************************************************************************** */

/************************************************************************************
*************************************************************************************
* Include
*************************************************************************************
************************************************************************************/
#include "fsl_format.h"
#include "fsl_component_mem_manager.h"
#include "fsl_component_timer_manager.h"
#include "fsl_component_serial_manager.h"
#include "fsl_adapter_reset.h"
#include "fsl_os_abstraction.h"

#include "board.h"

#include "fwk_platform.h"
#include "fwk_platform_ot.h"
#include "MacInterface.h"
#include "RNG_Interface.h"

#include "mac_154_app.h"

#include <stdio.h>
#include <ctype.h>

/*************************************************************************/
/* Variables for MAC layer configuration and event handling */
/*************************************************************************/
#define gAppEvtDummyEvent_c            (1 << 0)
#define gAppEvtRxFromUart_c            (1 << 1)
#define gAppEvtMessageFromMLME_c       (1 << 2)
#define gAppEvtMessageFromMCPS_c       (1 << 3)
#define gAppEvtStartCoordinator_c      (1 << 4)
#define gCTSelf_EVENT_c                (1 << 5)

#define HexToAscii(hex) (uint8_t)( ((hex) & 0x0F) + ((((hex) & 0x0F) <= 9) ? '0' : ('A'-10)) )

#define gEventsAll_c             (gAppEvtDummyEvent_c | gAppEvtRxFromUart_c | gAppEvtMessageFromMLME_c | \
        gAppEvtMessageFromMCPS_c | gAppEvtStartCoordinator_c | gCTSelf_EVENT_c)

/*! Maximum length of UART command buffer */
#define MAX_UART_CMD_LENGTH 32

/*! ASCII code for Enter/Return key */
#define UART_ENTER_KEY '\r'

/*! ASCII code for Newline key */
#define UART_NEWLINE_KEY '\n'

/*! ASCII code for Backspace key */
#define UART_BACKSPACE_KEY 0x08

/*! ASCII code for Delete key */
#define UART_DELETE_KEY 0x7F

/*! External logo string array for welcome screen */
extern char * const cu8Logo[];

/*! External main menu string array for initial user interface */
extern char * const cu8MainMenu[];

/*! External application menu string array for runtime commands */
extern char * const cu8AppMenu[];

/*! MAC instance identifier - used to identify the MAC layer instance */
uint32_t MacInstanceId = gInvalidInstanceId_c;

/*! PHY context identifier - used for PHY layer operations */
static uint8_t phy_ctx;

/*! IEEE 802.15.4 extended (64-bit) address of this device */
uint64_t mExtendedAddress;

/*! Serial manager handle for UART communication */
serial_handle_t mAppSer;

/*! Serial manager read handle for receiving UART data */
SERIAL_MANAGER_READ_HANDLE_DEFINE(g_connReadHandle);

/*! Serial manager write handle for transmitting UART data */
SERIAL_MANAGER_WRITE_HANDLE_DEFINE(g_connWriteHandle);

/*! Number of bytes available in the UART receive buffer */
uint32_t mRxBufferBytesAvailable = 0U;

/*! Single byte buffer for UART data reception */
uint8_t gu8UartData;

/*! Current application state machine state */
uint8_t gState;

/*************************************************************************/
/* Private variables */
/*************************************************************************/

/*! Network instance identifier for MAC layer binding */
static instanceId_t nwkInstanceId = 0;

/*! MSDU (MAC Service Data Unit) handle - unique identifier for data packets */
static uint8_t mMsduHandle;

/*! Counter for pending data packets awaiting transmission confirmation */
static uint8_t mcPendingPackets;

/*! Flag to toggle between user interaction mode and data transmission mode */
static bool_t bUserInteraction = TRUE;

/*! Pointer to data request packet for sending UART input to peer device */
static nwkToMcpsMessage_t *mpPacket;

/*! Short address assigned to this device (coordinator mode) */
static uint16_t mShortAddress = NETWORK_SHORT_ADDRESS;

/*! Logical channel number for network operation */
static uint8_t mLogicalChannel = NETWORK_CHANNEL;

/*! Flag to notify application of manually set channel */
static bool_t mChannelIsSet = FALSE;

/*! PAN identifier for the network */
static uint16_t mPanId;

/*! Flag indicating if this device is operating as a coordinator */
static bool_t isCoordinator = FALSE;

/*! Flag indicating if this device is a polling end device */
static bool_t isPollingED = FALSE;

/*! Flag indicating if low power mode is enabled */
static bool_t isLowPowerDevice = FALSE;

/*! Short address of the peer device (used by coordinator to track associated device) */
static uint16_t mPeerDeviceShortAddress = 0xFFFF;

/*! Extended address of the peer device (used by coordinator to track associated device) */
static uint64_t mPeerDeviceLongAddress = 0xFFFFFFFFFFFFFFFF;

/*! Capability information of the peer device (RX on when idle, power source, etc.) */
static uint8_t mPeerDeviceCapabilities;

/*! Time interval between MLME-Poll requests for polling end devices (milliseconds) */
static uint32_t mPollInterval;

/*! Timer identifier for polling end device periodic timer */
static tmrTimerID_t mTimer_c = gTmrInvalidTimerID_c;

/*! PAN descriptor containing coordinator information from active scan */
static panDescriptor_t mCoordInfo;

/*! Address mode to use for communication (short or extended addressing) */
static addrModeType_t mAddrMode;

/*! UART command buffer for storing received characters until Enter is pressed */
static uint8_t uartCmdBuffer[MAX_UART_CMD_LENGTH];

/*! Current position in UART command buffer */
static uint8_t uartCmdBufferIndex = 0;

/*! Byte count for serial data operations */
static uint32_t u16SerBytesCount;

/*! OSA event handle for application task synchronization */
OSA_EVENT_HANDLE_DEFINE(gTaskEvent);

/*! Event flags for tracking which events have occurred */
osa_event_flags_t gTaskEventFlags;

/*! Flag indicating that an MLME-Poll request is pending confirmation */
static bool_t mWaitPollConfirm;

/*! Array to count beacons received on each channel during energy detection scan */
static uint8_t beaconCnt[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

/*! Array to store PAN descriptors found during active scan */
static panDescriptor_t mFoundPans[gMaxScanResults_c];

/*! Counter for number of PANs found during active scan */
static uint8_t mFoundPansCnt = 0;

/*! Local device address buffer (can hold short or extended address) */
static uint8_t maMyAddress[8];

/*! Message queue for MLME messages from MAC layer to application */
static messaging_t mMlmeNwkInputQueue;

/*! Message queue for MCPS messages from MAC layer to application */
static messaging_t mMcpsNwkInputQueue;

/*************************************************************************/
/* Prototypes*/
/*************************************************************************/

/*************************************************************************
* Private prototypes
*************************************************************************/

static uint32_t get_MAC_instance(void);
static uint8_t get_PHY_ctx(void);

static bool_t MAC_SetPib(uint32_t pibAttribute, void *pPibValue, instanceId_t instanceId);
static bool_t MAC_GetPib(uint32_t pibAttribute, void *pPibValue, instanceId_t instanceId);

static bool_t PHY_SetPib(uint32_t pibAttribute, uint64_t pPibValue, instanceId_t instanceId);

static app_error App_WaitMsg(nwkMessage_t *pMsg, uint8_t msgType);
static void App_HandleMcpsInput(mcpsToNwkMessage_t *pMsgIn);
static app_error App_HandleMlmeInput(nwkMessage_t *pMsg);

static resultType_t MCPS_NWK_SapHandlerCB(mcpsToNwkMessage_t *pMsg, instanceId_t instanceId);
static resultType_t MLME_NWK_SapHandlerCB(nwkMessage_t *pMsg, instanceId_t instanceId);

static void App_ClearUartCommandBuffer(void);

/******************************************************************************
* PrintMenu
*
* Description: Prints a menu array to the serial console. Iterates through
*              the menu string array until a NULL pointer is encountered.
*
* Parameters:
*   pu8Menu      - [IN] Array of string pointers to print (NULL-terminated)
*   writeHandle  - [IN] Serial write handle for output
*
* Return: None
*
******************************************************************************/
void PrintMenu(char * const pu8Menu[], serial_write_handle_t writeHandle)
{
    uint8_t u8Index = 0;

    while(pu8Menu[u8Index])
    {
        (void) SerialManager_WriteBlocking(writeHandle, (uint8_t *)pu8Menu[u8Index], strlen(pu8Menu[u8Index]));
        u8Index++;
    }
}

/******************************************************************************
* print_line
*
* Description: Prints a string to the serial console using blocking write.
*
* Parameters:
*   string_to_write - [IN] Null-terminated string to print
*
* Return: None
*
******************************************************************************/
void print_line(char * string_to_write)
{
    (void) SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, (uint8_t *)string_to_write, strlen(string_to_write));
}

/******************************************************************************
* print_dec
*
* Description: Prints a decimal number to the serial console.
*
* Parameters:
*   dec - [IN] Decimal number to print
*
* Return: None
*
******************************************************************************/
void print_dec(uint32_t dec)
{
    (void) SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, FORMAT_Dec2Str(dec), strlen((char const *)FORMAT_Dec2Str(dec)));
}

/******************************************************************************
* print_hex
*
* Description: Prints a buffer as hexadecimal values to the serial console.
*              Supports both little-endian and big-endian byte order.
*
* Parameters:
*   buffer - [IN] Pointer to buffer to print
*   length - [IN] Number of bytes to print
*   le     - [IN] Byte order: 1 for little-endian, 0 for big-endian
*
* Return: None
*
******************************************************************************/
void print_hex(uint8_t *buffer, uint32_t length, uint8_t le)
{
    serial_manager_status_t status = kStatus_SerialManager_Success;
    uint8_t hexString[2];
    uint8_t hex;

    if (le)
    {
        buffer = buffer + length - 1;
    }

    while (length)
    {
        hex = *buffer;

        hexString[0] = HexToAscii(hex >> 4);
        hexString[1] = HexToAscii(hex);

        buffer = buffer + (le ? -1 : 1);
        length--;

        status = SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, hexString, 2);

        if (status != kStatus_SerialManager_Success)
        {
            break;
        }
    }
}

/******************************************************************************
* UartRxCallBack
*
* Description: UART receive callback function. Called when data is received
*              on the UART. Sets an event to notify the application task.
*
* Parameters:
*   param   - [IN] User parameter (unused)
*   message - [IN] Serial manager callback message with received data info
*   status  - [IN] Status of the receive operation
*
* Return: None
*
******************************************************************************/
void UartRxCallBack(void* param, serial_manager_callback_message_t *message, serial_manager_status_t status )
{
    mRxBufferBytesAvailable += message->length;
    (void) OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtRxFromUart_c);
}

/******************************************************************************
* InitApp
*
* Description: Initializes the application, including serial manager handles
*              and UART callback registration. Sets initial application state.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void InitApp(void)
{
    /* Initialize serial manager interface */
    mAppSer = gSerMgrIf;
    SerialManager_OpenReadHandle((serial_handle_t)mAppSer, (serial_read_handle_t)g_connReadHandle);
    SerialManager_OpenWriteHandle((serial_handle_t)mAppSer, (serial_write_handle_t)g_connWriteHandle);
    (void) SerialManager_InstallRxCallback((serial_read_handle_t)g_connReadHandle, (serial_manager_callback_t)UartRxCallBack, NULL);

    /* The initial application state */
    gState = stateInit;
}

/******************************************************************************
* App_Get154State
*
* Description: Returns the current application state machine state.
*
* Parameters: None
*
* Return: Current application state (uint8_t)
*
******************************************************************************/
uint8_t App_Get154State(void)
{
    return gState;
}

/******************************************************************************
* App_SetCoordinatorState
*
* Description: Sets the coordinator state flag.
*
* Parameters:
*   state - [IN] TRUE if device is coordinator, FALSE otherwise
*
* Return: None
*
******************************************************************************/
void App_SetCoordinatorState(bool_t state)
{
    isCoordinator = state;
}

/******************************************************************************
* App_GetCoordinatorState
*
* Description: Gets the coordinator state flag.
*
* Parameters: None
*
* Return: TRUE if device is coordinator, FALSE otherwise
*
******************************************************************************/
bool_t App_GetCoordinatorState(void)
{
    return isCoordinator;
}

/******************************************************************************
* App_SetPollingEdState
*
* Description: Sets the polling end device state flag.
*
* Parameters:
*   state - [IN] TRUE if device is polling ED, FALSE otherwise
*
* Return: None
*
******************************************************************************/
void App_SetPollingEdState(bool_t state)
{
    isPollingED = state;
}

/******************************************************************************
* App_GetPollingEdState
*
* Description: Gets the polling end device state flag.
*
* Parameters: None
*
* Return: TRUE if device is polling ED, FALSE otherwise
*
******************************************************************************/
bool_t App_GetPollingEdState(void)
{
    return isPollingED;
}

/******************************************************************************
* App_SetLowPowerState
*
* Description: Sets the low power device state flag.
*
* Parameters:
*   state - [IN] TRUE if low power is enabled, FALSE otherwise
*
* Return: None
*
******************************************************************************/
void App_SetLowPowerState(bool_t state)
{
    isLowPowerDevice = state;
}

/******************************************************************************
* App_GetLowPowerState
*
* Description: Gets the low power device state flag.
*
* Parameters: None
*
* Return: TRUE if low power is enabled, FALSE otherwise
*
******************************************************************************/
bool_t App_GetLowPowerState(void)
{
    return isLowPowerDevice;
}

/******************************************************************************
* mac_15_4_init
*
* Description: Initializes the MAC layer, binds to MAC instance, registers
*              SAP handlers, and retrieves the IEEE 802.15.4 extended address.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void mac_15_4_init(void)
{
    if (MacInstanceId != gInvalidInstanceId_c)
    {
        /* MAC interface is already initialized */
        return;
    }

    MAC_Init();

    /* Bind to MAC layer */
    MacInstanceId = BindToMAC(nwkInstanceId);

    /* check instance ID */
    if (MacInstanceId != gInvalidInstanceId_c)
    {
        Mac_RegisterSapHandlers(MCPS_NWK_SapHandlerCB, MLME_NWK_SapHandlerCB, MacInstanceId);
    }

    phy_ctx = MAC_get_PHY_ctx(MacInstanceId);

    /* Initialize the MAC 802.15.4 extended address */
    PLATFORM_GetIeee802_15_4Addr((uint8_t *)&mExtendedAddress);
}

/* Examples of MAC PIB settings API */

/******************************************************************************
* MAC_vPibSetMinBe
*
* Description: Sets the MAC PIB minimum backoff exponent (MinBE) attribute.
*
* Parameters:
*   u8MinBe - [IN] Pointer to minimum BE value
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetMinBe(uint8_t *u8MinBe)
{
    MAC_SetPib(gMPibMinBE_c, u8MinBe, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetMaxCsmaBackoffs
*
* Description: Sets the MAC PIB maximum CSMA backoffs attribute.
*
* Parameters:
*   u8MaxCsmaBackoffs - [IN] Pointer to maximum CSMA backoffs value
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetMaxCsmaBackoffs(uint8_t *u8MaxCsmaBackoffs)
{
    MAC_SetPib(gMPibMaxCSMABackoffs_c, u8MaxCsmaBackoffs, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetRxOnWhenIdle
*
* Description: Sets the MAC PIB RxOnWhenIdle attribute.
*
* Parameters:
*   bNewState - [IN] TRUE to enable RX when idle, FALSE to disable
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetRxOnWhenIdle(bool_t bNewState)
{
    MAC_SetPib(gMPibRxOnWhenIdle_c, &bNewState, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetExtendedAddress
*
* Description: Sets the MAC PIB extended (64-bit) address attribute.
*
* Parameters:
*   u64ExtAddr - [IN] Pointer to 64-bit extended address
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetExtendedAddress(uint64_t *u64ExtAddr)
{
    MAC_SetPib(gMPibExtendedAddress_c, u64ExtAddr, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetAutoRequest
*
* Description: Sets the MAC PIB auto request attribute.
*
* Parameters:
*   bAutoRequest - [IN] Pointer to auto request flag
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetAutoRequest(bool_t *bAutoRequest)
{
    MAC_SetPib(gMPibAutoRequest_c, bAutoRequest, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetShortAddress
*
* Description: Sets the MAC PIB short (16-bit) address attribute.
*
* Parameters:
*   u16ShortAddr - [IN] Pointer to 16-bit short address
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetShortAddress(uint16_t *u16ShortAddr)
{
    MAC_SetPib(gMPibShortAddress_c, u16ShortAddr, get_MAC_instance());
}

/******************************************************************************
* MAC_vPibSetAssociationPermit
*
* Description: Sets the MAC PIB association permit attribute.
*
* Parameters:
*   bAssocPermit - [IN] TRUE to permit associations, FALSE to deny
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetAssociationPermit(bool_t bAssocPermit)
{
    MAC_SetPib(gMPibAssociationPermit_c, &bAssocPermit, get_MAC_instance());
}

/******************************************************************************
* PHY_vPibSetChannel
*
* Description: Sets the PHY PIB current channel attribute.
*
* Parameters:
*   channel - [IN] Channel number to set
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetChannel(uint8_t channel)
{
    PHY_SetPib(gPhyPibCurrentChannel_c, (uint64_t)channel, get_PHY_ctx());
}

/******************************************************************************
* PHY_vPibSetCcaMode
*
* Description: Sets the PHY PIB CCA (Clear Channel Assessment) mode attribute.
*
* Parameters:
*   cca_type - [IN] CCA mode type
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetCcaMode(uint8_t cca_type)
{
    PHY_SetPib(gPhyPibCCAType_c, (uint64_t)cca_type, get_PHY_ctx());
}

/******************************************************************************
* PHY_vPibSetTxPower
*
* Description: Sets the PHY PIB transmit power attribute.
*
* Parameters:
*   tx_power - [IN] Transmit power level in dBm
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetTxPower(int8_t tx_power)
{
    PHY_SetPib(gPhyPibTransmitPower_c, (uint64_t)tx_power, get_PHY_ctx());
}

/*************************************************************************/
/*Application specific functions*/
/*************************************************************************/

/******************************************************************************
* App_SetChannel
*
* Description: Sets the operating channel for the 802.15.4 network. This function
*              updates both the local channel variable and the PHY PIB attribute.
*              Should be called before starting the coordinator or scanning.
*
* Parameters:
*   channel - [IN] Channel number to set (11-26 for 2.4 GHz band)
*
* Return:
*   noError           - Channel set successfully
*   invalidParamError - Invalid channel number (outside valid range)
*
* Notes:
*   - Valid channels for 2.4 GHz IEEE 802.15.4: 11-26
*   - Channel should be set before network operations begin
*   - For coordinator: set before calling App_StartCoordinator()
*   - For end device: channel is determined by active scan results
*
******************************************************************************/
app_error App_SetChannel(uint8_t channel)
{
    /* Validate channel number is within IEEE 802.15.4 2.4 GHz range */
    if ((channel < 11) || (channel > 26))
    {
        print_line("\r\nInvalid channel number. Valid range: 11-26\r\n");
        return invalidParamError;
    }

    /* Update local channel variable */
    mLogicalChannel = channel;

    /* Set the PHY PIB current channel attribute */
    PHY_vPibSetChannel(channel);

    /* If we set the channel manually, bypass any channel scan results */
    mChannelIsSet = TRUE;

    /* Print confirmation message */
    print_line("\r\nChannel set to: ");
    print_dec(channel);
    print_line("\r\n");

    return noError;
}

/******************************************************************************
* App_GetChannel
*
* Description: Retrieves the current operating channel for the 802.15.4 network.
*
* Parameters: None
*
* Return: Current channel number (11-26)
*
******************************************************************************/
uint8_t App_GetChannel(void)
{
    return mLogicalChannel;
}

/******************************************************************************
* App_PrintCurrentChannel
*
* Description: Prints the current operating channel to the serial console.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_PrintCurrentChannel(void)
{
    print_line("\r\nCurrent channel: ");
    print_dec(mLogicalChannel);
    print_line("\r\n");
}

/******************************************************************************
* App_SendScanRequest
*
* Description: Initiates a MAC scan operation (Energy Detection, Active,
*              Passive, or Orphan scan). Allocates and sends an MLME-SCAN.request
*              message to the MAC layer.
*
* Parameters:
*   scanType - [IN] Type of scan to perform (ED, Active, Passive, Orphan)
*   channelMask - [IN] Bitmask of channels to scan (bit 11-26 for channels 11-26)
*                      Use 0 for default channel mask (all channels)
* Return:
*   noError           - Scan request sent successfully
*   invalidParamError - Invalid scan parameters
*   allocationError   - Message allocation failed
*
******************************************************************************/
app_error App_SendScanRequest(macScanType_t scanType, uint32_t channelMask)
{
    app_error res = noError;
    mlmeMessage_t *pMsg;
    nwkMessage_t syncCnf;
    resultType_t result;

    pMsg = MSG_Alloc(sizeof(mlmeMessage_t));
    print_line("\r\nSending the MLME-Scan Request message to the MAC...");

    if (pMsg != NULL)
    {
        /* This is a MLME-SCAN.req command */
        pMsg->msgType = gMlmeScanReq_c;
        /* gScanModeED_c, gScanModeActive_c, gScanModePassive_c, or gScanModeOrphan_c */
        pMsg->msgData.scanReq.scanType = scanType;
        /* ChannelsToScan */
        pMsg->msgData.scanReq.scanChannels = channelMask;
        /* Duration per channel 0-14 (dc). T[sec] = (16*960*((2^dc)+1))/1000000.
           A scan duration of 3 on 16 channels approximately takes 2 secs. */
        pMsg->msgData.scanReq.scanDuration = 3;
        /* Don't use security */
        pMsg->msgData.scanReq.securityLevel = gMacSecurityNone_c;
        pMsg->msgData.scanReq.channelPage   = gChannelPageId0_c;
        /* Send the Scan request to the MLME. */

        result = NWK_MLME_SapHandler(pMsg, &syncCnf, get_MAC_instance());

        if (gSuccess_c != result)
        {
            MSG_Free(pMsg);
            print_line("\r\nInvalid parameter!\r\n");
            res = invalidParamError;
        }
        print_line("\r\nDone!\r\n");
    }
    else
    {
        /* Allocation of a message buffer failed. */
        print_line("\r\nMessage allocation failed!\r\n");
        res = allocationError;
    }

    return res;
}

/******************************************************************************
* App_StartScan
*
* Description: Initiates a MAC scan operation (Energy Detection, Active, 
*              Passive, or Orphan scan). Allocates and sends an MLME-SCAN.request
*              message to the MAC layer.
*
* Parameters:
*   scanType - [IN] Type of scan to perform (ED, Active, Passive, Orphan)
*
* Return:
*   noError           - Scan request sent successfully
*   invalidParamError - Invalid scan parameters
*   allocationError   - Message allocation failed
*
******************************************************************************/
app_error App_StartScan(macScanType_t scanType)
{
    return App_SendScanRequest(scanType, mDefaultValueOfChannelMask_c);
}

/******************************************************************************
* App_HandleScanEdConfirm
*
* Description: Processes the Energy Detection scan confirm message. Analyzes
*              beacon counts per channel and selects the channel with the
*              least occupancy for starting the coordinator.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_HandleScanEdConfirm(void)
{
    print_line("\r\nReceived the MLME-Scan Confirm message from the MAC\n\r");
    print_line("\n\rBeacons received for each channel: \r\n[ ");

    for (uint8_t i = 0; i < 16; i++)
    {
        print_hex((uint8_t *)(&beaconCnt[i]), sizeof(beaconCnt[i]), 1);

        if (i == 15)
        {
            break;
        }

        print_line(" , ");
    }

    print_line(" ]\r\n");

    /* Set channel if not already manually configured from beacon scan result */
    if (mChannelIsSet == FALSE)
    {
        uint8_t n, minOccupancy;
        uint32_t chMask = mDefaultValueOfChannelMask_c;
        uint8_t idx;
        uint8_t channel;

        /* Set the minimum occupancy to a large value */
        minOccupancy = 0xFF;

        /* Search for the channel with least occupancy */
        for (idx = 0, n = 0; n < 16; n++)
        {
            /* Channel numbering is 11 to 26 both inclusive */
            channel = n + 11;
            if ((chMask & (1 << channel)))
            {
                if (beaconCnt[n] < minOccupancy)
                {
                    minOccupancy = beaconCnt[n];
                    mLogicalChannel = channel;
                }
                idx++;
            }
        }

        chMask &= ~(1 << mLogicalChannel);
    }
}

/******************************************************************************
* App_HandleScanActiveConfirm
*
* Description: Processes the Active scan confirm message. Evaluates discovered
*              PANs and selects the best coordinator based on link quality
*              and association permit flag.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_HandleScanActiveConfirm(void)
{
    uint8_t j;
    uint8_t bestLinkQuality = 0;

    panDescriptor_t *pPanDesc;

    for (j = 0; j < mFoundPansCnt; j++)
    {
        pPanDesc = &mFoundPans[j];

        /* Only attempt to associate if the coordinator
           accepts associations and is non-beacon. */
        if (( pPanDesc->superframeSpec.associationPermit ) &&
            ( pPanDesc->superframeSpec.beaconOrder == 0x0F))
        {
            /* Find the nearest coordinator using the link quality measure. */
            if (pPanDesc->linkQuality > bestLinkQuality)
            {
                /* Save the information of the coordinator candidate. If we
                   find a better candiate, the information will be replaced. */
                memcpy(&mCoordInfo, pPanDesc, sizeof(panDescriptor_t));
                bestLinkQuality = pPanDesc->linkQuality;
            }
        }
    }

    /*Reset PAN counter after Scan processing*/
    mFoundPansCnt = 0;
}

/******************************************************************************
* App_StartCoordinator
*
* Description: Starts the device as a PAN coordinator. Configures MAC PIB
*              attributes and sends an MLME-START.request to the MAC layer.
*
* Parameters: None
*
* Return:
*   noError           - Start request sent successfully
*   invalidParamError - Invalid start parameters
*   allocationError   - Message allocation failed
*
******************************************************************************/
app_error App_StartCoordinator(void)
{
    app_error ret = 0;
    /* Value that will be written to the MAC PIB */

    mlmeMessage_t *pMsg;
    mlmeStartReq_t *pStartReq;
    nwkMessage_t syncCnf;

    resultType_t result;

    pMsg = MSG_Alloc(sizeof(mlmeMessage_t));

    print_line("\r\nSending the MLME-Start Request message to the MAC...");

    if (pMsg != NULL)
    {
        /* Set-up MAC PIB attributes. Please note that Set, Get,
        and Reset messages are not freed by the MLME. */

        /* Initialize the MAC 802.15.4 extended address */
        MAC_vPibSetExtendedAddress(&mExtendedAddress);

        /* We must always set the short address to something
           else than 0xFFFF before starting a PAN. */
        MAC_vPibSetShortAddress(&mShortAddress);

        /* We must set the Association Permit flag to TRUE
           in order to allow devices to associate to us. */
        MAC_vPibSetAssociationPermit(TRUE);

        /* This is a MLME-SCAN.req command */
        pMsg->msgType = gMlmeStartReq_c;
        /* Create the Scan request message data. */
        pStartReq = &pMsg->msgData.startReq;

        /* Generate a random PAN ID */
        (void) RNG_GetPseudoRandomData((uint8_t *) &mPanId, 2, NULL);

        /* Use the PAN ID in the MLME-START.Request */
        pStartReq->panId = mPanId;

        /* Logical Channel */
        pStartReq->logicalChannel = mLogicalChannel;
        /* Beacon Order - 0xF = turn off beacons */
        pStartReq->beaconOrder = 0x0F;
        /* Superframe Order - 0xF = turn off beacons */
        pStartReq->superframeOrder = 0x0F;
        /* Be a PAN coordinator */
        pStartReq->panCoordinator = TRUE;
        /* Dont use battery life extension */
        pStartReq->batteryLifeExtension = FALSE;
        /* This is not a Realignment command */
        pStartReq->coordRealignment = FALSE;
        pStartReq->startTime = 0;

        /* Don't use security */
        pStartReq->coordRealignSecurityLevel = gMacSecurityNone_c;
        pStartReq->beaconSecurityLevel       = gMacSecurityNone_c;

        result = NWK_MLME_SapHandler(pMsg, &syncCnf, get_MAC_instance());

        if (gSuccess_c != result)
        {
            ret = invalidParamError;
            MSG_Free(pMsg);
            print_line("\r\nInvalid parameter!");
        }
        print_line("\r\nDone!\r\n");
    }
    else
    {
        ret = allocationError;
        /* Allocation of a message buffer failed. */
        print_line("\r\nMessage allocation failed!");
    }

    return ret;
}

/******************************************************************************
* App_SendAssociateRequest
*
* Description: Sends an MLME-ASSOCIATE.request to join a PAN. Uses coordinator
*              information obtained during the active scan procedure.
*
* Parameters: None
*
* Return:
*   noError           - Associate request sent successfully
*   invalidParamError - Invalid association parameters
*   allocationError   - Message allocation failed
*
******************************************************************************/
app_error App_SendAssociateRequest(void)
{
    mlmeMessage_t *pMsg;
    nwkMessage_t syncCnf;
    app_error res = 0;

    print_line("\r\nSending the MLME-Associate Request message to the MAC...");

    /* Allocate a message for the MLME message. */
    pMsg = MSG_Alloc(sizeof(mlmeMessage_t));

    if (pMsg != NULL)
    {
        uint8_t deviceCapabilities = 0x0;

        /* This is a MLME-ASSOCIATE.req command. */
        pMsg->msgType = gMlmeAssociateReq_c;

        /* Use the coordinator info we got from the Active Scan. */
        memcpy(&pMsg->msgData.associateReq.coordAddress, &mCoordInfo.coordAddress, 8);
        memcpy(&pMsg->msgData.associateReq.coordPanId, &mCoordInfo.coordPanId, 2);
        pMsg->msgData.associateReq.coordAddrMode = mCoordInfo.coordAddrMode;
        pMsg->msgData.associateReq.logicalChannel = mCoordInfo.logicalChannel;
        pMsg->msgData.associateReq.securityLevel = gMacSecurityNone_c;
        pMsg->msgData.associateReq.channelPage = gDefaultChannelPageId_c;

        /* The deviceCapabilities used to populate the bits in capabilityInfo is set to 0 so default configuration
         * is RFD, battery powered, RX off when idle */

        /* The device is RFD regardless if polling for packet or not so gCapInfoDeviceTypeBit is set to 0 */
        if (App_GetPollingEdState() == FALSE)
        {
        /* Non polling end device has receiver always on (gCapInfoReceiveOnWhenIdleBitPosition_c set to 1) */
            deviceCapabilities = deviceCapabilities | (1 << gCapInfoReceiveOnWhenIdleBitPosition_c);
        }

        /* The gCapInfoPowerSourceBit should be set based on low power enable status. 0 for battery powered, 1 for mains powered */
        if (App_GetLowPowerState() == FALSE)
        {
            deviceCapabilities = deviceCapabilities | (1 << gCapInfoPowerSourceBitPosition_c);
        }

        /* We want the coordinator to assign a short address to us. */
        deviceCapabilities = deviceCapabilities | (1 << gCapInfoAllocateAddressBitPosition_c);

        pMsg->msgData.associateReq.capabilityInfo = deviceCapabilities;

        /* Send the Associate Request to the MLME. */
        if (NWK_MLME_SapHandler( pMsg, &syncCnf, get_MAC_instance()) == gSuccess_c)
        {
            print_line("\r\nDone!\r\n");
        }
        else
        {
            res = invalidParamError;
            /* One or more parameters in the message were invalid. */
            print_line("\r\nInvalid parameter!");
        }
    }
    else
    {
        res = allocationError;
        /* Allocation of a message buffer failed. */
        print_line("\r\nMessage allocation failed!");
    }

    return res;
}

/******************************************************************************
* App_SendAssociateResponse
*
* Description: Sends an MLME-ASSOCIATE.response to a device requesting to join
*              the PAN. Assigns a short address to the associating device.
*
* Parameters:
*   pMsgIn - [IN] Pointer to the MLME-ASSOCIATE.indication message
*
* Return:
*   noError           - Associate response sent successfully
*   invalidParamError - Invalid response parameters
*   allocationError   - Message allocation failed
*
******************************************************************************/
app_error App_SendAssociateResponse(nwkMessage_t *pMsgIn)
{
    mlmeMessage_t *pMsg;
    mlmeAssociateRes_t *pAssocRes;
    nwkMessage_t syncCnf;
    app_error ret = noError;

    print_line("\r\nSending the MLME-Associate Response message to the MAC...");

    /* Allocate a message for the MLME */
    pMsg = MSG_Alloc(sizeof(mlmeMessage_t));

    if (pMsg != NULL)
    {
        /* This is a MLME-ASSOCIATE.res command */
        pMsg->msgType = gMlmeAssociateRes_c;

        /* Create the Associate response message data. */
        pAssocRes = &pMsg->msgData.associateRes;

        /* Assign a short address to the device. In this example we simply
           choose 0x0001. Though, all devices and coordinators in a PAN must have
           different short addresses. However, if a device do not want to use
           short addresses at all in the PAN, a short address of 0xFFFE must
           be assigned to it. */
        if (pMsgIn->msgData.associateInd.capabilityInfo & (1 << gCapInfoAllocateAddressBitPosition_c))
        {
            /* Assign a unique short address less than 0xfffe if the device requests so. */
            pAssocRes->assocShortAddress = 0x0001;
        }
        else
        {
            /* A short address of 0xfffe means that the device is granted access to
               the PAN (Associate successful) but that long addressing is used.*/
            pAssocRes->assocShortAddress = 0xFFFE;
        }
        /* Get the 64 bit address of the device requesting association. */
        memcpy(&pAssocRes->deviceAddress, &pMsgIn->msgData.associateInd.deviceAddress, 8);
        /* Association granted. May also be gPanAtCapacity_c or gPanAccessDenied_c. */
        pAssocRes->status = gSuccess_c;
        /* Do not use security */
        pAssocRes->securityLevel = gMacSecurityNone_c;

        /* Save device info. */
        memcpy(&mPeerDeviceShortAddress, &pAssocRes->assocShortAddress, 2);
        memcpy(&mPeerDeviceLongAddress,  &pAssocRes->deviceAddress,     8);
        mPeerDeviceCapabilities = pMsgIn->msgData.associateInd.capabilityInfo;

        /* Send the Associate Response to the MLME. */
        if ( gSuccess_c == NWK_MLME_SapHandler(pMsg, &syncCnf, get_MAC_instance()) )
        {
            print_line("\n\rDone!\n\r");
        }
        else
        {
            ret = invalidParamError;
            /* One or more parameters in the message were invalid. */
            print_line("Invalid parameter!\n\r");
        }
    }
    else
    {
        ret = allocationError;
        /* Allocation of a message buffer failed. */
        print_line("Message allocation failed!\n\r");
    }

    return ret;
}

/******************************************************************************
* App_HandleAssociateConfirm
*
* Description: Processes the MLME-ASSOCIATE.confirm message. Extracts the
*              assigned short address and determines the addressing mode to use.
*
* Parameters:
*   pMsg - [IN] Pointer to the MLME-ASSOCIATE.confirm message
*
* Return:
*   noError  - Association successful
*   macError - Association failed
*
******************************************************************************/
app_error App_HandleAssociateConfirm(nwkMessage_t *pMsg)
{
    /* If the coordinator assigns a short address of 0xfffe then,
       that means we must use our own extended address in all
       communications with the coordinator. Otherwise, we use
       the short address assigned to us. */
    if ( pMsg->msgData.associateCnf.status == gSuccess_c)
    {
        if ( pMsg->msgData.associateCnf.assocShortAddress >= 0xFFFE)
        {
            mAddrMode = gAddrModeExtendedAddress_c;
            memcpy(maMyAddress, (void*)&mExtendedAddress, 8);
        }
        else
        {
            mAddrMode = gAddrModeShortAddress_c;
            memcpy(maMyAddress, &pMsg->msgData.associateCnf.assocShortAddress, 2);
        }

        return noError;
    }
    else
    {
        /* User can check pMsg->msgData.associateCnf.status */
        return macError;
    }
}

/******************************************************************************
* AppPollWaitTimeout
*
* Description: Timer callback function for polling end devices. Sends periodic
*              MLME-POLL.request messages to the coordinator to check for
*              pending data.
*
* Parameters:
*   pData - [IN] User data (unused)
*
* Return: None
*
******************************************************************************/
void AppPollWaitTimeout(void *pData)
{
    mlmeMessage_t *pMlmeMsg = NULL;
    nwkMessage_t syncCnf;
    /* Check if we are permitted, and if it is time to send a poll request.
       The poll interval is adjusted dynamically to the current band-width
       requirements. */
    if ( mWaitPollConfirm == FALSE )
    {
        /* This is an MLME-POLL.req command. */
        pMlmeMsg = MSG_Alloc(sizeof(mlmeMessage_t));

        if (pMlmeMsg)
        {
            /* Create the Poll Request message data. */
            pMlmeMsg->msgType = gMlmePollReq_c;

            /* Use the coordinator information we got from the Active Scan. */
            memcpy(&pMlmeMsg->msgData.pollReq.coordAddress, &mCoordInfo.coordAddress, 8);
            memcpy(&pMlmeMsg->msgData.pollReq.coordPanId, &mCoordInfo.coordPanId, 2);
            pMlmeMsg->msgData.pollReq.coordAddrMode = mCoordInfo.coordAddrMode;
            pMlmeMsg->msgData.pollReq.securityLevel = gMacSecurityNone_c;

            /* Send the Poll Request to the MLME. */
            if ( NWK_MLME_SapHandler( pMlmeMsg, &syncCnf, get_MAC_instance()) == gSuccess_c )
            {
                /* Do not allow another Poll request before the confirm is received. */
                mWaitPollConfirm = TRUE;
            }
        }
    }

    /* Just to avoid the compiler warning */
    (void) pData;

    /* Restart timer. */
    TMR_StartLowPowerTimer(mTimer_c, gTmrSingleShotTimer_c, mPollInterval, AppPollWaitTimeout, NULL );
}

/******************************************************************************
* App_TransmitUartDataOver154
*
* Description: Transmits data received from UART over the 802.15.4 network.
*              Creates an MCPS-DATA.request and sends it to the peer device.
*
* Parameters:
*   UartInput - [IN] Pointer to data buffer to transmit
*   length    - [IN] Length of data to transmit
*
* Return: None
*
******************************************************************************/
void App_TransmitUartDataOver154(uint8_t *UartInput, size_t length)
{
    /* On the PAN coordinator, we are using short addresses to send data. On the end device, the variable used
     * to store addresses also can accommodate extended addresses, although it is used to store short addresses */
    uint8_t addressSize = (App_GetCoordinatorState() == TRUE) ? 2 : 8;
    uint8_t *pUsedAddress = NULL;

    /* Use multi buffering for increased TX performance. It does not really
    have any effect at low UART baud rates, but serves as an
    example of how the throughput may be improved in a real-world
    application where the data rate is of concern. */
    if ((mcPendingPackets < mDefaultValueOfMaxPendingDataPackets_c) && (mpPacket == NULL))
    {
        /* If the maximum number of pending data buffers is below maximum limit
        and we do not have a data buffer already then allocate one. */
        mpPacket = MSG_Alloc(sizeof(nwkToMcpsMessage_t) + gMaxPHYPacketSize_c);
    }

    if (mpPacket != NULL)
    {
        mpPacket->msgType = gMcpsDataReq_c;
        mpPacket->msgData.dataReq.pMsdu = (uint8_t*)(&(mpPacket->msgData.dataReq.pMsdu)) + sizeof(uint8_t *);
        memcpy(mpPacket->msgData.dataReq.pMsdu, UartInput, length);

        /* Create the header using coordinator information gained during the scan procedure. Also use the short address we were
         * assigned by the coordinator during association. For coordinator, use related information from the association process */

        pUsedAddress = (App_GetCoordinatorState() == TRUE) ? (uint8_t *)&mPeerDeviceShortAddress : (uint8_t *)&mCoordInfo.coordAddress;
        memcpy(&mpPacket->msgData.dataReq.dstAddr, pUsedAddress, addressSize);

        pUsedAddress = (App_GetCoordinatorState() == TRUE) ? (uint8_t *)&mShortAddress : (uint8_t *)&maMyAddress;
        memcpy(&mpPacket->msgData.dataReq.srcAddr, pUsedAddress, addressSize);

        memcpy(&mpPacket->msgData.dataReq.dstPanId, ((App_GetCoordinatorState() == TRUE)? &mPanId : &mCoordInfo.coordPanId), 2);

        memcpy(&mpPacket->msgData.dataReq.srcPanId, ((App_GetCoordinatorState() == TRUE)? &mPanId : &mCoordInfo.coordPanId), 2);

        mpPacket->msgData.dataReq.dstAddrMode = (App_GetCoordinatorState() == TRUE) ? gAddrModeShortAddress_c : mCoordInfo.coordAddrMode;
        mpPacket->msgData.dataReq.srcAddrMode = (App_GetCoordinatorState() == TRUE) ? gAddrModeShortAddress_c : mAddrMode;

        /* Request MAC level acknowledgment of the data packet */
        mpPacket->msgData.dataReq.txOptions = gMacTxOptionsAck_c;

        /* If the gCapInfoReceiveOnWhenIdleBit is set to 0, it means that device is polling for packets and indirect
         * transmissions of the data packet is required */
        if ((mPeerDeviceCapabilities & (1 << gCapInfoReceiveOnWhenIdleBitPosition_c)) == 0)
        {
            mpPacket->msgData.dataReq.txOptions |= gMacTxOptionIndirect_c;
        }

        /* Give the data packet a handle. The handle is
        returned in the MCPS-Data Confirm message. */
        mpPacket->msgData.dataReq.msduHandle = mMsduHandle++;
        mpPacket->msgData.dataReq.msduLength = 1;
        /* Don't use security */
        mpPacket->msgData.dataReq.securityLevel = gMacSecurityNone_c;

        /* Send the Data Request to the MCPS */
        NWK_MCPS_SapHandler(mpPacket, get_MAC_instance());

        /* Prepare for another data buffer */
        mpPacket = NULL;
        mcPendingPackets++;
    }
}

/******************************************************************************
* App_ProcessUartCommand
*
* Description: Processes a complete UART command after Enter key is pressed.
*              Parses and executes various commands including channel setting,
*              network operations, and information queries.
*
* Parameters:
*   cmdBuffer - [IN] Pointer to command buffer
*   length    - [IN] Length of command
*
* Return: None
*
* Supported commands:
*   c              - Start as coordinator
*   e              - Start as RX-on end device
*   p              - Start as polling end device (no low power)
*   l              - Start as polling end device (with low power)
*   s              - Toggle UART data transmission mode
*   ch             - Show current channel
*   ch <num>       - Set channel to <num> (11-26)
*
******************************************************************************/
static void App_ProcessUartCommand(uint8_t *cmdBuffer, uint8_t length)
{
    /* Ignore empty commands */
    if (length == 0)
    {
        return;
    }

    /* Single character commands */
    if (length == 1)
    {
        switch (cmdBuffer[0])
        {
            case 'c':
                if (gState == stateInit)
                {
                    App_SetCoordinatorState(TRUE);
                    gState = stateScanEdStart;
                    print_line("\r\nStarting as coordinator...\r\n");
                }
                else
                {
                    print_line("\r\nCommand only available in init state\r\n");
                }
                break;

            case 'e':
                if (gState == stateInit)
                {
                    App_SetCoordinatorState(FALSE);
                    App_SetPollingEdState(FALSE);
                    gState = stateScanActiveStart;
                    print_line("\r\nStarting as RX-on end device...\r\n");
                }
                else
                {
                    print_line("\r\nCommand only available in init state\r\n");
                }
                break;

            case 'p':
                if (gState == stateInit)
                {
                    App_SetCoordinatorState(FALSE);
                    App_SetPollingEdState(TRUE);
                    gState = stateScanActiveStart;
                    print_line("\r\nStarting as polling end device (no low power)...\r\n");
                }
                else
                {
                    print_line("\r\nCommand only available in init state\r\n");
                }
                break;

            case 'l':
                if (gState == stateInit)
                {
                    App_SetCoordinatorState(FALSE);
                    App_SetPollingEdState(TRUE);
                    App_SetLowPowerState(TRUE);
                    gState = stateScanActiveStart;
                    print_line("\r\nStarting as polling end device (with low power)...\r\n");
                }
                else
                {
                    print_line("\r\nCommand only available in init state\r\n");
                }
                break;

            case 'h':
                if (gState == stateInit)
                {
                    PrintMenu(cu8MainMenu, (serial_write_handle_t)g_connWriteHandle);
                }
                else if (gState == stateListen)
                {
                    PrintMenu(cu8AppMenu, (serial_write_handle_t)g_connWriteHandle);
                }
                break;

            default:
                print_line("\r\nUnknown command. Type 'h' for help\r\n");
                break;
        }
    }
    /* Multi-character commands */
    else
    {
        /* Check for "start" command (start wireless UART communication) */
        if ((length == 5) && (cmdBuffer[0] == 's') && (cmdBuffer[1] == 't') && (cmdBuffer[2] == 'a') && (cmdBuffer[3] == 'r') && (cmdBuffer[4] == 't'))
        {
            if (gState == stateListen)
            {
                bUserInteraction = FALSE;
                print_line("\r\nSending UART input over 802.15.4\r\n");
            }
            else
            {
                print_line("\r\nCommand only available in listen state\r\n");
            }
        }
        /* Check for "ch" command (print channel) */
        else if ((length == 2) && (cmdBuffer[0] == 'c') && (cmdBuffer[1] == 'h'))
        {
            App_PrintCurrentChannel();
        }
        /* Check for "ch <channel>" command (set channel) */
        else if ((length >= 3) && (cmdBuffer[0] == 'c') && (cmdBuffer[1] == 'h') && (cmdBuffer[2] == ' '))
        {
            if (gState == stateInit)
            {
                uint8_t *pChannel = &cmdBuffer[3];
                uint8_t channelLen = length - 3;
                bool_t allDigits = TRUE;

                /* Check if all characters are digits */
                for (uint8_t i = 0; i < channelLen; i++)
                {
                    if (!isdigit((unsigned char)pChannel[i]))
                    {
                        allDigits = FALSE;
                        break;
                    }
                }

                if (allDigits && channelLen > 0)
                {
                    uint8_t channel = (uint8_t)atoi((char *)pChannel);
                    App_SetChannel(channel);
                }
                else
                {
                    print_line("\r\nInvalid channel number. Use: ch <11-26>\r\n");
                }
            }
            else
            {
                print_line("\r\nChannel can only be set in init state\r\n");
            }
        }
        else
        {
            print_line("\r\nUnknown command. Type 'h' for help\r\n");
        }
    }
}

/******************************************************************************
* HandleEventsFromUart
*
* Description: Processes UART input events. Buffers characters until Enter is
*              pressed, then processes the complete command. Supports backspace
*              for editing. In data transmission mode, sends characters directly
*              over 802.15.4.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void HandleEventsFromUart(void)
{
    u16SerBytesCount = 0;

    if (kStatus_SerialManager_Success == SerialManager_TryRead((serial_read_handle_t)g_connReadHandle, &gu8UartData, 1U, (uint32_t *)&u16SerBytesCount))
    {
        if (u16SerBytesCount)
        {
            /* Check if we're in data transmission mode (not user interaction) */
            if ((gState == stateListen) && (bUserInteraction == FALSE))
            {
                /* Send data directly over 802.15.4 */
                App_TransmitUartDataOver154(&gu8UartData, 1);
            }
            else
            {
                /* Command mode - buffer characters until Enter is pressed */
                /* Handle Enter key - process command */
                if ((gu8UartData == UART_ENTER_KEY) || (gu8UartData == UART_NEWLINE_KEY))
                {
                    /* Process the command */
                    App_ProcessUartCommand(uartCmdBuffer, uartCmdBufferIndex);

                    /* Clear buffer for next command */
                    App_ClearUartCommandBuffer();

                    /* Print prompt */
                    print_line("\r\n> ");
                }
                /* Handle Backspace/Delete - remove last character */
                else if ((gu8UartData == UART_BACKSPACE_KEY) || (gu8UartData == UART_DELETE_KEY))
                {
                    if (uartCmdBufferIndex > 0)
                    {
                        uartCmdBufferIndex--;
                        uartCmdBuffer[uartCmdBufferIndex] = 0;

                        /* Echo backspace sequence to terminal */
                        print_line("\b \b");
                    }
                }
                /* Handle printable characters */
                else if ((gu8UartData >= 0x20) && (gu8UartData <= 0x7E))
                {
                    /* Check if buffer has space */
                    if (uartCmdBufferIndex < (MAX_UART_CMD_LENGTH - 1))
                    {
                        /* Add character to buffer */
                        uartCmdBuffer[uartCmdBufferIndex++] = gu8UartData;

                        /* Echo character back to terminal */
                        (void)SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, &gu8UartData, 1);
                    }
                    else
                    {
                        /* Buffer full - ring bell */
                        uint8_t bell = 0x07;
                        (void)SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, &bell, 1);
                    }
                }
            }

            mRxBufferBytesAvailable -= u16SerBytesCount;

            if (mRxBufferBytesAvailable)
            {
                (void)OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtRxFromUart_c);
            }
        }
    }
}

/******************************************************************************
* App_15_4_Init
*
* Description: Initializes the 802.15.4 application. Sets up memory manager,
*              timer manager, MAC layer, event handling, and message queues.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_15_4_Init(void)
{
    static bool_t bIsInitialized = FALSE;

    /* Initialize Memory Manager, Timer Manager and 15.4 MAC interface. */
    if ( !bIsInitialized )
    {

        MEM_Init();
#if !defined(gConnTestUsePhyTimers_c) || (gConnTestUsePhyTimers_c == 0)
        PLATFORM_InitTimerManager();
#endif

        mac_15_4_init();

        OSA_EventCreate((osa_event_handle_t)gTaskEvent, TRUE);
        MSG_QueueInit(&mMlmeNwkInputQueue);
        MSG_QueueInit(&mMcpsNwkInputQueue);

        bIsInitialized = TRUE;
    }
}

/******************************************************************************
* App_15_4_Thread
*
* Description: Main application task/thread. Implements the application state
*              machine and processes events from UART, MLME, and MCPS.
*
* Parameters: None
*
* Return: None (infinite loop for RTOS, single iteration for bare-metal)
*
******************************************************************************/
void App_15_4_Thread(void)
{
    static bool_t printOnce = false;
    /* Pointer for storing the messages from MLME and MCPS. */
    void *pMsgIn;

    while(1)
    {
        (void) OSA_EventWait(gTaskEvent, gEventsAll_c, FALSE, osaWaitForever_c ,&gTaskEventFlags);

        pMsgIn = NULL;

        if (gTaskEventFlags & gAppEvtRxFromUart_c)
        {
            HandleEventsFromUart();
        }

        /* Dequeue the MLME message */
        if (gTaskEventFlags & gAppEvtMessageFromMLME_c)
        {
            /* Get the message from MLME */
            pMsgIn =  MSG_QueueRemoveHead(&mMlmeNwkInputQueue);

            /* Any time a beacon might arrive. Always handle the beacon frame first */
            if (App_WaitMsg((nwkMessage_t *)pMsgIn, gMlmeBeaconNotifyInd_c) == noError)
            {
                print_line("\r\nReceived an MLME-Beacon Notify Indication\n\r");

                if (App_GetCoordinatorState() == TRUE)
                {
                    beaconCnt[((nwkMessage_t *)pMsgIn)->msgData.beaconNotifyInd.pPanDescriptor->logicalChannel - 11] += 1;
                }
                else
                {
                    if (mFoundPansCnt < 10)
                    {
                        memcpy(&mFoundPans[mFoundPansCnt], ((nwkMessage_t *)pMsgIn)->msgData.beaconNotifyInd.pPanDescriptor, sizeof(panDescriptor_t));
                        mFoundPansCnt +=1;
                    }
                    else
                    {
                        print_line("Maximum number of scan results already stored, ignoring...\r\n");
                    }
                }

                MSG_Free(pMsgIn);
                pMsgIn = NULL;
            }
        }

        /* The application state machine */
        switch(gState)
        {
            case stateInit:
                if (printOnce == FALSE)
                {
                    /* Print a welcome message to the UART */
                    print_line("\r\nIEEE802.15.4 application is initialized and ready.\n\r");
                    printOnce = TRUE;
                }

                break;

            case stateScanEdStart:
            case stateScanActiveStart:
                /* Start the Energy Detection scan, and goto wait for confirm state. */
                print_line((App_GetCoordinatorState() == TRUE) ? "Initiating the Energy Detection Scan\n\r" : "Initiating the Active Scan\n\r");
                bool_t autoRequest = FALSE;
                MAC_vPibSetAutoRequest(&autoRequest);

                if (App_StartScan(gScanModeActive_c) == noError)
                {
                    gState = (App_GetCoordinatorState() == TRUE) ? stateScanEdWaitConfirm : stateScanActiveWaitConfirm ;
                }

                break;

            case stateScanEdWaitConfirm:
            case stateScanActiveWaitConfirm:
                /* Stay in this state until the MLME Scan confirm message arrives,
                and has been processed. Then goto Start Coordinator state. */
                if (gTaskEventFlags & gAppEvtMessageFromMLME_c)
                {
                    if (App_WaitMsg((nwkMessage_t *) pMsgIn, gMlmeScanCnf_c) == noError)
                    {
                        if (App_GetCoordinatorState() == TRUE)
                        {
                            /* Process the ED scan confirm. The logical
                            channel is selected by this function. */
                            App_HandleScanEdConfirm();
                            /* Go to the Start Coordinator state */
                            gState = stateStartCoordinator;
                            OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtStartCoordinator_c);
                        }
                        else
                        {
                            App_HandleScanActiveConfirm();

                            print_line("\r\nFound a coordinator with the following properties:\n\r");
                            print_line("----------------------------------------------------\n\r");
                            print_line("Address...........0x");
                            print_hex((uint8_t *)(&mCoordInfo.coordAddress), sizeof(mCoordInfo.coordAddress), 1);
                            print_line("\r\n");
                            print_line("PAN ID...........0x");
                            print_hex((uint8_t *)(&mCoordInfo.coordPanId), sizeof(mCoordInfo.coordPanId), 1);
                            print_line("\r\n");
                            print_line("Logical Channel...........");
                            print_dec(mCoordInfo.logicalChannel);
                            print_line("\r\n");
                            print_line("BeaconSpec...........0x");
                            print_hex((uint8_t *)(&mCoordInfo.superframeSpec), sizeof(mCoordInfo.superframeSpec), 1);
                            print_line("\r\n");
                            print_line("Link Quality...........0x");
                            print_hex((uint8_t *)(&mCoordInfo.linkQuality), sizeof(mCoordInfo.linkQuality), 1);
                            print_line("\r\n");

                            if (App_GetPollingEdState() == TRUE)
                            {
                                /* Device is RX off when idle */
                                /* Set RX on when idle to FALSE */
                                MAC_vPibSetRxOnWhenIdle(FALSE);

                                /* Allow sending a poll request */
                                mWaitPollConfirm = FALSE;

                                /* Initialize the poll interval */
                                mPollInterval = mDefaultValueOfPollIntervalSlow_c;

                                mTimer_c = TMR_AllocateTimer();
                            }
                            else
                            {
                                /* Device is RX on when idle */
                                /* Set RX on when idle to TRUE */
                                MAC_vPibSetRxOnWhenIdle(TRUE);
                            }

                            gState = stateAssociate;
                            OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtDummyEvent_c);
                        }
                    }
                    else
                    {

                    }
                }
                break;

            case stateStartCoordinator:
                if (gTaskEventFlags & gAppEvtStartCoordinator_c)
                {
                    /* Start up as a PAN Coordinator on the selected channel. */
                    print_line("\n\rStarting as PAN coordinator on channel ");
                    print_dec(mLogicalChannel);
                    print_line("\r\n");

                    if (App_StartCoordinator() == noError)
                    {
                        /* If the Start request was sent successfully to
                        the MLME, then goto Wait for confirm state. */
                        gState = stateStartCoordinatorWaitConfirm;
                    }
                }
                break;

            case stateStartCoordinatorWaitConfirm:
                /* Stay in this state until the Start confirm message
                arrives, and then goto the Listen state. */
                if (gTaskEventFlags & gAppEvtMessageFromMLME_c)
                {
                    if (App_WaitMsg((nwkMessage_t *)pMsgIn, gMlmeStartCnf_c) == noError)
                    {
                        print_line("\n\rStarted the coordinator with PAN ID 0x");
                        print_hex((uint8_t *)(&mPanId), sizeof(mPanId), 1);
                        print_line("\r\n");
                        print_line("\n\rReady to send and receive data over the UART.\n\r\n\r");

                        gState = stateListen;
                        OSA_EventSet(gTaskEvent, gAppEvtDummyEvent_c);
                    }
                    else
                    {

                    }
                }
                break;

            case stateAssociate:
                /* Associate to the PAN coordinator */
                print_line("\n\rAssociating to PAN coordinator on channel ");
                print_dec(mCoordInfo.logicalChannel);
                print_line("\r\n");

                if (App_SendAssociateRequest() == noError)
                {
                    gState = stateAssociateWaitConfirm;
                }
                break;

            case stateAssociateWaitConfirm:
                /* Stay in this state until the Associate confirm message
                arrives, and then goto the Listen state. */
                if (gTaskEventFlags & gAppEvtMessageFromMLME_c)
                {
                    if (pMsgIn)
                    {
                        if (App_WaitMsg((nwkMessage_t *)pMsgIn, gMlmeAssociateCnf_c) == noError)
                        {
                            if (App_HandleAssociateConfirm((nwkMessage_t *)pMsgIn) == noError)
                            {
                                print_line("Successfully associated with the coordinator.\n\r");
                                print_line("\n\rWe were assigned the short address 0x");
                                print_hex(maMyAddress, sizeof(maMyAddress), 1);
                                print_line("\r\n");
                                /* Print the app menu */
                                PrintMenu(cu8AppMenu, (serial_write_handle_t)g_connWriteHandle);

                                if (App_GetPollingEdState() == TRUE)
                                {
                                    /* Startup the timer for polling end device */
                                    TMR_StartLowPowerTimer(mTimer_c, gTmrSingleShotTimer_c, mPollInterval, AppPollWaitTimeout, NULL );
                                }

                                /* Go to the listen state */
                                gState = stateListen;
                                OSA_EventSet(gTaskEvent, gAppEvtDummyEvent_c);
                            }
                            else
                            {
                                print_line("\n\rAssociate Confirm wasn't successful... \n\r\n\r");
                                gState = stateScanActiveStart;
                                OSA_EventSet(gTaskEvent, gAppEvtDummyEvent_c);
                            }
                        }
                        else
                        {

                        }
                    }
                }
                break;

            case stateListen:
                /* Stay in this state forever.
                Transmit the data received on UART */
                if (gTaskEventFlags & gAppEvtMessageFromMLME_c)
                {
                    /* Get the message from MLME */
                    if (pMsgIn)
                    {
                        /* Process it */
                        App_HandleMlmeInput((nwkMessage_t *)pMsgIn);
                        /* Messages from the MLME must always be freed. */
                    }
                }
                break;

            default:
                break;
        }

        if (pMsgIn)
        {
            /* Messages must always be freed. */
            MSG_Free(pMsgIn);
            pMsgIn = NULL;
        }

        if (gTaskEventFlags & gAppEvtMessageFromMCPS_c)
        {
            /* Get the message from MCPS */
            pMsgIn =  MSG_QueueRemoveHead(&mMcpsNwkInputQueue);

            if (pMsgIn)
            {
                /* Process it */
                App_HandleMcpsInput((mcpsToNwkMessage_t *) pMsgIn);
                /* Messages from the MCPS must always be freed. */
                MSG_Free(pMsgIn);
                pMsgIn = NULL;
            }
        }

        /* Check for pending messages in the Queue */
        if (LIST_GetHead(&mMcpsNwkInputQueue))
        {
            OSA_EventSet(gTaskEvent, gAppEvtMessageFromMCPS_c);
        }

        if (LIST_GetHead(&mMlmeNwkInputQueue))
        {
            OSA_EventSet(gTaskEvent, gAppEvtMessageFromMLME_c);
        }

        if (gUseRtos_c == 0)
        {
            break;
        }
    }
}

/******************************************************************************
* App_Is154MlmeMessagePending
*
* Description: Checks if there are pending MLME messages in the input queue.
*
* Parameters: None
*
* Return: TRUE if messages are pending, FALSE otherwise
*
******************************************************************************/
bool App_Is154MlmeMessagePending(void)
{
    bool ret = FALSE;
     /* Check for existing messages in queue */
    if (MSG_QueueGetHead(&mMlmeNwkInputQueue) != NULL)
    {
        ret = TRUE;
    }

    return ret;
}

/******************************************************************************
* App_Is154McpsMessagePending
*
* Description: Checks if there are pending MCPS messages in the input queue.
*
* Parameters: None
*
* Return: TRUE if messages are pending, FALSE otherwise
*
******************************************************************************/
bool App_Is154McpsMessagePending(void)
{
    bool ret = FALSE;
     /* Check for existing messages in queue */
    if (MSG_QueueGetHead(&mMcpsNwkInputQueue) != NULL)
    {
        ret = TRUE;
    }

    return ret;
}

/******************************************************************************
* App_Welcome
*
* Description: Prints the welcome logo and main menu to the serial console.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_Welcome(void)
{
    /*Prints the Welcome screens in the terminal*/
    PrintMenu(cu8Logo, (serial_write_handle_t)g_connWriteHandle);
    PrintMenu(cu8MainMenu, (serial_write_handle_t)g_connWriteHandle);
}

/*************************************************************************
* Private functions
*************************************************************************/

/******************************************************************************
* get_MAC_instance
*
* Description: Returns the MAC instance ID. Initializes MAC if not already done.
*
* Parameters: None
*
* Return: MAC instance ID (uint32_t)
*
******************************************************************************/
static uint32_t get_MAC_instance(void)
{
    if (MacInstanceId == gInvalidInstanceId_c)
    {
        mac_15_4_init();
    }

    return MacInstanceId;
}

/******************************************************************************
* get_PHY_ctx
*
* Description: Returns the PHY context. Initializes MAC if not already done.
*
* Parameters: None
*
* Return: PHY context (uint8_t)
*
******************************************************************************/
static uint8_t get_PHY_ctx(void)
{
    if (MacInstanceId == gInvalidInstanceId_c)
    {
        mac_15_4_init();
    }

    return phy_ctx;
}

/******************************************************************************
* MAC_SetPib
*
* Description: Sets a MAC PIB (PAN Information Base) attribute value.
*              Allocates an MLME-SET.request message and sends it to the MAC.
*
* Parameters:
*   pibAttribute - [IN] The PIB attribute identifier to set
*   pPibValue    - [IN] Pointer to the attribute value to set
*   instanceId   - [IN] MAC instance identifier
*
* Return:
*   TRUE  - PIB attribute successfully set
*   FALSE - Failed to set attribute (allocation failure or invalid parameter)
*
******************************************************************************/
static bool_t MAC_SetPib(uint32_t pibAttribute, void *pPibValue, instanceId_t instanceId)
{
    mlmeMessage_t *mlmeMsg;
    nwkMessage_t syncCnf;

    mlmeMsg = MSG_Alloc(sizeof(mlmeMessage_t));

    if (mlmeMsg != NULL)
    {
        mlmeMsg->msgType = gMlmeSetReq_c;
        mlmeMsg->msgData.setReq.pibAttribute      = pibAttribute;
        mlmeMsg->msgData.setReq.pibAttributeIndex = 0;
        mlmeMsg->msgData.setReq.pibAttributeValue = pPibValue;

        if (gSuccess_c == NWK_MLME_SapHandler(mlmeMsg, &syncCnf, instanceId))
        {
            return TRUE;
        }
        else
        {
            MSG_Free(mlmeMsg);
        }
    }

    return FALSE;
}

/******************************************************************************
* MAC_GetPib
*
* Description: Retrieves a MAC PIB (PAN Information Base) attribute value.
*              Allocates an MLME-GET.request message, sends it to the MAC,
*              and copies the returned attribute value to the provided buffer.
*
* Parameters:
*   pibAttribute - [IN] The PIB attribute identifier to retrieve
*   pPibValue    - [OUT] Pointer to buffer where the attribute value will be stored
*   instanceId   - [IN] MAC instance identifier
*
* Return:
*   TRUE  - PIB attribute successfully retrieved
*   FALSE - Failed to retrieve attribute (allocation failure or invalid parameter)
*
******************************************************************************/
static bool_t MAC_GetPib(uint32_t pibAttribute, void *pPibValue, instanceId_t instanceId)
{
    mlmeMessage_t *mlmeMsg;
    nwkMessage_t syncCnf;

    mlmeMsg = MSG_Alloc(sizeof(mlmeMessage_t));

    if (mlmeMsg != NULL)
    {
        mlmeMsg->msgType = gMlmeGetReq_c;
        mlmeMsg->msgData.getReq.pibAttribute      = pibAttribute;
        mlmeMsg->msgData.getReq.pibAttributeIndex = 0;

        if (gSuccess_c == NWK_MLME_SapHandler(mlmeMsg, &syncCnf, instanceId))
        {
            memcpy(pPibValue, syncCnf.msgData.getCnf.pibAttributeValue, syncCnf.msgData.getCnf.pibAttributeLength);
            MEM_BufferFree(syncCnf.msgData.getCnf.pibAttributeValue);
            return TRUE;
        }
        else
        {
            MSG_Free(mlmeMsg);
        }
    }

    return FALSE;
}

/******************************************************************************
* PHY_SetPib
*
* Description: Sets a PHY PIB attribute value. Allocates a PLME-SET.request
*              message and sends it to the PHY layer.
*
* Parameters:
*   pibAttribute - [IN] The PHY PIB attribute identifier to set
*   pPibValue    - [IN] The attribute value to set (64-bit)
*   instanceId   - [IN] MAC instance identifier
*
* Return:
*   TRUE  - PHY PIB attribute successfully set
*   FALSE - Failed to set attribute (allocation failure or invalid parameter)
*
******************************************************************************/
static bool_t PHY_SetPib(uint32_t pibAttribute, uint64_t pPibValue, instanceId_t instanceId)
{
    macToPlmeMessage_t *plmeMsg;

    plmeMsg = MSG_Alloc(sizeof(macToPlmeMessage_t));

    if (plmeMsg != NULL)
    {
        plmeMsg->msgType = gPlmeSetReq_c;
        plmeMsg->msgData.setReq.PibAttribute      = (phyPibId_t)pibAttribute;
        plmeMsg->msgData.setReq.PibAttributeValue = pPibValue;

        if (gPhySuccess_c == MAC_PLME_SapHandler(plmeMsg, instanceId))
        {
            return TRUE;
        }
        else
        {
            MSG_Free(plmeMsg);
        }
    }

    return FALSE;
}

/******************************************************************************
* App_WaitMsg
*
* Description: Validates that a received message is of the expected type.
*
* Parameters:
*   pMsg    - [IN] Pointer to message to validate
*   msgType - [IN] Expected message type
*
* Return:
*   noError           - Message is valid and of expected type
*   allocationError   - Message pointer is NULL
*   invalidParamError - Message type does not match expected type
*
******************************************************************************/
static app_error App_WaitMsg(nwkMessage_t *pMsg, uint8_t msgType)
{
    /* Do we have a message? If not, the exit with error code */
    if (pMsg == NULL)
    {
        return allocationError;
    }

    /* Is it the expected message type? If not then exit with error code */
    if (pMsg->msgType != msgType)
    {
        return invalidParamError;
    }

    /* Found the expected message. Return with success code */
    return noError;
}

/******************************************************************************
* App_HandleMcpsInput
*
* Description: Processes MCPS messages (Data Confirm and Data Indication).
*              Handles received data and transmission confirmations.
*
* Parameters:
*   pMsgIn - [IN] Pointer to MCPS message
*
* Return: None
*
******************************************************************************/
static void App_HandleMcpsInput(mcpsToNwkMessage_t *pMsgIn)
{
    switch(pMsgIn->msgType)
    {
        /* The MCPS-Data confirm is sent by the MAC to the network
         or application layer when data has been sent. */
        case gMcpsDataCnf_c:
            if (mcPendingPackets)
            {
                mcPendingPackets--;
            }
            break;

        case gMcpsDataInd_c:
            /* The MCPS-Data indication is sent by the MAC to the network
               or application layer when data has been received. */

            /* We need to filter out packets that are not from other PANs */
            uint16_t networkPanId = ((App_GetCoordinatorState() == TRUE)? mPanId : mCoordInfo.coordPanId);

            if (pMsgIn->msgData.dataInd.dstPanId != networkPanId)
            {
                break;
            }

            /* We simply copy the received data to the UART. */
            (void) SerialManager_WriteBlocking((serial_write_handle_t)g_connWriteHandle, pMsgIn->msgData.dataInd.pMsdu, pMsgIn->msgData.dataInd.msduLength);

            if (App_GetPollingEdState() == TRUE)
            {
                /* Since we received data, the coordinator might have more to send. We
                    reduce the polling interval to raise the throughput while data is
                    available. */
                mPollInterval = mDefaultValueOfPollIntervalFast_c;
                /* Allow another MLME-Poll request. */
                mWaitPollConfirm = FALSE;
            }

            break;

        default:
            break;
    }
}

/******************************************************************************
* App_HandleMlmeInput
*
* Description: Processes MLME messages (Associate Indication, Comm Status, etc.).
*              Routes messages to appropriate handler functions.
*
* Parameters:
*   pMsg - [IN] Pointer to MLME message
*
* Return:
*   noError           - Message processed successfully
*   allocationError   - Message pointer is NULL
*   Other error codes from handler functions
*
******************************************************************************/
static app_error App_HandleMlmeInput(nwkMessage_t *pMsg)
{
    if (pMsg == NULL)
    {
        return allocationError;
    }

    /* Handle the incoming message. The type determines the sort of processing.*/
    switch (pMsg->msgType)
    {
        case gMlmeAssociateInd_c:
            print_line("Received an MLME-Associate Indication from the MAC\n\r");
            /* A device sent us an Associate Request. We must send back a response.  */
            return App_SendAssociateResponse(pMsg);

        case gMlmeCommStatusInd_c:
            /* Sent by the MLME after the Association Response has been transmitted. */
            print_line("Received an MLME-Comm-Status Indication from the MAC\n\r");
            /* Print the app menu */
            PrintMenu(cu8AppMenu, (serial_write_handle_t)g_connWriteHandle);
            break;

        case gMlmePollCnf_c:
            if (pMsg->msgData.pollCnf.status != gSuccess_c)
            {
              /* The Poll Confirm status was not successful. Usually this happens if
                 no data was available at the coordinator. In this case we start
                 polling at a lower rate to conserve power. */
              mPollInterval = mDefaultValueOfPollIntervalSlow_c;

              /* If we get to this point, then no data was available, and we
                 allow a new poll request. Otherwise, we wait for the data
                 indication before allowing the next poll request. */
              mWaitPollConfirm = FALSE;
            }
            break;

        default:
            break;
    }

    return noError;
}

/******************************************************************************
* MLME_NWK_SapHandlerCB
*
* Description: Callback function for MLME (MAC Layer Management Entity) messages.
*              Queues incoming MLME messages and sets an event for processing.
*
* Parameters:
*   pMsg       - [IN] Pointer to MLME message
*   instanceId - [IN] MAC instance identifier
*
* Return: gSuccess_c
*
******************************************************************************/
static resultType_t MLME_NWK_SapHandlerCB(nwkMessage_t* pMsg, instanceId_t instanceId)
{
    /* Put the incoming MLME message in the applications input queue. */
    MSG_QueueAddTail(&mMlmeNwkInputQueue, pMsg);
    OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtMessageFromMLME_c);
    return gSuccess_c;
}

/******************************************************************************
* MCPS_NWK_SapHandlerCB
*
* Description: Callback function for MCPS (MAC Common Part Sublayer) messages.
*              Queues incoming MCPS messages and sets an event for processing.
*
* Parameters:
*   pMsg       - [IN] Pointer to MCPS message
*   instanceId - [IN] MAC instance identifier
*
* Return: gSuccess_c
*
******************************************************************************/
static resultType_t MCPS_NWK_SapHandlerCB(mcpsToNwkMessage_t* pMsg, instanceId_t instanceId)
{
    /* Put the incoming MCPS message in the applications input queue. */
    MSG_QueueAddTail(&mMcpsNwkInputQueue, pMsg);
    OSA_EventSet((osa_event_handle_t)gTaskEvent, gAppEvtMessageFromMCPS_c);
    return gSuccess_c;
}

/******************************************************************************
* App_ClearUartCommandBuffer
*
* Description: Clears the UART command buffer and resets the buffer index.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
static void App_ClearUartCommandBuffer(void)
{
    memset(uartCmdBuffer, 0, MAX_UART_CMD_LENGTH);
    uartCmdBufferIndex = 0;
}