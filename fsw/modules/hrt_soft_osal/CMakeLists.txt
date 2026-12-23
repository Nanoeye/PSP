######################################################################
#
# CMAKE build recipe for modular PSP component: hrt_soft_osal
#
######################################################################

add_psp_module(hrt_soft_osal cfe_psp_hrt_soft_osal.c)

if (UNIX AND PSP_HRT_SOFT_USE_POSIX_COND)
    target_compile_definitions(hrt_soft_osal PRIVATE PSP_HRT_SOFT_USE_POSIX_COND=1)
endif ()
