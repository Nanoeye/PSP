/************************************************************************
 * Stub implementations for functions defined in cfe_psp_queue_api.h
 ************************************************************************/

#include "cfe_psp_queue_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_CFE_PSP_SQ_RemAfter(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_RemAfter(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_RemLast(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_RemLast(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_RemFirst(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_RemFirst(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_Empty(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Empty(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_Next(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Next(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Prev(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_Peek(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Peek(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_Tail(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Tail(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_InQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_InQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_IsSingular(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_IsSingular(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_SQ_Count(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_DQ_Count(void *, UT_EntryKey_t, const UT_StubContext_t *);

void CFE_PSP_SQ_Init(CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_Init, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Init, Basic, NULL);
}

void CFE_PSP_DQ_Init(CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_Init, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Init, Basic, NULL);
}

void CFE_PSP_SQ_Move(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_Move, CFE_PSP_SQ_Queue_t *, src);
    UT_GenStub_AddParam(CFE_PSP_SQ_Move, CFE_PSP_SQ_Queue_t *, dst);
    UT_GenStub_Execute(CFE_PSP_SQ_Move, Basic, NULL);
}

void CFE_PSP_DQ_Move(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_Move, CFE_PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(CFE_PSP_DQ_Move, CFE_PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(CFE_PSP_DQ_Move, Basic, NULL);
}

void CFE_PSP_SQ_AddFirst(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_AddFirst, CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_AddFirst, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_AddFirst, Basic, NULL);
}

void CFE_PSP_DQ_AddFirst(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_AddFirst, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddFirst, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_AddFirst, Basic, NULL);
}

void CFE_PSP_SQ_AddLast(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_AddLast, CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_AddLast, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_AddLast, Basic, NULL);
}

void CFE_PSP_DQ_AddLast(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_AddLast, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddLast, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_AddLast, Basic, NULL);
}

void CFE_PSP_DQ_AddBefore(CFE_PSP_DQ_Entry_t *next, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_AddBefore, CFE_PSP_DQ_Entry_t *, next);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddBefore, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddBefore, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_AddBefore, Basic, NULL);
}

void CFE_PSP_SQ_AddAfter(CFE_PSP_SQ_Entry_t *prev, CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_AddAfter, CFE_PSP_SQ_Entry_t *, prev);
    UT_GenStub_AddParam(CFE_PSP_SQ_AddAfter, CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_AddAfter, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_AddAfter, Basic, NULL);
}

void CFE_PSP_DQ_AddAfter(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_AddAfter, CFE_PSP_DQ_Entry_t *, prev);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddAfter, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddAfter, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_AddAfter, Basic, NULL);
}

void CFE_PSP_SQ_Rem(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_Rem, CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_Rem, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Rem, Basic, NULL);
}

void CFE_PSP_DQ_Rem(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_Rem, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_Rem, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Rem, Basic, NULL);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemAfter(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_RemAfter, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_RemAfter, CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_RemAfter, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_RemAfter, Basic, UT_DefaultHandler_CFE_PSP_SQ_RemAfter);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_RemAfter, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemAfter(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_RemAfter, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_RemAfter, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_RemAfter, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_RemAfter, Basic, UT_DefaultHandler_CFE_PSP_DQ_RemAfter);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_RemAfter, CFE_PSP_DQ_Entry_t *);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemLast(CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_RemLast, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_RemLast, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_RemLast, Basic, UT_DefaultHandler_CFE_PSP_SQ_RemLast);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_RemLast, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemLast(CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_RemLast, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_RemLast, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_RemLast, Basic, UT_DefaultHandler_CFE_PSP_DQ_RemLast);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_RemLast, CFE_PSP_DQ_Entry_t *);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemFirst(CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_RemFirst, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_RemFirst, CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_RemFirst, Basic, UT_DefaultHandler_CFE_PSP_SQ_RemFirst);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_RemFirst, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemFirst(CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_RemFirst, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_RemFirst, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_RemFirst, Basic, UT_DefaultHandler_CFE_PSP_DQ_RemFirst);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_RemFirst, CFE_PSP_DQ_Entry_t *);
}

void CFE_PSP_SQ_Cat(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst)
{
    UT_GenStub_AddParam(CFE_PSP_SQ_Cat, CFE_PSP_SQ_Queue_t *, src);
    UT_GenStub_AddParam(CFE_PSP_SQ_Cat, CFE_PSP_SQ_Queue_t *, dst);
    UT_GenStub_Execute(CFE_PSP_SQ_Cat, Basic, NULL);
}

void CFE_PSP_DQ_Cat(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_Cat, CFE_PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(CFE_PSP_DQ_Cat, CFE_PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(CFE_PSP_DQ_Cat, Basic, NULL);
}

void CFE_PSP_DQ_Split(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_Split, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_Split, CFE_PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(CFE_PSP_DQ_Split, CFE_PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(CFE_PSP_DQ_Split, Basic, NULL);
}

bool CFE_PSP_SQ_Empty(const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_Empty, bool);
    UT_GenStub_AddParam(CFE_PSP_SQ_Empty, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Empty, Basic, UT_DefaultHandler_CFE_PSP_SQ_Empty);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_Empty, bool);
}

