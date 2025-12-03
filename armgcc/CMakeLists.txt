# CROSS COMPILER SETTING
set(CMAKE_SYSTEM_NAME Generic)
cmake_minimum_required(VERSION 3.10.0)

if (NOT DEFINED SdkRootDirPath)
    SET(SdkRootDirPath ${CMAKE_CURRENT_LIST_DIR})
endif()

include(${CMAKE_CURRENT_LIST_DIR}/config.cmake)
include(${SdkRootDirPath}/cmake/toolchain/toolchain.cmake)

# THE VERSION NUMBER
SET (MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION 2)
SET (MCUXPRESSO_CMAKE_FORMAT_MINOR_VERSION 0)

include(ide_overrides.cmake OPTIONAL)

if(CMAKE_SCRIPT_MODE_FILE)
  message("${MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION}")
  return()
endif()


set(CMAKE_EXECUTABLE_LIBRARY_PREFIX)
set(CMAKE_EXECUTABLE_LIBRARY_SUFFIX)

# CURRENT DIRECTORY
set(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

set(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
set(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})


project(15_4_mac_app_bm_cm33_core0)

enable_language(ASM)

set(MCUX_BUILD_TYPES debug)

set(EXECUTABLE_OUTPUT_PATH ${ProjDirPath})
set(LIBRARY_OUTPUT_PATH ${ProjDirPath})
set(MCUX_SDK_PROJECT_NAME 15_4_mac_app_bm_cm33_core0.elf)

include(${ProjDirPath}/flags.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} 
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/system_MCXW727C_cm33_core0.c"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/gcc/startup_MCXW727C_cm33_core0.S"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers/fsl_clock.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/utility/board_utility.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/clock_config.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/board.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/components/board_comp.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/dcdc/board_dcdc.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/low_power/board_lp.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/app_common/app_services_init.c"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/app_common/hardware_init.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/pin_mux.c"
"${ProjDirPath}/drivers/ccm32k/fsl_ccm32k.c"
"${ProjDirPath}/drivers/cmc/fsl_cmc.c"
"${ProjDirPath}/drivers/common/fsl_common.c"
"${ProjDirPath}/drivers/common/fsl_common_arm.c"
"${ProjDirPath}/drivers/crc/fsl_crc.c"
"${ProjDirPath}/drivers/elemu/fsl_elemu.c"
"${ProjDirPath}/drivers/flash_k4/fsl_k4_flash.c"
"${ProjDirPath}/drivers/flash_k4/fsl_k4_controller.c"
"${ProjDirPath}/drivers/gpio/fsl_gpio.c"
"${ProjDirPath}/drivers/imu/fsl_imu.c"
"${ProjDirPath}/drivers/lpadc/fsl_lpadc.c"
"${ProjDirPath}/drivers/lptmr/fsl_lptmr.c"
"${ProjDirPath}/drivers/lpuart/fsl_lpuart.c"
"${ProjDirPath}/drivers/spc/fsl_spc.c"
"${ProjDirPath}/drivers/trdc/fsl_trdc.c"
"${ProjDirPath}/drivers/tstmr/fsl_tstmr.c"
"${ProjDirPath}/drivers/vbat/fsl_vbat.c"
"${ProjDirPath}/drivers/vref_1/fsl_vref.c"
"${ProjDirPath}/drivers/wuu/fsl_wuu.c"
"${ProjDirPath}/components/assert/fsl_assert.c"
"${ProjDirPath}/components/button/fsl_component_button.c"
"${ProjDirPath}/components/debug_console_lite/fsl_debug_console.c"
"${ProjDirPath}/components/gpio/fsl_adapter_gpio.c"
"${ProjDirPath}/components/internal_flash/fsl_adapter_k4_flash.c"
"${ProjDirPath}/components/led/fsl_component_led.c"
"${ProjDirPath}/components/lists/fsl_component_generic_list.c"
"${ProjDirPath}/components/mem_manager/fsl_component_mem_manager_light.c"
"${ProjDirPath}/components/messaging/fsl_component_messaging.c"
"${ProjDirPath}/components/misc_utilities/fsl_syscall_stub.c"
"${ProjDirPath}/components/misc_utilities/fsl_sbrk.c"
"${ProjDirPath}/components/misc_utilities/fsl_memcpy.S"
"${ProjDirPath}/components/osa/fsl_os_abstraction_bm.c"
"${ProjDirPath}/components/power_manager/core/fsl_pm_core.c"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device.c"
"${ProjDirPath}/components/reset/fsl_adapter_reset.c"
"${ProjDirPath}/components/rng/fsl_adapter_software_rng.c"
"${ProjDirPath}/components/rpmsg/fsl_adapter_rpmsg.c"
"${ProjDirPath}/components/serial_manager/fsl_component_serial_manager.c"
"${ProjDirPath}/components/serial_manager/fsl_component_serial_port_uart.c"
"${ProjDirPath}/components/shell/fsl_shell.c"
"${ProjDirPath}/components/str/fsl_str.c"
"${ProjDirPath}/components/timer/fsl_adapter_lptmr.c"
"${ProjDirPath}/components/timer_manager/fsl_component_timer_manager.c"
"${ProjDirPath}/components/time_stamp/fsl_adapter_lptmr_time_stamp.c"
"${ProjDirPath}/components/uart/fsl_adapter_lpuart.c"
"${ProjDirPath}/components/format/fsl_format.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_internal_core_api_mcxw727.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_internal_core_api_mcxw727_ext.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_imu_internal.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/common/llist.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/rpmsg_lite/rpmsg_lite.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/virtio/virtqueue.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/rpmsg_lite/porting/environment/rpmsg_env_bm.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/rpmsg_lite/porting/platform/mcxw72x/rpmsg_platform.c"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/rpmsg_lite/porting/platform/mcxw72x/rpmsg_platform_ext.c"
"${ProjDirPath}/middleware/wireless/framework/services/FunctionLib/FunctionLib.c"
"${ProjDirPath}/middleware/wireless/framework/services/HWParameter/HWParameter.c"
"${ProjDirPath}/middleware/wireless/framework/services/ModuleInfo/ModuleInfo.c"
"${ProjDirPath}/middleware/wireless/framework/services/NVM/Source/NV_Flash.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_rng.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_ics.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_sensors.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_lowpower.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_lowpower_timer.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_ot.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_reset.c"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_crypto.c"
"${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72/fwk_platform_kw47_mcxw72.c"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/SecLib_aes_mmo.c"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/SecLib_sss.c"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/RNG.c"
"${ProjDirPath}/middleware/wireless/framework/services/Sensors/sensors.c"
"${ProjDirPath}/middleware/wireless/framework/services/LowPower/PWR.c"
"${ProjDirPath}/middleware/wireless/framework/services/LowPower/PWR_systicks_bm.c"
"${ProjDirPath}/middleware/wireless/framework/services/WorkQ/fwk_workq.c"
"${ProjDirPath}/middleware/wireless/framework/services/WorkQ/fwk_sysworkq.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/nxp2p4_xcvr.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/nxp_xcvr_trim.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/rfmc_ctrl.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_lcl_ctrl.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_ext_ctrl.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/dbg_ram_capture.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/dma_capture.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/mathfp.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_coding_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_common_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_fsk_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p3_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p32_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p7_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_1p0_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p7_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_1p0_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_2p0_h_0p5_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_lcl_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_mode_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_msk_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_oqpsk_802p15p4_config.c"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_lcl_step_mgr.c"
"${ProjDirPath}/middleware/secure-subsystem/src/sscp/fsl_sss_sscp.c"
"${ProjDirPath}/middleware/secure-subsystem/src/sscp/fsl_sscp_mu.c"
"${ProjDirPath}/middleware/secure-subsystem/src/sscp/fsl_sss_mgmt.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_aes.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_aes_cmac.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_ccm.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_ecdh.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_hmac_sha256.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_init.c"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_sha256.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source/SerialDevice/Phy.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source/PhyTime.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source/SerialDevice/ASP.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/source/App/mac_intf_rpmsg.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/mac_154_app.c"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/main.c"
"${ProjDirPath}/middleware/wireless/bluetooth/port/fwk_timer_manager.c"
"${ProjDirPath}/fsl_os_abstraction_config.h"
"${ProjDirPath}/mcux_config.h"
"${ProjDirPath}/mcuxsdk_version.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/fsl_device_registers.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0_COMMON.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0_features.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ADC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ATX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_AXBS.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BLE2_REG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BRIC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BTRTU1.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BTU2_REG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CAN.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CCM32K.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CIU2.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CMC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CRC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DBG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DBGMB.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DMA.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DSB.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ELEMU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_EWM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FLEXIO.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FMU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FRO192M.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GEN4PHY.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GENFSK.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GPIO.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_I3C.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPCMP.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPI2C.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPIT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPSPI.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPTMR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPUART.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LTC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MRCC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MSCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MSF1_B_TEST.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_NPX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_PORT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RADIO_CTRL.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RBME.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_REGFILE.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RFMC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RF_CMC1.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RF_FMCCFG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RTC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RX_PACKET_RAM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SCG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SEMA42.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SFA.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SMSCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SPC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SYSPM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TPM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TRDC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TRGMUX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TSTMR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TX_PACKET_RAM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_UART.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_UART_PFU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_VBAT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_VREF.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WDOG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WOR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WUU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_ANALOG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_MISC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_PLL_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_RX_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_TSM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_TX_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_ZBDEMOD.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ZLL.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/system_MCXW727C_cm33_core0.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers/fsl_clock.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_compiler.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_version.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_gcc.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile/cmsis_gcc_m.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/core_cm33.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile/armv8m_mpu.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/tz_context.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/utility/board_utility.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/clock_config.h"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/board.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/board_platform.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/pin_mux_lp.h"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/components/board_comp.h"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/dcdc/board_dcdc.h"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/low_power/board_lp.h"
"${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/app_common/app.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/pin_mux.h"
"${ProjDirPath}/drivers/ccm32k/fsl_ccm32k.h"
"${ProjDirPath}/drivers/cmc/fsl_cmc.h"
"${ProjDirPath}/drivers/common/fsl_common.h"
"${ProjDirPath}/drivers/common/fsl_common_arm.h"
"${ProjDirPath}/drivers/crc/fsl_crc.h"
"${ProjDirPath}/drivers/elemu/fsl_elemu.h"
"${ProjDirPath}/drivers/flash_k4/fsl_flash.h"
"${ProjDirPath}/drivers/flash_k4/fsl_k4_flash.h"
"${ProjDirPath}/drivers/flash_k4/fsl_flash_utilities.h"
"${ProjDirPath}/drivers/flash_k4/fsl_flash_adapter.h"
"${ProjDirPath}/drivers/flash_k4/fsl_k4_controller.h"
"${ProjDirPath}/drivers/gpio/fsl_gpio.h"
"${ProjDirPath}/drivers/imu/fsl_imu.h"
"${ProjDirPath}/drivers/lpadc/fsl_lpadc.h"
"${ProjDirPath}/drivers/lptmr/fsl_lptmr.h"
"${ProjDirPath}/drivers/lpuart/fsl_lpuart.h"
"${ProjDirPath}/drivers/port/fsl_port.h"
"${ProjDirPath}/drivers/spc/fsl_spc.h"
"${ProjDirPath}/drivers/trdc/fsl_trdc.h"
"${ProjDirPath}/drivers/tstmr/fsl_tstmr.h"
"${ProjDirPath}/drivers/vbat/fsl_vbat.h"
"${ProjDirPath}/drivers/vref_1/fsl_vref.h"
"${ProjDirPath}/drivers/wuu/fsl_wuu.h"
"${ProjDirPath}/components/assert/fsl_assert.h"
"${ProjDirPath}/components/button/fsl_component_button.h"
"${ProjDirPath}/components/debug_console_lite/fsl_debug_console.h"
"${ProjDirPath}/components/gpio/fsl_adapter_gpio.h"
"${ProjDirPath}/components/internal_flash/fsl_adapter_flash.h"
"${ProjDirPath}/components/led/fsl_component_led.h"
"${ProjDirPath}/components/lists/fsl_component_generic_list.h"
"${ProjDirPath}/components/mem_manager/fsl_component_mem_manager.h"
"${ProjDirPath}/components/messaging/fsl_component_messaging.h"
"${ProjDirPath}/components/osa/fsl_os_abstraction_bm.h"
"${ProjDirPath}/components/osa/fsl_os_abstraction.h"
"${ProjDirPath}/components/power_manager/core/fsl_pm_core.h"
"${ProjDirPath}/components/power_manager/core/fsl_pm_config.h"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device.h"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device_config.h"
"${ProjDirPath}/components/reset/fsl_adapter_reset.h"
"${ProjDirPath}/components/rng/fsl_adapter_rng.h"
"${ProjDirPath}/components/rpmsg/fsl_adapter_rpmsg.h"
"${ProjDirPath}/components/serial_manager/fsl_component_serial_manager.h"
"${ProjDirPath}/components/serial_manager/fsl_component_serial_port_internal.h"
"${ProjDirPath}/components/serial_manager/fsl_component_serial_port_uart.h"
"${ProjDirPath}/components/shell/fsl_shell.h"
"${ProjDirPath}/components/str/fsl_str.h"
"${ProjDirPath}/components/timer/fsl_adapter_timer.h"
"${ProjDirPath}/components/timer_manager/fsl_component_timer_manager.h"
"${ProjDirPath}/components/time_stamp/fsl_adapter_time_stamp.h"
"${ProjDirPath}/components/uart/fsl_adapter_uart.h"
"${ProjDirPath}/components/format/fsl_format.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr_internal_core_api.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr_imu_internal.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/platform/mcxw727/mcmgr_platform.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/llist.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/rpmsg_compiler.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/rpmsg_default_config.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/rpmsg_env.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/rpmsg_lite.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/virtio_ring.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/virtqueue.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/environment/bm/rpmsg_env_specific.h"
"${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/platform/mcxw72x/rpmsg_platform.h"
"${ProjDirPath}/middleware/wireless/framework/Common/EmbeddedTypes.h"
"${ProjDirPath}/middleware/wireless/framework/Common/fwk_hal_macros.h"
"${ProjDirPath}/middleware/wireless/framework/Common/fwk_errno.h"
"${ProjDirPath}/middleware/wireless/framework/services/DBG/fwk_debug.h"
"${ProjDirPath}/middleware/wireless/framework/services/FunctionLib/FunctionLib.h"
"${ProjDirPath}/middleware/wireless/framework/services/HWParameter/HWParameter.h"
"${ProjDirPath}/middleware/wireless/framework/services/ModuleInfo/ModuleInfo.h"
"${ProjDirPath}/middleware/wireless/framework/services/NVM/Interface/NVM_Interface.h"
"${ProjDirPath}/middleware/wireless/framework/services/NVM/Source/NV_Flash.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform.h"
"${ProjDirPath}/middleware/wireless/framework/platform/include/fwk_platform_rng.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_ics.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_sensors.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_lowpower.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_lowpower_timer.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_ot.h"
"${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu/fwk_platform_reset.h"
"${ProjDirPath}/middleware/wireless/framework/platform/include/fwk_platform_crypto.h"
"${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72/configs/fwk_config.h"
"${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72/configs/rpmsg_config.h"
"${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72/fwk_platform_definitions.h"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/SecLib.h"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/SecLib_ecp256.h"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/CryptoLibSW.h"
"${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/RNG_Interface.h"
"${ProjDirPath}/middleware/wireless/framework/services/Sensors/sensors.h"
"${ProjDirPath}/middleware/wireless/framework/services/LowPower/PWR_Interface.h"
"${ProjDirPath}/middleware/wireless/framework/services/WorkQ/fwk_workq.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/nxp2p4_xcvr.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/nxp_xcvr_trim.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/rfmc_ctrl.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_lcl_ctrl.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_ext_ctrl.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/dbg_ram_capture.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/dma_capture.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/mathfp.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_coding_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_common_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_fsk_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p3_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p32_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_0p7_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p5_h_1p0_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_0p7_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_1p0_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_gfsk_bt_2p0_h_0p5_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_lcl_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_mode_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_msk_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47/nxp_xcvr_oqpsk_802p15p4_config.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_lcl_step_mgr.h"
"${ProjDirPath}/middleware/wireless/XCVR/drv/nxp_xcvr_lcl_step_structs.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sss_config.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sss_sscp.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sscp.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sscp_commands.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sscp_config.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sss_sscp_config.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sss_api.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sscp_mu.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/elemu/fsl_sss_config_elemu.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/elemu/fsl_sscp_config_elemu.h"
"${ProjDirPath}/middleware/secure-subsystem/inc/fsl_sss_mgmt.h"
"${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1/sss_crypto.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/AspInterface.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/Phy.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyDebug.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyDeviceFiltering.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyFesw.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyInterface.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyMessages.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyPacket.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyPlatform.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyPpme.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhySam.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhySec.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyTime.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface/PhyTypes.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source/SerialDevice/Phy.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/interface/MacFunctionalityDefines.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/interface/MacInterface.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/interface/MacMessages.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/interface/MacTypes.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/MiniMac.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/MMAC.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/MiniMac_Pib.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/tsv_pub.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/mac_sap.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/mac_pib.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include/AppApi.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/app_preinclude.h"
"${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/mac_154_app.h"
"${ProjDirPath}/middleware/wireless/bluetooth/port/fwk_timer_manager.h"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE
    ${ProjDirPath}/.
    ${ProjDirPath}/devices/MCX/MCXW/MCXW727C
    ${ProjDirPath}/devices/MCX/MCXW/periph3
    ${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers
    ${ProjDirPath}/arch/arm/CMSIS/Core/Include
    ${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile
    ${ProjDirPath}/examples/_boards/frdmmcxw72/utility
    ${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples
    ${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu
    ${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/components
    ${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/dcdc
    ${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/low_power
    ${ProjDirPath}/examples/_common/project_segments/wireless/wireless_mcu/app_common
    ${ProjDirPath}/drivers/ccm32k
    ${ProjDirPath}/drivers/cmc
    ${ProjDirPath}/drivers/common
    ${ProjDirPath}/drivers/crc
    ${ProjDirPath}/drivers/elemu
    ${ProjDirPath}/drivers/flash_k4
    ${ProjDirPath}/drivers/gpio
    ${ProjDirPath}/drivers/imu
    ${ProjDirPath}/drivers/lpadc
    ${ProjDirPath}/drivers/lptmr
    ${ProjDirPath}/drivers/lpuart
    ${ProjDirPath}/drivers/port
    ${ProjDirPath}/drivers/spc
    ${ProjDirPath}/drivers/trdc
    ${ProjDirPath}/drivers/tstmr
    ${ProjDirPath}/drivers/vbat
    ${ProjDirPath}/drivers/vref_1
    ${ProjDirPath}/drivers/wuu
    ${ProjDirPath}/components/assert
    ${ProjDirPath}/components/button
    ${ProjDirPath}/components/debug_console_lite
    ${ProjDirPath}/components/gpio
    ${ProjDirPath}/components/internal_flash
    ${ProjDirPath}/components/led
    ${ProjDirPath}/components/lists
    ${ProjDirPath}/components/mem_manager
    ${ProjDirPath}/components/messaging
    ${ProjDirPath}/components/osa
    ${ProjDirPath}/components/power_manager/core
    ${ProjDirPath}/components/power_manager/devices/KW47B42ZB7
    ${ProjDirPath}/components/reset
    ${ProjDirPath}/components/rng
    ${ProjDirPath}/components/rpmsg
    ${ProjDirPath}/components/serial_manager
    ${ProjDirPath}/components/shell
    ${ProjDirPath}/components/str
    ${ProjDirPath}/components/timer
    ${ProjDirPath}/components/timer_manager
    ${ProjDirPath}/components/time_stamp
    ${ProjDirPath}/components/uart
    ${ProjDirPath}/components/format
    ${ProjDirPath}/middleware/multicore/mcmgr/inc
    ${ProjDirPath}/middleware/multicore/mcmgr/inc/platform/mcxw727
    ${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include
    ${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/environment/bm
    ${ProjDirPath}/middleware/multicore/rpmsg-lite/lib/include/platform/mcxw72x
    ${ProjDirPath}/middleware/wireless/framework/Common
    ${ProjDirPath}/middleware/wireless/framework/services/DBG
    ${ProjDirPath}/middleware/wireless/framework/services/FunctionLib
    ${ProjDirPath}/middleware/wireless/framework/services/HWParameter
    ${ProjDirPath}/middleware/wireless/framework/services/ModuleInfo
    ${ProjDirPath}/middleware/wireless/framework/services/NVM/Interface
    ${ProjDirPath}/middleware/wireless/framework/services/NVM/Source
    ${ProjDirPath}/middleware/wireless/framework/platform/wireless_mcu
    ${ProjDirPath}/middleware/wireless/framework/platform/include
    ${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72
    ${ProjDirPath}/middleware/wireless/framework/platform/kw47_mcxw72/configs
    ${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG
    ${ProjDirPath}/middleware/wireless/framework/services/Sensors
    ${ProjDirPath}/middleware/wireless/framework/services/LowPower
    ${ProjDirPath}/middleware/wireless/framework/services/WorkQ
    ${ProjDirPath}/middleware/wireless/XCVR/drv
    ${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz
    ${ProjDirPath}/middleware/wireless/XCVR/drv/nb2p4ghz/configs/gen47
    ${ProjDirPath}/middleware/secure-subsystem/inc
    ${ProjDirPath}/middleware/secure-subsystem/src/sscp
    ${ProjDirPath}/middleware/secure-subsystem/inc/elemu
    ${ProjDirPath}/middleware/secure-subsystem/port
    ${ProjDirPath}/middleware/secure-subsystem/port/kw45_k4w1
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/Include
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/interface
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/phy/source/SerialDevice
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/interface
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/mac/source/App
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/smac/interface
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/smac/common
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/smac/source
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/utils
    ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app
    ${ProjDirPath}/middleware/wireless/bluetooth/port
)


if(CMAKE_BUILD_TYPE STREQUAL debug)
     target_compile_options(${MCUX_SDK_PROJECT_NAME}  PRIVATE "$<$<COMPILE_LANGUAGE:C,CXX>:-DSSS_CONFIG_FILE=\"fsl_sss_config_elemu.h\">" )
     target_compile_options(${MCUX_SDK_PROJECT_NAME}  PRIVATE "$<$<COMPILE_LANGUAGE:C,CXX>:-DSSCP_CONFIG_FILE=\"fsl_sscp_config_elemu.h\">" )
endif()

IF(NOT DEFINED TARGET_LINK_SYSTEM_LIBRARIES)  
    SET(TARGET_LINK_SYSTEM_LIBRARIES "-lm -lc -lgcc -lnosys")  
ENDIF()  

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)

target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES})

if(CMAKE_BUILD_TYPE STREQUAL debug)
    target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${ProjDirPath}/middleware/wireless/framework/services/SecLib_RNG/lib_crypto_m33.a)
endif(CMAKE_BUILD_TYPE STREQUAL debug)

if(CMAKE_BUILD_TYPE STREQUAL debug)
    target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${ProjDirPath}/middleware/wireless/ieee-802.15.4/ieee_802_15_4/lib/libieee-802.15.4_MAC_intf_MCXW72.a)
endif(CMAKE_BUILD_TYPE STREQUAL debug)

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)

ADD_CUSTOM_COMMAND(TARGET ${MCUX_SDK_PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_OBJCOPY}
-Obinary ${EXECUTABLE_OUTPUT_PATH}/${MCUX_SDK_PROJECT_NAME} ${EXECUTABLE_OUTPUT_PATH}/15_4_mac_app_bm_cm33_core0.bin)

set_target_properties(${MCUX_SDK_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES "output.map;${EXECUTABLE_OUTPUT_PATH}/15_4_mac_app_bm_cm33_core0.bin")

