/** @file Deterministic timebase tests without HRT or OS initialization. */
#include "psp_timertick_api.h"
#include <stdio.h>

#define CHECK(expr)                                                           \
    do                                                                        \
    {                                                                         \
        if (!(expr))                                                          \
        {                                                                     \
            fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); \
            return 1;                                                         \
        }                                                                     \
    } while (0)

static OS_time_t Sample;

void PSP_GetTime(OS_time_t *now)
{
    *now = Sample;
}

int main(void)
{
    const uint64 cases[] = {0, 1, 999999, 1000000, 1000001, 0xFFFFFFFFULL, 0x100000000ULL};
    uint64       past    = 0;
    size_t       i;

    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        Sample = OS_TimeFromTotalMicroseconds((int64)cases[i]);
        CHECK(PSP_GetAbsoluteTime() == cases[i]);
        CHECK(PSP_GetElapsedTime(&past) == cases[i] - past);
        CHECK(PSP_GetElapsedTime(&cases[i]) == 0);
        past = cases[i];
    }

    Sample = OS_TimeAssembleFromNanoseconds(1, 999999999);
    CHECK(PSP_GetAbsoluteTime() == 1999999);
    CHECK(PSP_GetElapsedTime(&past) == 0);
    CHECK(PSP_GetElapsedTime(NULL) == 0);

    Sample = OS_TimeFromTotalMicroseconds(-1);
    CHECK(PSP_GetAbsoluteTime() == 0);
    return 0;
}
