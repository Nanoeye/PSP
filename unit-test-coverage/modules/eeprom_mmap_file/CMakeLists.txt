######################################################################
#
# CMAKE build recipe for white-box coverage tests of VxWorks timebase module
#
add_definitions(-D_PSP_MODULE_)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/inc")
#include_directories("${PSP_SOURCE_DIR}/fsw/modules/common/iodriver/inc")
#include_directories("${PSP_SOURCE_DIR}/fsw/modules/posix/eeprom_mmap_file")

add_psp_covtest(eeprom_mmap_file coveragetest-eeprom_mmap_file.c
    ${PSP_SOURCE_DIR}/fsw/modules/posix/eeprom_mmap_file/psp_eeprom_mmap_file.c
)
