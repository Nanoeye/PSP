######################################################################
#
# CMAKE build recipe for white-box coverage tests of VxWorks timebase module
#
add_definitions(-D_PSP_MODULE_)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/inc")
include_directories("${PSP_SOURCE_DIR}/fsw/modules/common/iodriver/inc")
include_directories("${PSP_SOURCE_DIR}/fsw/modules/posix/timebase_posix_clock")

add_psp_covtest(timebase_posix_clock src/coveragetest-timebase_posix_clock.c
    ${PSP_SOURCE_DIR}/fsw/modules/posix/timebase_posix_clock/psp_timebase_posix_clock.c
)
