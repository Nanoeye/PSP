######################################################################
#
# CMAKE build recipe for white-box coverage tests of VxWorks timebase module
#
add_definitions(-D_PSP_MODULE_)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/inc")
include_directories("${PSP_SOURCE_DIR}/fsw/modules/common/iodriver/inc")
include_directories("${PSP_SOURCE_DIR}/fsw/modules/linux/linux_sysmon")

add_psp_covtest(linux_sysmon src/coveragetest-linux_sysmon.c
    ${PSP_SOURCE_DIR}/fsw/modules/linux/linux_sysmon/linux_sysmon.c
)
