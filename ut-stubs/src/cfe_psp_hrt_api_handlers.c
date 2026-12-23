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

void UT_DefaultHandler_CFE_PSP_HRT_GetAbsoluteTime(void                   *UserObj,
                                                   UT_EntryKey_t           FuncKey,
                                                   const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_HRT_Time_t retval = 0;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_HRT_GetElapsedTime(void                   *UserObj,
                                                  UT_EntryKey_t           FuncKey,
                                                  const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_HRT_Time_t retval = 0;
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
