IF(NOT DEFINED FPU)  
    SET(FPU "-mfloat-abi=hard -mfpu=fpv5-sp-d16")  
ENDIF()  

IF(NOT DEFINED SPECS)  
    SET(SPECS "--specs=nosys.specs")  
ENDIF()  

IF(NOT DEFINED DEBUG_CONSOLE_CONFIG)  
    SET(DEBUG_CONSOLE_CONFIG "-DSDK_DEBUGCONSOLE_UART")  
ENDIF()  

SET(CMAKE_ASM_FLAGS_DEBUG " \
    ${CMAKE_ASM_FLAGS_DEBUG} \
    -DCPU_MCXW727CMFTA_cm33_core0 \
    -DMCXW727C_cm33_core0_SERIES \
    -D__STARTUP_CLEAR_BSS \
    -DMCUXPRESSO_SDK \
    -DHAL_UART_ADAPTER_LOWPOWER=1 \
    -DOSA_USED \
    -DUSE_RTOS=0 \
    -DSERIAL_PORT_TYPE_UART=1 \
    -DTIMER_PORT_TYPE_LPTMR=1 \
    -DgNvmSaveOnIdlePolicy_d=0 \
    -DRPMSG_ADAPTER_NON_BLOCKING_MODE=1 \
    -DgRngUseSecureSubSystem_d=1 \
    -DECC_RAM_STCM8_INIT=1 \
    -include \
    mcux_config.h \
    -include \
    mcuxsdk_version.h \
    -mthumb \
    -mcpu=cortex-m33 \
    -g \
    -include \
    middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/app_preinclude.h \
    ${FPU} \
")
SET(CMAKE_C_FLAGS_DEBUG " \
    ${CMAKE_C_FLAGS_DEBUG} \
    -DCPU_MCXW727CMFTA_cm33_core0 \
    -DMCXW727C_cm33_core0_SERIES \
    -D__STARTUP_CLEAR_BSS \
    -DDEBUG \
    -DMCUX_META_BUILD \
    -DMCUXPRESSO_SDK \
    -DHAL_UART_ADAPTER_LOWPOWER=1 \
    -DOSA_USED \
    -DUSE_RTOS=0 \
    -DGENERIC_LIST_LIGHT=1 \
    -DSERIAL_PORT_TYPE_UART=1 \
    -DTIMER_PORT_TYPE_LPTMR=1 \
    -DMULTICORE_APP=1 \
    -DgNvmSaveOnIdlePolicy_d=0 \
    -DRPMSG_ADAPTER_NON_BLOCKING_MODE=1 \
    -DgRngUseSecureSubSystem_d=1 \
    -DECC_RAM_STCM8_INIT=1 \
    -DSERIAL_USE_CONFIGURE_STRUCTURE=1 \
    -DUSE_NBU=1 \
    -DgButtonSupported_d=1 \
    -DSDK_COMPONENT_INTEGRATION=1 \
    -DFSL_OSA_TASK_ENABLE=1 \
    -DCR_INTEGER_PRINTF \
    -DMCXW727C \
    -DENABLE_RAM_VECTOR_TABLE=1 \
    -DNXP_SSSAPI \
    -DNXP_ELE200 \
    -DHAL_FLASH_ROMAPI_DRIVER=1 \
    -DTM_ENABLE_TIME_STAMP=1 \
    -DSERIAL_MANAGER_NON_BLOCKING_MODE=1 \
    -include \
    mcux_config.h \
    -include \
    mcuxsdk_version.h \
    --specs=nano.specs \
    -Wall \
    -fno-common \
    -ffunction-sections \
    -fdata-sections \
    -fno-builtin \
    -mthumb \
    -mapcs \
    -std=gnu99 \
    -fstack-usage \
    -mcpu=cortex-m33 \
    -g \
    -O0 \
    -include \
    middleware/wireless/ieee-802.15.4/ieee_802_15_4/examples/15_4_mac_app/app_preinclude.h \
    ${FPU} \
    ${DEBUG_CONSOLE_CONFIG} \
")
SET(CMAKE_EXE_LINKER_FLAGS_DEBUG " \
    ${CMAKE_EXE_LINKER_FLAGS_DEBUG} \
    -Wall \
    -fno-common \
    -ffunction-sections \
    -fdata-sections \
    -fno-builtin \
    -mthumb \
    -mapcs \
    -Wl,--gc-sections \
    -Wl,-static \
    -Wl,--print-memory-usage \
    -Xlinker \
    -Map=output.map \
    -mcpu=cortex-m33 \
    -g \
    -Xlinker \
    --defsym=gUseNVMLink_d=1 \
    -Xlinker \
    --defsym=gEraseNVMLink_d=1 \
    -Xlinker \
    --defsym=__ram_vector_table__=1 \
    -Xlinker \
    --defsym=gFlashNbuImage_d=1 \
    -Xlinker \
    --defsym=gUseProdInfoLegacyMode_d=1 \
    -Xlinker \
    --defsym=__use_shmem__=1 \
    -Xlinker \
    --defsym=gLowpowerPowerDownEnable_d=1 \
    -Wl,--no-warn-rwx-segments \
    ${FPU} \
    ${SPECS} \
    -T\"${ProjDirPath}/examples/_boards/frdmmcxw72/wireless_examples/linker/gcc/connectivity.ld\" -static \
")
