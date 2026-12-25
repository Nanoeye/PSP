######################################################################
#
# CMAKE build recipe for shared PSP component
#
######################################################################

# This contains supplemental code to support running CFE
# on a variety of targets.
#
# Note this shared PSP code is currently built against headers provided by the
# target implementation.  This makes it implementation-specific even though
# the same source code is used with multiple targets.

# Build file list for library
set(PSP_SHARED_SRCLIST
    src/psp_error.c
    src/psp_exceptionstorage.c
    src/psp_latency.c
    src/psp_memrange.c
    src/psp_memutils.c
    src/psp_module.c
    src/psp_queue.c
    src/psp_simtime.c
    src/psp_version.c
)

if (PSP_CONFIG_DEBUG_PRINTF)
    list(APPEND PSP_SHARED_SRCLIST
        src/psp_debug.c
    )
endif (PSP_CONFIG_DEBUG_PRINTF)

# Build the shared implementation as a library
add_library(psp-${PSP_TARGETNAME}-shared OBJECT
    ${PSP_SHARED_SRCLIST}
)

target_compile_definitions(psp-${PSP_TARGETNAME}-shared PRIVATE
    $<TARGET_PROPERTY:psp_module_api,INTERFACE_COMPILE_DEFINITIONS>
)

target_include_directories(psp-${PSP_TARGETNAME}-shared PRIVATE
    $<TARGET_PROPERTY:psp_module_api,INTERFACE_INCLUDE_DIRECTORIES>
)
