######################################################################
#
# CMAKE build recipe for modular PSP component: hrt_lockstep
#
######################################################################

add_psp_module(hrt_lockstep
    psp_hrt_lockstep.c
)

target_include_directories(hrt_lockstep PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
