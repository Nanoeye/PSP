######################################################################
#
# CMAKE build recipe for white-box coverage tests of VxWorks timebase module
#
add_definitions(-D_PSP_MODULE_)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/inc")

add_psp_covtest(network_pc686_rtems coveragetest-network_pc686_rtems.c
    ${PSP_SOURCE_DIR}/fsw/modules/rtems/network_pc686_rtems/psp_network_pc686_rtems.c
)
