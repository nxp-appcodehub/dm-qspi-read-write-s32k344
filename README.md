# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## QSPI Flash Memory Read/Write demo for FRDM-A-S32K344
This demo shows how to configure and use the QuadSPI (QSPI), Clock, and GPIO drivers from the Real-Time Drivers (RTD) package on the FRDM-A-S32K344 Evaluation Board using S32 Design Studio. The example demonstrates external SPI flash memory communication with a Winbond W25Q64JV device, performing device identification via JEDEC ID and status register readout followed by continuous sector erase, page write, read-back, and data integrity verification, with RGB LED feedback via GPIO to indicate operation progress and pass/fail status.

#### Boards: FRDM-A-S32K344
#### Categories: Memory
#### Peripherals: FLASH, SPI
#### Toolchains: S32 Design Studio IDE

## Table of Contents
1. [Software and Tools](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Support](#step5)
6. [Release Notes](#step6)

## 1. Software and Tools<a name="step1"></a>
This example was developed using the FRDM Automotive Bundle for S32K3 + S32M27. To download and install the complete software and tools ecosystem, use the following link:
- [ FRDM Automotive S32K3 + S32M27 Board Installation Package](https://www.nxp.com/app-autopackagemgr/automotive-software-package-manager:AUTO-SW-PACKAGE-MANAGER?currentTab=0&selectedDevices=S32K3&applicationVersionID=203)

## 2. Hardware<a name="step2"></a>
### 2.1 Required Hardware
- Personal Computer
- Type-C USB cable
- [FRDM-A-S32K344](https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-A-S32K344)
 [<p><img src="https://www.nxp.com/assets/images/en/dev-board-image/FRDM-A-S32K344-TOP.png" width="400"/></p>](https://www.nxp.com/assets/images/en/dev-board-image/FRDM-A-S32K344-TOP.png)

### 2.2 Debugger Connection
- Connect the Type-C USB cable to PC and FRDM-A-S32K344 board for power supply and debugging

## 3. Setup<a name="step3"></a>

### 3.1 Import the Project into S32 Design Studio IDE
1. Open S32 Design Studio IDE, in the Dashboard Panel, choose **Import project from Application Code Hub**.
   [<p align="center"><img src="images/import_project_1.png" width="400"/></p>](./images/import_project_1.png)

2. Find the demo by searching: [dm-qspi-read-write-s32k344](https://mcuxpresso.nxp.com/appcodehub?search=dm-qspi-read-write-s32k344)
3. Open the project, click the **GitHub link**, S32 Design Studio IDE will automatically retrieve project attributes, then click **Next>**.
    [<p align="center"><img src="images/import_project_3.png" width="600"/></p>](./images/import_project_3.png)

4. Select **main** branch and then click **Next>**.

5. Select your local path for the repo in **Destination->Directory:** window. The S32 Design Studio IDE will clone the repo into this path, click **Next>**.

6. Select **Import existing Eclipse projects** then click **Next>**.

7. Select the project in this repo (only one project in this repo) then click **Finish**.

### 3.2 Generating, Building and Running the Example
1. In Project Explorer, right-click the project and select **Update Code and Build Project**. This will generate the configuration (Pins, Clocks, Peripherals), update the source code and build the project using the active configuration (e.g. Debug_FLASH).

   Make sure the build completes successfully and the *.elf file is generated without errors.
[<p align="center"><img src="images/update_and_build.png" width="200"/></p>](./images/update_and_build.png)
Press **Yes** in the **SDK Component Management** pop-up window to continue.

2. Go to **Debug** and select **Debug Configurations**. There will be a debug configuration for this project:
[<p align="center"><img src="images/Debug_config.png" width="200"/></p>](./images/Debug_config.png)

        Configuration Name                  Description
        -------------------------------     -----------------------
        $(example)_debug_flash_pemicro      Debug the FLASH configuration using PEmicro probe

    Select the desired debug configuration and click on **Debug**. Now the perspective will change to the **Debug Perspective**.
    Use the controls to manage the program flow.

## 4. Results<a name="step4"></a>
After flashing and running the application on the FRDM-A-S32K344, the onboard RGB LED provides a real-time visual indication of each phase of the W25Q128 external QSPI flash test:

[<p align="center"><img src="images/FRDM-A-S32K344-QSPI-Demo.gif" width="400"/></p>](./images/FRDM-A-S32K344-QSPI-Demo.gif)

A steadily repeating Red → Blue → Red → Blue → Green blink pattern across all four sectors confirms that the QSPI interface, sector erase, page program, and read-back are all operating correctly.

#### Initialisation & ID Check (one-time)

- Blue LED (1.5 s) — QSPI controller and memory initialised successfully; JEDEC Read ID returned a valid, non-zero manufacturer byte.
- Yellow LED (1 s) — Phase 1 device-info collection in progress (JEDEC ID 0xEF 0x40 0x17 validated, status registers SR1/SR2/SR3 read).
- Green LED (1 s) — Device info confirmed; ready to enter the continuous test loop.

#### Continuous Erase / Write / Read-Back Loop (repeats indefinitely over the last 4 sectors)

#### For each sector the LED sequence is:

- Red blink — 4 KB sector erase in progress.
- Blue blink — Erase verification (read-back confirms all 0xFF).
- Red blinks (per page) — Page-program operations (256-byte pages, deterministic pattern).
- Blue blinks (per page) — Read-back and byte-by-byte verification against the written pattern.
- Green LED (1.5 s) — Sector test passed; passCount incremented.
- Red LED (0.5 s) — Sector test failed; failCount, lastErrorCode, and lastErrorAddr updated for debugging.
#### Fatal-Error Indicator

If initialisation fails before entering the main loop, the red LED blinks N times (where N = the error code: 1 = controller init, 2 = memory init, 10 = JEDEC ID mismatch) followed by a 1.5 s pause, repeating indefinitely.  

## 5. Support<a name="step5"></a>
For general technical questions related to NXP microcontrollers, please use the [NXP Community Forum](https://community.nxp.com/).
#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;A&ndash;S32K344-blue)](https://mcuxpresso.nxp.com/appcodehub?boards=FRDM-A-S32K344)

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-MEMORY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=memory)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-FLASH-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=flash)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-SPI-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=SPI)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-S32%20Design%20Studio%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=s32_design_studio_ide)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Note**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)


## 6. Release Notes<a name="step6"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | July 10<sup>th</sup> 2026   |
| 1.1     | Updated to FRDM Automotive S32K3 + S32M27 (RTD 7.0.1)        |August 26<sup>th</sup> 2026|
