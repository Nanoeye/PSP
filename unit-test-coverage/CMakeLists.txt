######################################################################
#
# CMAKE build recipe for PSP white-box coverage tests
#
######################################################################

# The following cache variables are recognized:
#   PSPCOVERAGE_TARGETS  -> the intended PSP module(s) that run on the actual target
#
# Like OSAL coverage testing, the actual underlying OS calls are stubbed out, there
# is no dependency on the actual underlying OS.  All coverage tests can be built on
# all platforms regardless of the actual PSP in use for flight software.

project(PSPCOVERAGE C)

set(PSPCOVERAGE_TARGETS mcp750-vxworks pc-rtems CACHE STRING "PSP target(s) to build coverage tests for (default=all)")

# Check that coverage has been implemented for this PSPTYPE
foreach(PSPTYPE ${PSPCOVERAGE_TARGETS})
    if (NOT IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${PSPTYPE})
      message(FATAL_ERROR "No coverage tests implemented for ${PSPTYPE}")
    endif ()
endforeach()

message(STATUS "PSP Coverage Test Targets: ${PSPCOVERAGE_TARGETS}")

# Utilize the shared UT assert library, along with the standard OSAL includes
include_directories(${UT_ASSERT_SOURCE_DIR}/inc)
include_directories(${PSPCOVERAGE_SOURCE_DIR}/ut-stubs/inc)

add_subdirectory(ut-stubs)
add_subdirectory(modules)

add_executable(coverage-psp-time shared/src/coveragetest-cfe-psp-time.c)
target_link_libraries(coverage-psp-time PRIVATE psp_module_api)
add_test(NAME coverage-psp-time COMMAND coverage-psp-time)

add_executable(coverage-psp-latency
    shared/src/coveragetest-cfe-psp-latency.c
    ${CFEPSP_SOURCE_DIR}/fsw/shared/src/cfe_psp_latency.c
)
target_link_libraries(coverage-psp-latency PRIVATE psp_module_api)
add_test(NAME coverage-psp-latency COMMAND coverage-psp-latency)

add_executable(coverage-psp-hrt
    shared/src/coveragetest-cfe-psp-hrt.c
    ${CFEPSP_SOURCE_DIR}/fsw/shared/src/cfe_psp_latency.c
)
target_include_directories(coverage-psp-hrt PRIVATE
    ${CFEPSP_SOURCE_DIR}/fsw/modules/hrt_posix_soft
)
target_link_libraries(coverage-psp-hrt PRIVATE psp_module_api)
add_test(NAME coverage-psp-hrt COMMAND coverage-psp-hrt)

add_executable(coverage-psp-queue
    shared/src/coveragetest-cfe-psp-queue.c
    ${CFEPSP_SOURCE_DIR}/fsw/shared/src/cfe_psp_queue.c
)
target_link_libraries(coverage-psp-queue PRIVATE psp_module_api)
add_test(NAME coverage-psp-queue COMMAND coverage-psp-queue)

# Build targets for each of the indicated PSPs
foreach(SETNAME ${PSPCOVERAGE_TARGETS})
    add_subdirectory(${SETNAME})
endforeach()

