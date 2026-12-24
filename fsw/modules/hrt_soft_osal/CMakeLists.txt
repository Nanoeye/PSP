######################################################################
#
# CMAKE build recipe for modular PSP component: hrt_soft_osal
#
######################################################################

option(PSP_HRT_SOFT_USE_POSIX_COND
    "Use POSIX CLOCK_MONOTONIC + pthread_cond_timedwait for 1us HRT wakeup precision"
    ${UNIX}
)

add_psp_module(hrt_soft_osal cfe_psp_hrt_soft_osal.c)

if (UNIX AND PSP_HRT_SOFT_USE_POSIX_COND)
    target_compile_definitions(hrt_soft_osal PRIVATE PSP_HRT_SOFT_USE_POSIX_COND=1)
endif ()
