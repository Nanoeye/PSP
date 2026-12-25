#
# CMake recipe for PSP unit test stub functions
#

add_library(ut_psp_api_stubs
    src/psp_cache_api_stubs.c
    src/psp_cds_api_handlers.c
    src/psp_cds_api_stubs.c
    src/psp_eepromaccess_api_stubs.c
    src/psp_endian_handlers.c
    src/psp_endian_stubs.c
    src/psp_error_stubs.c
    src/psp_exception_api_handlers.c
    src/psp_exception_api_stubs.c
    src/psp_exceptionstorage_api_stubs.c
    src/psp_globaldata_stubs.c
    src/psp_hrt_api_handlers.c
    src/psp_hrt_api_stubs.c
    src/psp_id_api_handlers.c
    src/psp_id_api_stubs.c
    src/psp_latency_api_handlers.c
    src/psp_latency_api_stubs.c
    src/psp_memaccess_api_handlers.c
    src/psp_memaccess_api_stubs.c
    src/psp_memory_stubs.c
    src/psp_memrange_api_handlers.c
    src/psp_memrange_api_stubs.c
    src/psp_module_stubs.c
    src/psp_port_api_stubs.c
    src/psp_queue_api_handlers.c
    src/psp_queue_api_stubs.c
    src/psp_ssr_api_stubs.c
    src/psp_stubs.c
    src/psp_timertick_api_handlers.c
    src/psp_timertick_api_stubs.c
    src/psp_version_api_handlers.c
    src/psp_version_api_stubs.c
    src/psp_watchdog_api_handlers.c
    src/psp_watchdog_api_stubs.c
)

target_link_libraries(ut_psp_api_stubs PRIVATE
    psp_module_api
    ut_assert
)

add_library(ut_psp-${PSP_TARGETNAME}_stubs ALIAS ut_psp_api_stubs)
