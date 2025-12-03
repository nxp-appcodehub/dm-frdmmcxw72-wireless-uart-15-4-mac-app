/*! *********************************************************************************
* Copyright 2025 NXP
* All rights reserved.
*
* \file
*
* SPDX-License-Identifier: BSD-3-Clause
********************************************************************************** */

/*
* This is the header file for the IEEE 802.15.4 MAC application layer.
* It defines the public API, state machine states, error codes, and configuration
* parameters for the 802.15.4 MAC application. The application supports both
* PAN Coordinator and End Device (polling and non-polling) modes.
*
* Key features:
* - Application state machine definitions
* - Error code enumeration
* - MAC/PHY PIB configuration functions
* - Network scanning, association, and data transmission APIs
* - Low-power mode support for polling end devices
* - UART data transmission over 802.15.4
*
*/

#ifndef MAC_802154_H_
#define MAC_802154_H_

#include "MacInterface.h"
#include "fwk_timer_manager.h"

#include "app.h"

/************************************************************************************
*************************************************************************************
* Public macros
*************************************************************************************
************************************************************************************/

/*! Maximum number of outstanding data packets allowed in transmission queue */
#define mDefaultValueOfMaxPendingDataPackets_c 32

/*! The slow polling interval is used if the coordinator had no data last time 
 *  we polled. Value in milliseconds (~5 seconds). */
#define mDefaultValueOfPollIntervalSlow_c 5000 /* ~(0.001*mDefaultValueOfPollIntervalSlow_c) secs */

/*! The fast polling interval is used if the coordinator had data last time we
 *  polled, thus we increase the bandwidth while data is available. 
 *  Value in milliseconds (~200 ms). */
#define mDefaultValueOfPollIntervalFast_c 200 /* ~(0.001*mDefaultValueOfPollIntervalFast_c) secs */

#define mDefaultValueOfChannelMask_c (0x07FFF800)

/* 802.15.4 default parameter defines */
#define NETWORK_CHANNEL       11
#define NETWORK_SHORT_ADDRESS 0xCAFE

/************************************************************************************
*************************************************************************************
* Public type definitions
*************************************************************************************
************************************************************************************/

/*! Application state machine states enumeration */
enum {
  /* Common states */
  stateInit,                          /*!< Initial state - waiting for user input */
  stateListen,                        /*!< Listening state - ready to send/receive data */

  /* Coordinator states */
  stateScanEdStart,                   /*!< Start Energy Detection scan */
  stateScanEdWaitConfirm,            /*!< Wait for ED scan confirm */
  stateStartCoordinator,             /*!< Start PAN coordinator */
  stateStartCoordinatorWaitConfirm,  /*!< Wait for coordinator start confirm */

  /* End device states */
  stateScanActiveStart,              /*!< Start Active scan for networks */
  stateScanActiveWaitConfirm,        /*!< Wait for Active scan confirm */
  stateAssociate,                    /*!< Send association request */
  stateAssociateWaitConfirm          /*!< Wait for association confirm */
};

/*! Application error codes enumeration */
typedef enum {
    noError = 0,           /*!< Operation completed successfully */
    allocationError = 1,   /*!< Memory allocation failed */
    invalidParamError = 2, /*!< Invalid parameter provided */
    macError = 3,          /*!< MAC layer error occurred */
} app_error;

/************************************************************************************
*************************************************************************************
* Public memory declarations
*************************************************************************************
************************************************************************************/

/************************************************************************************
*************************************************************************************
* Public function prototypes
*************************************************************************************
************************************************************************************/

/******************************************************************************
* App_StartScan
*
* Description: Initiates a MAC scan operation of the specified type.
*
* Parameters:
*   scanType - [IN] Type of scan (gScanModeED_c, gScanModeActive_c,
*                   gScanModePassive_c, or gScanModeOrphan_c)
*
* Return:
*   noError           - Scan started successfully
*   invalidParamError - Invalid scan parameters
*   allocationError   - Failed to allocate message buffer
*
******************************************************************************/
app_error App_StartScan(macScanType_t scanType);

