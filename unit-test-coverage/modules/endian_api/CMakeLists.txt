######################################################################
#
# CMAKE build recipe for tests of Endianness conversions
# This contains a functional test not just a coverage test
#
add_definitions(-D_PSP_MODULE_)
add_definitions(-D_UNIT_TEST_)

# Also link this with the real (non-stub) endian API
set (UT_COVERAGE_LINK_FLAGS endian_api ${UT_COVERAGE_LINK_FLAGS})

add_psp_covtest(endian_api coveragetest-endian_api.c
    ${PSP_SOURCE_DIR}/fsw/modules/common/endian_api/psp_endian_common.c
    ${PSP_SOURCE_DIR}/fsw/modules/common/endian_api/psp_endian_wrappers.c
    ${PSP_SOURCE_DIR}/fsw/modules/common/endian_api/psp_endian_generic.c
)
