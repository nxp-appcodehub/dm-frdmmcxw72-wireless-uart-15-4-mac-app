# config to select component, the format is CONFIG_USE_${component}
# Please refer to cmake files below to get available components:
#  ${ProjDirPath}/devices/MCXW727C/all_lib_device.cmake

set(CONFIG_COMPILER gcc)
set(CONFIG_TOOLCHAIN armgcc)
set(CONFIG_USE_COMPONENT_CONFIGURATION false)
set(CONFIG_CORE cm33)
set(CONFIG_DEVICE MCXW727C)
set(CONFIG_BOARD frdmmcxw72)
set(CONFIG_KIT frdmmcxw72)
set(CONFIG_DEVICE_ID MCXW727CxxxA)
set(CONFIG_FPU SP_FPU)
set(CONFIG_DSP '')
set(CONFIG_CORE_ID cm33_core0)