bool CFE_PSP_DQ_Empty(const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Empty, bool);
    UT_GenStub_AddParam(CFE_PSP_DQ_Empty, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Empty, Basic, UT_DefaultHandler_CFE_PSP_DQ_Empty);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Empty, bool);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Next(const CFE_PSP_SQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_Next, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_Next, const CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_Execute(CFE_PSP_SQ_Next, Basic, UT_DefaultHandler_CFE_PSP_SQ_Next);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_Next, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Next(const CFE_PSP_DQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Next, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_Next, const CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(CFE_PSP_DQ_Next, Basic, UT_DefaultHandler_CFE_PSP_DQ_Next);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Next, CFE_PSP_DQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Prev(const CFE_PSP_DQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Prev, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_Prev, const CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(CFE_PSP_DQ_Prev, Basic, UT_DefaultHandler_CFE_PSP_DQ_Prev);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Prev, CFE_PSP_DQ_Entry_t *);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Peek(const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_Peek, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_Peek, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Peek, Basic, UT_DefaultHandler_CFE_PSP_SQ_Peek);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_Peek, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Peek(const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Peek, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_Peek, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Peek, Basic, UT_DefaultHandler_CFE_PSP_DQ_Peek);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Peek, CFE_PSP_DQ_Entry_t *);
}

CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Tail(const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_Tail, CFE_PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_SQ_Tail, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Tail, Basic, UT_DefaultHandler_CFE_PSP_SQ_Tail);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_Tail, CFE_PSP_SQ_Entry_t *);
}

CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Tail(const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Tail, CFE_PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(CFE_PSP_DQ_Tail, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Tail, Basic, UT_DefaultHandler_CFE_PSP_DQ_Tail);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Tail, CFE_PSP_DQ_Entry_t *);
}

bool CFE_PSP_SQ_InQueue(const CFE_PSP_SQ_Entry_t *node, const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_InQueue, bool);
    UT_GenStub_AddParam(CFE_PSP_SQ_InQueue, const CFE_PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_SQ_InQueue, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_InQueue, Basic, UT_DefaultHandler_CFE_PSP_SQ_InQueue);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_InQueue, bool);
}

bool CFE_PSP_DQ_InQueue(const CFE_PSP_DQ_Entry_t *node, const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_InQueue, bool);
    UT_GenStub_AddParam(CFE_PSP_DQ_InQueue, const CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_InQueue, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_InQueue, Basic, UT_DefaultHandler_CFE_PSP_DQ_InQueue);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_InQueue, bool);
}

bool CFE_PSP_SQ_IsSingular(const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_IsSingular, bool);
    UT_GenStub_AddParam(CFE_PSP_SQ_IsSingular, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_IsSingular, Basic, UT_DefaultHandler_CFE_PSP_SQ_IsSingular);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_IsSingular, bool);
}

bool CFE_PSP_DQ_IsSingular(const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_IsSingular, bool);
    UT_GenStub_AddParam(CFE_PSP_DQ_IsSingular, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_IsSingular, Basic, UT_DefaultHandler_CFE_PSP_DQ_IsSingular);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_IsSingular, bool);
}

size_t CFE_PSP_SQ_Count(const CFE_PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_SQ_Count, size_t);
    UT_GenStub_AddParam(CFE_PSP_SQ_Count, const CFE_PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_SQ_Count, Basic, UT_DefaultHandler_CFE_PSP_SQ_Count);
    return UT_GenStub_GetReturnValue(CFE_PSP_SQ_Count, size_t);
}

size_t CFE_PSP_DQ_Count(const CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_DQ_Count, size_t);
    UT_GenStub_AddParam(CFE_PSP_DQ_Count, const CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_Count, Basic, UT_DefaultHandler_CFE_PSP_DQ_Count);
    return UT_GenStub_GetReturnValue(CFE_PSP_DQ_Count, size_t);
}

void CFE_PSP_DQ_AddFirstNonEmpty(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_AddFirstNonEmpty, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_AddFirstNonEmpty, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_AddFirstNonEmpty, Basic, NULL);
}

void CFE_PSP_DQ_RemHead(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_RemHead, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(CFE_PSP_DQ_RemHead, CFE_PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(CFE_PSP_DQ_RemHead, Basic, NULL);
}

void CFE_PSP_DQ_RemMid(CFE_PSP_DQ_Entry_t *node)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_RemMid, CFE_PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(CFE_PSP_DQ_RemMid, Basic, NULL);
}

void CFE_PSP_DQ_InsertMid(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *mid, CFE_PSP_DQ_Entry_t *next)
{
    UT_GenStub_AddParam(CFE_PSP_DQ_InsertMid, CFE_PSP_DQ_Entry_t *, prev);
    UT_GenStub_AddParam(CFE_PSP_DQ_InsertMid, CFE_PSP_DQ_Entry_t *, mid);
    UT_GenStub_AddParam(CFE_PSP_DQ_InsertMid, CFE_PSP_DQ_Entry_t *, next);
    UT_GenStub_Execute(CFE_PSP_DQ_InsertMid, Basic, NULL);
}
