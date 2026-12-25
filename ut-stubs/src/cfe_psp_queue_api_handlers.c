/************************************************************************
 * Default UT stub handlers for cfe_psp_queue_api.h
 ************************************************************************/

#include "cfe_psp_queue_api.h"
#include "utstubs.h"

void UT_DefaultHandler_CFE_PSP_SQ_RemAfter(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_RemAfter(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_RemLast(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_RemLast(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_RemFirst(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_RemFirst(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_Empty(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = true;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Empty(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = true;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_Next(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Next(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Prev(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_Peek(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Peek(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_Tail(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_SQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Tail(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        CFE_PSP_DQ_Entry_t *retval = NULL;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_InQueue(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = false;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_InQueue(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = false;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_IsSingular(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = false;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_IsSingular(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        bool retval = false;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_SQ_Count(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        size_t retval = 0;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}

void UT_DefaultHandler_CFE_PSP_DQ_Count(void *UserObj, UT_EntryKey_t FuncKey, const UT_StubContext_t *Context)
{
    (void)UserObj;
    if (!UT_Stub_GetInt32StatusCode(Context, NULL))
    {
        size_t retval = 0;
        UT_Stub_SetReturnValue(FuncKey, retval);
    }
}
