######################################################################
#
# CMAKE build recipe for mcp750-vxworks PSP white-box coverage tests
#
######################################################################

include_directories("${PSP_SOURCE_DIR}/fsw/mcp750-vxworks/inc")
include_directories("${PSPCOVERAGE_SOURCE_DIR}/shared/inc")

# The target names will be the PSP name with a "ut" prefix
# this is to distinguish these test targets from the FSW targets.
set(PSP_TARGETNAME "ut-${SETNAME}")
add_subdirectory("${PSP_SOURCE_DIR}/fsw/${SETNAME}" "${PSP_TARGETNAME}-impl")
add_subdirectory("${PSP_SOURCE_DIR}/fsw/shared" "${PSP_TARGETNAME}-shared")
add_subdirectory(adaptors)

# as UT assert defines OS_Application_Startup and OS_Application_Run, we need
# to change the ones in this module to a different name.
target_compile_definitions(psp-${PSP_TARGETNAME}-impl PRIVATE
    OS_Application_Startup=UT_OS_Application_Startup
    OS_Application_Run=UT_OS_Application_Run
)

# only the actual FSW src file gets the coverage instrumentation
target_compile_options(psp-${PSP_TARGETNAME}-impl PRIVATE
    ${UT_COVERAGE_COMPILE_FLAGS}
)
target_compile_options(psp-${PSP_TARGETNAME}-shared PRIVATE
    ${UT_COVERAGE_COMPILE_FLAGS}
)

# both the FSW src file and the adaptor file get compiled with override includes
target_include_directories(psp-${PSP_TARGETNAME}-impl BEFORE PRIVATE
    ${PSPCOVERAGE_SOURCE_DIR}/ut-stubs/override_inc
)
target_include_directories(psp-${PSP_TARGETNAME}-shared BEFORE PRIVATE
    ${PSPCOVERAGE_SOURCE_DIR}/ut-stubs/override_inc
)

add_executable(coverage-${PSP_TARGETNAME}-testrunner
    src/coveragetest-psp-mcp750-vxworks.c
    src/coveragetest-psp-start.c
    src/coveragetest-psp-support.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-error.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-exceptionstorage.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-memrange.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-memutils.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-module.c
    ${PSPCOVERAGE_SOURCE_DIR}/shared/src/coveragetest-psp-version.c
    $<TARGET_OBJECTS:psp-${PSP_TARGETNAME}-shared>
    $<TARGET_OBJECTS:psp-${PSP_TARGETNAME}-impl>
)

target_link_libraries(coverage-${PSP_TARGETNAME}-testrunner
    ${UT_COVERAGE_LINK_FLAGS}
    ut-adaptor-${PSP_TARGETNAME}
    psp_module_api
    ut_psp_cfe_stubs
    ut_psp_libc_stubs
    ut_osapi_stubs
    ut_assert
)

add_test(coverage-${PSP_TARGETNAME} coverage-${PSP_TARGETNAME}-testrunner)

foreach(TGT ${INSTALL_TARGET_LIST})
    install(TARGETS coverage-${PSP_TARGETNAME}-testrunner DESTINATION ${TGT})
endforeach()
