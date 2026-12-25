/************************************************************************
 * Default UT stub handlers for cfe_psp_latency_api.h
 ************************************************************************/

#include "cfe_psp_latency_api.h"
#include "utstubs.h"

void UT_DefaultHandler_CFE_PSP_Latency_Init(void                   *UserObj,
                                            UT_EntryKey_t           FuncKey,
                                            const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_Latency_InitDefault(void                   *UserObj,
                                                   UT_EntryKey_t           FuncKey,
                                                   const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_Latency_GetSnapshot(void                   *UserObj,
                                                   UT_EntryKey_t           FuncKey,
                                                   const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_Latency_Reset(void                   *UserObj,
                                             UT_EntryKey_t           FuncKey,
                                             const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}
