# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## FRDM MCXW72 802.15.4 MAC application with wireless UART support
This application demonstrates the use of the IEEE 802.15.4 MAC layer for wireless communication. It supports both PAN Coordinator and End Device roles, with options for different power modes and receiver configurations.

![app_overview](images/image.png)

## Features

- **PAN Coordinator Mode**: Create and manage a 802.15.4 network
- **End Device Modes**:
  - RX-on when idle (always listening)
  - RX-off when idle with polling (no low power)
  - RX-off when idle with polling (with low power support)
- **Channel Management**: Set and scan channels (11-26)
- **UART Data Bridge**: Send/receive data over 802.15.4 via UART
- **Energy Detection Scanning**: Find the best channel with least interference
- **Active Scanning**: Discover available coordinators
- **Association**: Automatic device association with coordinators
- **Low Power Support**: Optional low power modes for battery-operated devices

#### Boards: FRDM-MCXW72
#### Categories: Wireless Connectivity
#### Peripherals: UART, 802.15.4, GPIO
#### Toolchains: VS Code, GCC

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Running the demo](#step4)
5. [Support](#step5)
6. [Release Notes](#step6)

## 1. Software<a name="step1"></a>
- Visual Studio Code
- MCUXpresso for VS code extension
- Serial terminal application
- git for version control
- [Secure Provisioning SDK tool (SPSDK)](https://www.nxp.com/design/design-center/software/development-software/secure-provisioning-sdk-spsdk:SPSDK) for NBU flashing

## 2. Hardware<a name="step2"></a>
- 2 x NXP FRDM-MCXW72
- USB Type-C cable for power and serial communication
- Terminal emulator (e.g., PuTTY, Tera Term, minicom)

## 3. Setup<a name="step3"></a>

The following steps are required to setup and run the application.

### 3.1 Step 1 - Import project in VS Code

Clone this repository to your local machine:

```
git clone https://github.com/nxp-appcodehub/dm-frdmmcxw72-wireless-uart-15-4-mac-app.git
```

In VS Code, open the MCUXpresso for VS Code extension, then in `Quickstart Panel`, click on `Import project`. In the newly opened window, click on `Folder`, navigate to the cloned repository folder, and click `Open`. The extension will search for standalone projects and in the upper part of the window, the found compatible MCUXpresso CMAKE project will be displayed as `armgcc`. Click on it and then click `Import` to import the project. The project will appear in the lower left part of the window, in the `Projects` panel.

![import](images/import.png)

### 3.2 Step 2 - Write the NBU

The architecture of the MCX W72 wireless application requires two binaries to be flashed on the board: the main application and the NBU (Narrow Band Unit) firmware. The NBU firmware is responsible for managing the 802.15.4 radio operations.

The NBU binary is available in the NXP SDK which can be downloaded either from [MCUXpresso SDK Builder](https://mcuxpresso.nxp.com/select) (in the downloaded zip archive for FRDM MCXW72, path `middleware\wireless\ieee-802.15.4\bin\mcxw72`) or from the [NXP SDK Github repository](https://mcuxpresso.nxp.com/mcuxsdk/latest/html/gsd/repo.html).
A more direct path to the binary without downloading the SDK is [this one](https://github.com/nxp-mcuxpresso/mcuxsdk-middleware-ieee_802.15.4/tree/release/25.12.00/bin/mcxw72). The required binary file name is `mcxw72_nbu_ble_15_4_dyn_mac.bin`.

The application in this repository works with the binary from SDK 25.12.00.

[Secure Provisioning SDK tool (SPSDK)](https://www.nxp.com/design/design-center/software/development-software/secure-provisioning-sdk-spsdk:SPSDK) is required to handle NBU updates. This tool can be installed using Python:

```
pip install spsdk
```

Note: There might be some dependencies that cause conflicts with already installed Python modules. However, blhost tool is still installed and can be used.

### Flashing the `NBU` image

`NBU` image should be written only when a new NXP SDK is released. [SPSDK](#spsdk) needs to be installed before this step.

It is necessary to work with the matching `NBU` image for the SDK version of the application you are working with. This means that when you download your SDK, prior to loading any wireless SDK example, update your `NBU` image with the SDK provided binaries. For `FRDM` users, please write the following binary:

```middleware/wireless/ieee-802.15.4/bin/mcxw72/mcxw72_nbu_ble_15_4_dyn_mac.bin```

  1. Before writing the image, please make sure that FRDM-MCXW72 is in `ISP` mode by keeping the `SW3` button (also named `ISP`) pressed while connecting the MCXW72 board to an USB port (unplug the board if already connected to an USB port).

  2. Once the device is connected, you may find the assigned port by running:

```
  nxpdevscan
```

  3. Erase previous NBU firmware:
```
  blhost -p COM_PORT -- flash-erase-all 2
````

  4. Flash new NBU binary:

```
  blhost -p COM_PORT write-memory 0x48800000 .\mcxw72_nbu_ble_15_4_dyn_mac.bin
```

  5. Reset the board.

### 3.3 Step 3 - Build and debug the application in VS Code

In order to build the application binary, in the `Projects` panel, where the imported application `armgcc` resides, you need to click on the icon for the build action, highlighted with a green square in the image below. For a clean build, right click on the project and press `Pristine build`.

For debugging, after attaching the board via the USB cable, click on the debug icon (the play button), highlighted with a red square in the image below. The debugger will start and the application will run on the board.

![import](images/build_debug.png)

#### Known issue
Importing the standalone project in VS Code with the MCUXpresso extension may result in a bug leading to the application not being able to successfully build. The error encountered when building the application may be the following:
```
cmake:152 (message):
  Could not find toolchain file:
  /path_to_app/frdmmcxw72_15_4_mac_app/armgcc/armgcc.cmake
Call Stack (most recent call first):
  CMakeLists.txt:34 (project)
```

This error occurs because of a bug in the generated files by the import. The fix for this issue is the following:
1. Navigate to the `CMakePresets.json` file in the project panel. This can be found in the `Project Files` dropdown.
2. Find the ``` "toolchainFile": "${sourceDir}/armgcc.cmake", ``` line entry and modify it to ``` "toolchainFile": "${sourceDir}/cmake/toolchain/armgcc.cmake", ```.
3. Right click on the project and press `Pristine build` to perform a clean build.

![import](images/workaround.png)

## 4. Running the demo<a name="step4"></a>

### Initial Setup

1. Connect the first board to your PC via USB.
2. Open a serial terminal with these settings:
   - Baud rate: 115200
   - Data bits: 8
   - Parity: None
   - Stop bits: 1
   - Flow control: None

3. Reset the board
4. You should see the welcome screen:
```
 ####         ######      ##### ##########
 ######      # ######    ##### #############
 #######     ## ######  ##### ###############
 ########    ### ########### ####       #####
 #### #####  #### ######### #####       #####
 ####  ##### #### ######### #################
 ####   ######## ########### ###############
 ####     ##### ######  ##### ############
 ####      ### ######    ##### ##
 ####       # ######      ##### #
         802.15.4 MAC Demo
 -Press 'h' to see the available commands

  802.15.4 MAC app Interface shortcuts
------------------------------------------
 -Input [c] to start app in PAN Coordinator mode
 -Input [e] to start app in RX on when idle end device
 -Input [p] to start app in RX off when idle end device (no low power)
 -Input [l] to start app in RX off when idle end device (with low power)
 -Input [f] to factory reset the device
 -Input [ch] to show current channel
 -Input [ch <11-26>] to set channel to a value between 11 and 26
 -Input [h] to Show this help

IEEE802.15.4 application is initialized and ready.

```

Starting the device as a PAN coordinator has the following flow:
1. First, as optional step, user can select the 802.15.4 channel on which the network will be created (default setting is 11). This can be done by inputting [ch <11-26>] command.
2. Then, by inputting [c], the device will start in PAN Coordinator mode. In this step, if the channel was set before (as per step 1), the energy scan results will be ignored and the network will be started on the set channel. If no channel was set prior to the start, the application will perform an energy scan to find the best available channel and will start the network on that channel.
3. The PAN coordinator will display the 802.15.4 network configuration details such as PAN ID and channel. The PAN ID is randomly generated.
```
Starting as PAN coordinator on channel 15
Sending the MLME-Start Request message to the MAC...
Done!
Started the coordinator with PAN ID 0x442B
```
4. The PAN coordinator is now ready to accept association requests from end devices.

Starting the device as an end device has the following flow:
1. Type the desired end device type command:
   1. Input [e] to start the device in RX on when idle mode. The device in this mode will always have the radio transceiver on to listen for messages over the network channel.
   2. Input [p] to start the device in RX off when idle mode (no low power). The device in this mode will have the radio transceiver switched off when idle, to simulate power reduction. The device in this mode will request data from the PAN coordinator via data poll mechanism on a periodic timer. The PAN coordinator device will store the packets in the indirect queue until the end device polls for data.
   3. Input [l] to start the device in RX off when idle mode (with low power). The device in this mode operates the same as the one in the previous mode, the difference being that it simulates a full low power device. The UART interface in this mode will be used to just print the received messages from the peer device.

After the devices are joined to the network, user can input `start` and press ENTER to start the data transfer. The application will send messages between the PAN coordinator and the end device.

## 5. Support<a name="step5"></a>
Reach out to NXP Wireless Community page for more support - NXP Wireless Community

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXW72-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-WIRELESS%20CONNECTIVITY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=wireless_connectivity)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-UART-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=uart)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-802.15.4-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=802154)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-GPIO-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=gpio)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-VS%20CODE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=vscode)
[![Toolchain badge](https://img.shields.io/badge/Toolchain-GCC-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=gcc)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 6. Release Notes<a name="step6"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | December 11<sup>th</sup> 2025 |