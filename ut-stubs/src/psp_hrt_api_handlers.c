/************************************************************************
 * Default UT stub handlers for psp_hrt_api.h
 ************************************************************************/

#include "psp_hrt_api.h"
#include "utstubs.h"

void UT_DefaultHandler_PSP_HRT_Init(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_Deinit(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_Called(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = true;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_WorkQueueInit(void                   *UserObj,
                                                 UT_EntryKey_t           FuncKey,
                                                 const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_WorkQueue(void                   *UserObj,
                                             UT_EntryKey_t           FuncKey,
                                             const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_GetLatencySnapshot(void                   *UserObj,
                                                      UT_EntryKey_t           FuncKey,
                                                      const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_ResetLatency(void                   *UserObj,
                                                UT_EntryKey_t           FuncKey,
                                                const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_PSP_HRT_ResetAllLatency(void                   *UserObj,
                                                   UT_EntryKey_t           FuncKey,
                                                   const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        int32 retval = PSP_SUCCESS;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}
