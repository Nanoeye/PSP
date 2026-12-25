######################################################################
#
# CMake build recipe for pc-rtems PSP white-box coverage tests
#
######################################################################

include_directories(${PSP_SOURCE_DIR}/fsw/pc-rtems/inc)
include_directories(${PSPCOVERAGE_SOURCE_DIR}/shared/inc)

# Target names use a "ut" prefix to avoid confusion with the FSW targets
set(PSP_TARGETNAME "ut-${SETNAME}")
add_subdirectory(${PSP_SOURCE_DIR}/fsw/${SETNAME} ${PSP_TARGETNAME}-impl)
add_subdirectory(${PSP_SOURCE_DIR}/fsw/shared ${PSP_TARGETNAME}-shared)

# The UT assert library defines OS_Application_Startup, so this redefines ours with a "UT_" prefix
target_compile_definitions(psp-${PSP_TARGETNAME}-impl PRIVATE
    OS_Application_Startup=UT_OS_Application_Startup
)

foreach(TGT psp-${PSP_TARGETNAME}-impl psp-${PSP_TARGETNAME}-shared)
    target_compile_options(${TGT} PRIVATE ${UT_COVERAGE_COMPILE_FLAGS})
    target_include_directories(${TGT} BEFORE PRIVATE ${PSPCOVERAGE_SOURCE_DIR}/ut-stubs/override_inc)
endforeach()

add_executable(coverage-${PSP_TARGETNAME}-testrunner
    src/coveragetest-psp-exception.c
    src/coveragetest-psp-memory.c
    src/coveragetest-psp-ssr.c
    src/coveragetest-psp-start.c
    src/coveragetest-psp-support.c
    src/coveragetest-psp-watchdog.c
    src/coveragetest-psp-pc-rtems.c
    $<TARGET_OBJECTS:psp-${PSP_TARGETNAME}-shared>
    $<TARGET_OBJECTS:psp-${PSP_TARGETNAME}-impl>
)

target_link_libraries(coverage-${PSP_TARGETNAME}-testrunner PUBLIC
    ${UT_COVERAGE_LINK_FLAGS}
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