/******************************************************************************
* App_HandleScanEdConfirm
*
* Description: Processes Energy Detection scan results and selects the channel
*              with least occupancy for coordinator startup.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_HandleScanEdConfirm(void);

/******************************************************************************
* App_HandleScanActiveConfirm
*
* Description: Processes Active scan results and selects the best coordinator
*              to associate with based on link quality.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_HandleScanActiveConfirm(void);

/******************************************************************************
* App_StartCoordinator
*
* Description: Starts the device as a PAN coordinator on the selected channel.
*
* Parameters: None
*
* Return:
*   noError           - Coordinator start request sent successfully
*   invalidParamError - Invalid start parameters
*   allocationError   - Failed to allocate message buffer
*
******************************************************************************/
app_error App_StartCoordinator(void);

/******************************************************************************
* App_SendAssociateRequest
*
* Description: Sends an association request to join a PAN coordinator.
*
* Parameters: None
*
* Return:
*   noError           - Association request sent successfully
*   invalidParamError - Invalid association parameters
*   allocationError   - Failed to allocate message buffer
*
******************************************************************************/
app_error App_SendAssociateRequest(void);

/******************************************************************************
* App_SendAssociateResponse
*
* Description: Sends an association response to a device requesting to join
*              the PAN. Assigns a short address to the device.
*
* Parameters:
*   pMsgIn - [IN] Pointer to the MLME-ASSOCIATE.indication message
*
* Return:
*   noError           - Association response sent successfully
*   invalidParamError - Invalid response parameters
*   allocationError   - Failed to allocate message buffer
*
******************************************************************************/
app_error App_SendAssociateResponse(nwkMessage_t *pMsgIn);

/******************************************************************************
* App_HandleAssociateConfirm
*
* Description: Processes the association confirm message and extracts the
*              assigned short address.
*
* Parameters:
*   pMsg - [IN] Pointer to the MLME-ASSOCIATE.confirm message
*
* Return:
*   noError  - Association successful
*   macError - Association failed
*
******************************************************************************/
app_error App_HandleAssociateConfirm(nwkMessage_t *pMsg);

/******************************************************************************
* App_TransmitUartDataOver154
*
* Description: Transmits data received from UART over the 802.15.4 network
*              to the peer device.
*
* Parameters:
*   UartInput - [IN] Pointer to data buffer to transmit
*   length    - [IN] Length of data in bytes
*
* Return: None
*
******************************************************************************/
void App_TransmitUartDataOver154(uint8_t *UartInput, size_t length);

/******************************************************************************
* mac_15_4_init
*
* Description: Initializes the MAC layer, binds to MAC instance, and registers
*              SAP handlers.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void mac_15_4_init(void);

/******************************************************************************
* MAC_vPibSetMinBe
*
* Description: Sets the MAC PIB minimum backoff exponent attribute.
*
* Parameters:
*   u8MinBe - [IN] Pointer to minimum backoff exponent value
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetMinBe(uint8_t *u8MinBe);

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
void MAC_vPibSetMaxCsmaBackoffs(uint8_t *u8MaxCsmaBackoffs);

/******************************************************************************
* MAC_vPibSetRxOnWhenIdle
*
* Description: Sets the MAC PIB RxOnWhenIdle attribute to control receiver
*              behavior during idle periods.
*
* Parameters:
*   bNewState - [IN] TRUE to keep receiver on when idle, FALSE to turn off
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetRxOnWhenIdle(bool_t bNewState);

/******************************************************************************
* MAC_vPibSetExtendedAddress
*
* Description: Sets the MAC PIB extended (64-bit IEEE) address attribute.
*
* Parameters:
*   u64ExtAddr - [IN] Pointer to 64-bit extended address
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetExtendedAddress(uint64_t *u64ExtAddr);

/******************************************************************************
* MAC_vPibSetAutoRequest
*
* Description: Sets the MAC PIB auto request attribute to control automatic
*              data request transmission after beacon reception.
*
* Parameters:
*   bAutoRequest - [IN] Pointer to auto request enable flag
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetAutoRequest(bool_t *bAutoRequest);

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
void MAC_vPibSetShortAddress(uint16_t *u16ShortAddr);

/******************************************************************************
* MAC_vPibSetAssociationPermit
*
* Description: Sets the MAC PIB association permit attribute to allow or deny
*              device associations.
*
* Parameters:
*   bAssocPermit - [IN] TRUE to permit associations, FALSE to deny
*
* Return: None
*
******************************************************************************/
void MAC_vPibSetAssociationPermit(bool_t bAssocPermit);

