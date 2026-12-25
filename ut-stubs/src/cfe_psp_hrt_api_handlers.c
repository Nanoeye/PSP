/************************************************************************
 * Default UT stub handlers for cfe_psp_hrt_api.h
 ************************************************************************/

#include "cfe_psp_hrt_api.h"
#include "utstubs.h"

void UT_DefaultHandler_CFE_PSP_HRT_Init(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_HRT_Deinit(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = CFE_PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_HRT_Called(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = true;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_HRT_WorkQueueInit(void                   *UserObj,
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

void UT_DefaultHandler_CFE_PSP_HRT_WorkQueue(void                   *UserObj,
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

void UT_DefaultHandler_CFE_PSP_HRT_GetLatencySnapshot(void                   *UserObj,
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

void UT_DefaultHandler_CFE_PSP_HRT_ResetLatency(void                   *UserObj,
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

void UT_DefaultHandler_CFE_PSP_HRT_ResetAllLatency(void                   *UserObj,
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
