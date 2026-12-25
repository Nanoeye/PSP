######################################################################
#
# CMAKE build recipe for mcp750-vxworks PSP component
#
######################################################################

# This contains the fully platform-specific code to
# run CFE on this target.

# Build the generic-vxworks implementation as a library
add_library(psp-${PSP_TARGETNAME}-impl OBJECT
    src/psp_exception.c
    src/psp_memory.c
    src/psp_ssr.c
    src/psp_start.c
    src/psp_support.c
    src/psp_watchdog.c
    parg/parg.c
)
target_compile_definitions(psp-${PSP_TARGETNAME}-impl PRIVATE
    $<TARGET_PROPERTY:psp_module_api,INTERFACE_COMPILE_DEFINITIONS>
)

target_include_directories(psp-${PSP_TARGETNAME}-impl PRIVATE
    inc
    parg
    $<TARGET_PROPERTY:psp_module_api,INTERFACE_INCLUDE_DIRECTORIES>
)

