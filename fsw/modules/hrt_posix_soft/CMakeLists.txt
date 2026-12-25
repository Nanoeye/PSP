######################################################################
#
# CMAKE build recipe for modular PSP component: hrt_posix_soft
#
######################################################################

option(PSP_HRT_SOFT_USE_POSIX_COND
    "Use POSIX CLOCK_MONOTONIC + pthread_cond_timedwait for 1us HRT wakeup precision"
    ${UNIX}
)

add_psp_module(hrt_posix_soft
    cfe_psp_hrt_posix_soft.c
    cfe_psp_hrt_work.c
)

target_include_directories(hrt_posix_soft PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if (UNIX AND PSP_HRT_SOFT_USE_POSIX_COND)
    target_compile_definitions(hrt_posix_soft PRIVATE PSP_HRT_SOFT_USE_POSIX_COND=1)
endif ()
