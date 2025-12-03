/*! *********************************************************************************
* Copyright 2025 NXP
* All rights reserved.
*
* \file
*
* SPDX-License-Identifier: BSD-3-Clause
********************************************************************************** */

/*
* This is the main entry point for the IEEE 802.15.4 MAC application.
* It initializes the hardware, services, and application components, then enters
* the main application loop. The application supports both bare-metal and RTOS
* execution modes, and includes optional low-power mode support.
*
* Main responsibilities:
* - Hardware and platform initialization
* - Service initialization (timers, serial manager, low power, etc.)
* - Application initialization and welcome screen display
* - Main execution loop with task processing
* - Low-power mode entry when idle (if enabled)
*/

/************************************************************************************
*************************************************************************************
* Include
*************************************************************************************
************************************************************************************/
#include "fsl_os_abstraction.h"
#include "fwk_platform.h"
#if defined(gAppLowpowerEnabled_d) && (gAppLowpowerEnabled_d > 0)
#include "PWR_Interface.h"
#endif

#include "mac_154_app.h"

/************************************************************************************
*************************************************************************************
* Public memory declarations
*************************************************************************************
************************************************************************************/

/*! Logo string array displayed on application startup
 *  Contains ASCII art banner and application title */
char * const cu8Logo[]={
  "\f\r\n",
  "\n\n\r\n",
  " ####         ######      ##### ##########\n\r",
  " ######      # ######    ##### #############\n\r",
  " #######     ## ######  ##### ###############\n\r",
  " ########    ### ########### ####       #####\n\r",
  " #### #####  #### ######### #####       #####\n\r",
  " ####  ##### #### ######### #################\n\r",
  " ####   ######## ########### ###############\n\r",
  " ####     ##### ######  ##### ############\n\r",
  " ####      ### ######    ##### ##\n\r",
  " ####       # ######      ##### #\n\r\n\r",
  "\r         802.15.4 MAC Demo\n\r"           ,
  "\r\n -Press 'h' to see the available commands",
  NULL  /* NULL terminator for array iteration */
};

/*! Main menu string array displayed at application startup
 *  Shows available commands for device role selection */
char * const cu8MainMenu[]={
  "\f\r  802.15.4 MAC app Interface shortcuts\n",
  "\r------------------------------------------\n",
  "\r -Input [c] to start app in PAN Coordinator mode\n",
  "\r -Input [e] to start app in RX on when idle end device\n",
  "\r -Input [p] to start app in RX off when idle end device (no low power)\n",
  "\r -Input [l] to start app in RX off when idle end device (with low power)\n",
  "\r -Input [ch] to show current channel\n",
  "\r -Input [ch <11-26>] to set channel to a value between 11 and 26\n",
  "\r -Input [h] to Show this help\n",
  NULL  /* NULL terminator for array iteration */
};

/*! Application menu string array displayed during runtime
 *  Shows available commands when device is in listen state */
char * const cu8AppMenu[]={
  "\r -Input [start] to start sending UART input over 802.15.4 connection\n",
  NULL  /* NULL terminator for array iteration */
};

/************************************************************************************
*************************************************************************************
* Public functions
*************************************************************************************
************************************************************************************/