/******************************************************************************
* PHY_vPibSetChannel
*
* Description: Sets the PHY PIB current operating channel.
*
* Parameters:
*   channel - [IN] Channel number (11-26 for 2.4 GHz band)
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetChannel(uint8_t channel);

/******************************************************************************
* PHY_vPibSetCcaMode
*
* Description: Sets the PHY PIB Clear Channel Assessment (CCA) mode.
*
* Parameters:
*   cca_type - [IN] CCA mode type (energy detection, carrier sense, or both)
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetCcaMode(uint8_t cca_type);

/******************************************************************************
* PHY_vPibSetTxPower
*
* Description: Sets the PHY PIB transmit power level.
*
* Parameters:
*   tx_power - [IN] Transmit power in dBm
*
* Return: None
*
******************************************************************************/
void PHY_vPibSetTxPower(int8_t tx_power);

/******************************************************************************
* vAppApiMcpsRequest
*
* Description: Sends an MCPS request message to the MAC layer.
*
* Parameters:
*   mcpsMsg      - [IN] Pointer to MCPS request message
*   sync_confirm - [OUT] Pointer to synchronous confirm result
*
* Return: None
*
******************************************************************************/
void vAppApiMcpsRequest(nwkToMcpsMessage_t *mcpsMsg, resultType_t *sync_confirm);

/******************************************************************************
* vAppApiMlmeRequest
*
* Description: Sends an MLME request message to the MAC layer.
*
* Parameters:
*   mlmeMsg      - [IN] Pointer to MLME request message
*   sync_confirm - [OUT] Pointer to synchronous confirm result
*
* Return: None
*
******************************************************************************/
void vAppApiMlmeRequest(mlmeMessage_t *mlmeMsg, resultType_t *sync_confirm);

/******************************************************************************
* InitApp
*
* Description: Initializes the application, including serial manager and
*              initial state setup.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void InitApp(void);

/******************************************************************************
* App_Get154State
*
* Description: Returns the current application state machine state.
*
* Parameters: None
*
* Return: Current application state
*
******************************************************************************/
uint8_t App_Get154State(void);

/******************************************************************************
* App_15_4_Init
*
* Description: Initializes the 802.15.4 application framework including memory
*              manager, timer manager, MAC layer, and message queues.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_15_4_Init(void);

/******************************************************************************
* App_15_4_Thread
*
* Description: Main application task that implements the state machine and
*              processes events from UART, MLME, and MCPS.
*
* Parameters: None
*
* Return: None
*
******************************************************************************/
void App_15_4_Thread(void);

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
void App_Welcome(void);

/******************************************************************************
* App_Is154MlmeMessagePending
*
* Description: Checks if there are pending MLME messages in the input queue.
*
* Parameters: None
*
* Return: TRUE if MLME messages are pending, FALSE otherwise
*
******************************************************************************/
bool App_Is154MlmeMessagePending(void);

/******************************************************************************
* App_Is154McpsMessagePending
*
* Description: Checks if there are pending MCPS messages in the input queue.
*
* Parameters: None
*
* Return: TRUE if MCPS messages are pending, FALSE otherwise
*
******************************************************************************/
bool App_Is154McpsMessagePending(void);

/******************************************************************************
* App_SetLowPowerState
*
* Description: Sets the low power mode state for the device.
*
* Parameters:
*   state - [IN] TRUE to enable low power mode, FALSE to disable
*
* Return: None
*
******************************************************************************/
void App_SetLowPowerState(bool_t state);

/******************************************************************************
* App_GetLowPowerState
*
* Description: Gets the current low power mode state.
*
* Parameters: None
*
* Return: TRUE if low power mode is enabled, FALSE otherwise
*
******************************************************************************/
bool_t App_GetLowPowerState(void);

/******************************************************************************
* AppPollWaitTimeout
*
* Description: Timer callback function for polling end devices. Sends periodic
*              poll requests to the coordinator to check for pending data.
*
* Parameters:
*   pData - [IN] User data pointer (unused)
*
* Return: None
*
******************************************************************************/
void AppPollWaitTimeout(void *pData);

#endif /* MAC_802154_H_ */
