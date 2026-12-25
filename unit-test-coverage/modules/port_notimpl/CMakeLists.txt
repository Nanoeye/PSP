######################################################################
#
# CMAKE build recipe for white-box coverage tests of VxWorks timebase module
#
add_definitions(-D_PSP_MODULE_)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/inc")
#include_directories("${PSP_SOURCE_DIR}/fsw/modules/common/iodriver/inc")
#include_directories("${PSP_SOURCE_DIR}/fsw/modules/common/port_notimpl")

add_psp_covtest(port_notimpl coveragetest-port_notimpl.c
    ${PSP_SOURCE_DIR}/fsw/modules/common/port_notimpl/psp_port_notimpl.c
)
