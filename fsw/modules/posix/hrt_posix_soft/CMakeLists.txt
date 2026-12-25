######################################################################
#
# CMAKE build recipe for modular PSP component: hrt_posix_soft
#
######################################################################

add_psp_module(hrt_posix_soft
    psp_hrt_posix_soft.c
    psp_hrt_work.c
)

target_include_directories(hrt_posix_soft PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