/******************************************************************************
* main
*
* Description: Main entry point of the application. Initializes all system
*              components and enters the main execution loop. Handles both
*              bare-metal and RTOS execution modes.
*
* Initialization sequence:
*   1. Initialize OSA (Operating System Abstraction)
*   2. Initialize hardware (clocks, pins, peripherals)
*   3. Initialize NBU and multicore (if applicable)
*   4. Initialize application services (timers, serial, low power, etc.)
*   5. Initialize 802.15.4 MAC application
*   6. Display welcome screen
*   7. Enter main loop
*
* Main loop operation:
*   - Process OSA tasks
*   - Execute 802.15.4 application state machine
*   - Enter low power mode when idle (if enabled and conditions met)
*
* Parameters: None
*
* Return:
*   0 - Normal exit (never reached in typical operation)
*
* Notes:
*   - Function never returns in normal operation
*   - Low power entry requires:
*     * Low power mode enabled (gAppLowpowerEnabled_d)
*     * Application low power state set to TRUE
*     * No pending tasks or messages
*   - Interrupts are disabled during low power entry check to prevent race conditions
*
******************************************************************************/
int main(void)
{
    /* Initialize OSA: should be called before any other OSA API
     * Sets up the operating system abstraction layer for task management */
    OSA_Init();

    /* Initialize board hardware components:
     * - System clocks
     * - Pin multiplexing
     * - Debug console
     * - Peripherals (UART, timers, etc.) */
    BOARD_InitHardware();

#if defined(USE_NBU) && (USE_NBU == 1)
    /* Initialize the Network Coprocessor Unit (NBU) for devices with
     * separate radio processor */
    PLATFORM_InitNbu();

    /* Initialize multicore communication infrastructure for host-NBU interaction */
    PLATFORM_InitMulticore();
#endif /* defined(USE_NBU) && (USE_NBU == 1) */

    /* Start Application services:
     * - Timer manager for software timers
     * - Serial manager for UART communication
     * - Low power manager (if enabled)
     * - LED and button drivers
     * - Other board-specific services */
    APP_InitServices();

    /* Initialize application-specific components:
     * - Serial interface handles
     * - UART callback registration
     * - Initial state machine state */
    InitApp();

    /* Initialize 802.15.4 MAC layer and application framework:
     * - Memory manager
     * - Timer manager
     * - MAC layer binding
     * - Event handling
     * - Message queues */
    App_15_4_Init();

    /* Display welcome logo and main menu on serial console */
    App_Welcome();

    /* Start scheduler timer for bare-metal mode
     * (not needed for RTOS mode as scheduler handles timing) */
#if (FSL_OSA_BM_TIMER_CONFIG != FSL_OSA_BM_TIMER_NONE)
    OSA_TimeInit();
#endif

    /* Main application loop - runs indefinitely */
    while (TRUE)
    {
        /* Process all pending OSA tasks
         * In bare-metal mode: processes task queue
         * In RTOS mode: yields to scheduler */
        OSA_ProcessTasks();

        /* Execute 802.15.4 application state machine:
         * - Process UART input
         * - Handle MLME messages
         * - Handle MCPS messages
         * - Execute state-specific logic */
        App_15_4_Thread();

        /* Disable interrupts to atomically check low power entry conditions
         * Prevents race condition where interrupt occurs between check and WFI */
        OSA_DisableIRQGlobal();

        /* Check if application is configured for low power operation */
        if (App_GetLowPowerState() == TRUE)
        {
            /* Check if system is idle and can enter low power:
             * - No tasks ready to run
             * - No pending MLME messages
             * - No pending MCPS messages */
            if (( OSA_TaskShouldYield() == FALSE ) &&
                ( App_Is154MlmeMessagePending() == FALSE ) &&
                ( App_Is154McpsMessagePending() == FALSE ))
            {
#if defined(gAppLowpowerEnabled_d) && (gAppLowpowerEnabled_d > 0)
                /* Enter low power mode using PWR framework
                 * Parameter 0U means no timeout (wake on event only)
                 * PWR module will:
                 * - Determine deepest allowable low power mode
                 * - Configure wake-up sources
                 * - Execute low power entry sequence
                 * - Restore system state on wake-up */
                (void) PWR_EnterLowPower(0U);
#else
                /* If low power framework not enabled, use simple WFI (Wait For Interrupt)
                 * CPU enters sleep mode until next interrupt occurs */
                __WFI();
#endif
            }
        }

        /* Re-enable interrupts after low power check/entry
         * System can now respond to interrupts normally */
        OSA_EnableIRQGlobal();
    }

    /* Should never reach here in normal operation
     * If we do, it indicates a critical error */
    assert(0);
    return 0;
}
