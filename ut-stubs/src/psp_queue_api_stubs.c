/************************************************************************
 * Stub implementations for functions defined in psp_queue_api.h
 ************************************************************************/

#include "psp_queue_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_PSP_SQ_RemAfter(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_RemAfter(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_RemLast(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_RemLast(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_RemFirst(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_RemFirst(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_Empty(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Empty(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_Next(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Next(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Prev(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_Peek(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Peek(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_Tail(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Tail(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_InQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_InQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_IsSingular(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_IsSingular(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_SQ_Count(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_DQ_Count(void *, UT_EntryKey_t, const UT_StubContext_t *);

void PSP_SQ_Init(PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_SQ_Init, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Init, Basic, NULL);
}

void PSP_DQ_Init(PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_Init, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Init, Basic, NULL);
}

void PSP_SQ_Move(PSP_SQ_Queue_t *src, PSP_SQ_Queue_t *dst)
{
    UT_GenStub_AddParam(PSP_SQ_Move, PSP_SQ_Queue_t *, src);
    UT_GenStub_AddParam(PSP_SQ_Move, PSP_SQ_Queue_t *, dst);
    UT_GenStub_Execute(PSP_SQ_Move, Basic, NULL);
}

void PSP_DQ_Move(PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(PSP_DQ_Move, PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(PSP_DQ_Move, PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(PSP_DQ_Move, Basic, NULL);
}

void PSP_SQ_AddFirst(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_SQ_AddFirst, PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_AddFirst, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_AddFirst, Basic, NULL);
}

void PSP_DQ_AddFirst(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_AddFirst, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_AddFirst, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_AddFirst, Basic, NULL);
}

void PSP_SQ_AddLast(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_SQ_AddLast, PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_AddLast, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_AddLast, Basic, NULL);
}

void PSP_DQ_AddLast(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_AddLast, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_AddLast, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_AddLast, Basic, NULL);
}

void PSP_DQ_AddBefore(PSP_DQ_Entry_t *next, PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_AddBefore, PSP_DQ_Entry_t *, next);
    UT_GenStub_AddParam(PSP_DQ_AddBefore, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_AddBefore, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_AddBefore, Basic, NULL);
}

void PSP_SQ_AddAfter(PSP_SQ_Entry_t *prev, PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_SQ_AddAfter, PSP_SQ_Entry_t *, prev);
    UT_GenStub_AddParam(PSP_SQ_AddAfter, PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_AddAfter, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_AddAfter, Basic, NULL);
}

void PSP_DQ_AddAfter(PSP_DQ_Entry_t *prev, PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_AddAfter, PSP_DQ_Entry_t *, prev);
    UT_GenStub_AddParam(PSP_DQ_AddAfter, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_AddAfter, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_AddAfter, Basic, NULL);
}

void PSP_SQ_Rem(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_SQ_Rem, PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_Rem, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Rem, Basic, NULL);
}

void PSP_DQ_Rem(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_Rem, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_Rem, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Rem, Basic, NULL);
}

PSP_SQ_Entry_t *PSP_SQ_RemAfter(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_RemAfter, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_RemAfter, PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_RemAfter, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_RemAfter, Basic, UT_DefaultHandler_PSP_SQ_RemAfter);
    return UT_GenStub_GetReturnValue(PSP_SQ_RemAfter, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_RemAfter(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_RemAfter, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_RemAfter, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_RemAfter, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_RemAfter, Basic, UT_DefaultHandler_PSP_DQ_RemAfter);
    return UT_GenStub_GetReturnValue(PSP_DQ_RemAfter, PSP_DQ_Entry_t *);
}

PSP_SQ_Entry_t *PSP_SQ_RemLast(PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_RemLast, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_RemLast, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_RemLast, Basic, UT_DefaultHandler_PSP_SQ_RemLast);
    return UT_GenStub_GetReturnValue(PSP_SQ_RemLast, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_RemLast(PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_RemLast, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_RemLast, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_RemLast, Basic, UT_DefaultHandler_PSP_DQ_RemLast);
    return UT_GenStub_GetReturnValue(PSP_DQ_RemLast, PSP_DQ_Entry_t *);
}

PSP_SQ_Entry_t *PSP_SQ_RemFirst(PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_RemFirst, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_RemFirst, PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_RemFirst, Basic, UT_DefaultHandler_PSP_SQ_RemFirst);
    return UT_GenStub_GetReturnValue(PSP_SQ_RemFirst, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_RemFirst(PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_RemFirst, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_RemFirst, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_RemFirst, Basic, UT_DefaultHandler_PSP_DQ_RemFirst);
    return UT_GenStub_GetReturnValue(PSP_DQ_RemFirst, PSP_DQ_Entry_t *);
}

void PSP_SQ_Cat(PSP_SQ_Queue_t *src, PSP_SQ_Queue_t *dst)
{
    UT_GenStub_AddParam(PSP_SQ_Cat, PSP_SQ_Queue_t *, src);
    UT_GenStub_AddParam(PSP_SQ_Cat, PSP_SQ_Queue_t *, dst);
    UT_GenStub_Execute(PSP_SQ_Cat, Basic, NULL);
}

void PSP_DQ_Cat(PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(PSP_DQ_Cat, PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(PSP_DQ_Cat, PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(PSP_DQ_Cat, Basic, NULL);
}

void PSP_DQ_Split(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
{
    UT_GenStub_AddParam(PSP_DQ_Split, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_Split, PSP_DQ_Queue_t *, src);
    UT_GenStub_AddParam(PSP_DQ_Split, PSP_DQ_Queue_t *, dst);
    UT_GenStub_Execute(PSP_DQ_Split, Basic, NULL);
}

bool PSP_SQ_Empty(const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_Empty, bool);
    UT_GenStub_AddParam(PSP_SQ_Empty, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Empty, Basic, UT_DefaultHandler_PSP_SQ_Empty);
    return UT_GenStub_GetReturnValue(PSP_SQ_Empty, bool);
}

bool PSP_DQ_Empty(const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Empty, bool);
    UT_GenStub_AddParam(PSP_DQ_Empty, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Empty, Basic, UT_DefaultHandler_PSP_DQ_Empty);
    return UT_GenStub_GetReturnValue(PSP_DQ_Empty, bool);
}

PSP_SQ_Entry_t *PSP_SQ_Next(const PSP_SQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_Next, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_Next, const PSP_SQ_Entry_t *, node);
    UT_GenStub_Execute(PSP_SQ_Next, Basic, UT_DefaultHandler_PSP_SQ_Next);
    return UT_GenStub_GetReturnValue(PSP_SQ_Next, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_Next(const PSP_DQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Next, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_Next, const PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(PSP_DQ_Next, Basic, UT_DefaultHandler_PSP_DQ_Next);
    return UT_GenStub_GetReturnValue(PSP_DQ_Next, PSP_DQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_Prev(const PSP_DQ_Entry_t *node)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Prev, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_Prev, const PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(PSP_DQ_Prev, Basic, UT_DefaultHandler_PSP_DQ_Prev);
    return UT_GenStub_GetReturnValue(PSP_DQ_Prev, PSP_DQ_Entry_t *);
}

PSP_SQ_Entry_t *PSP_SQ_Peek(const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_Peek, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_Peek, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Peek, Basic, UT_DefaultHandler_PSP_SQ_Peek);
    return UT_GenStub_GetReturnValue(PSP_SQ_Peek, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_Peek(const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Peek, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_Peek, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Peek, Basic, UT_DefaultHandler_PSP_DQ_Peek);
    return UT_GenStub_GetReturnValue(PSP_DQ_Peek, PSP_DQ_Entry_t *);
}

PSP_SQ_Entry_t *PSP_SQ_Tail(const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_Tail, PSP_SQ_Entry_t *);
    UT_GenStub_AddParam(PSP_SQ_Tail, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Tail, Basic, UT_DefaultHandler_PSP_SQ_Tail);
    return UT_GenStub_GetReturnValue(PSP_SQ_Tail, PSP_SQ_Entry_t *);
}

PSP_DQ_Entry_t *PSP_DQ_Tail(const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Tail, PSP_DQ_Entry_t *);
    UT_GenStub_AddParam(PSP_DQ_Tail, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Tail, Basic, UT_DefaultHandler_PSP_DQ_Tail);
    return UT_GenStub_GetReturnValue(PSP_DQ_Tail, PSP_DQ_Entry_t *);
}

bool PSP_SQ_InQueue(const PSP_SQ_Entry_t *node, const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_InQueue, bool);
    UT_GenStub_AddParam(PSP_SQ_InQueue, const PSP_SQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_SQ_InQueue, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_InQueue, Basic, UT_DefaultHandler_PSP_SQ_InQueue);
    return UT_GenStub_GetReturnValue(PSP_SQ_InQueue, bool);
}

bool PSP_DQ_InQueue(const PSP_DQ_Entry_t *node, const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_InQueue, bool);
    UT_GenStub_AddParam(PSP_DQ_InQueue, const PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_InQueue, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_InQueue, Basic, UT_DefaultHandler_PSP_DQ_InQueue);
    return UT_GenStub_GetReturnValue(PSP_DQ_InQueue, bool);
}

bool PSP_SQ_IsSingular(const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_IsSingular, bool);
    UT_GenStub_AddParam(PSP_SQ_IsSingular, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_IsSingular, Basic, UT_DefaultHandler_PSP_SQ_IsSingular);
    return UT_GenStub_GetReturnValue(PSP_SQ_IsSingular, bool);
}

bool PSP_DQ_IsSingular(const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_IsSingular, bool);
    UT_GenStub_AddParam(PSP_DQ_IsSingular, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_IsSingular, Basic, UT_DefaultHandler_PSP_DQ_IsSingular);
    return UT_GenStub_GetReturnValue(PSP_DQ_IsSingular, bool);
}

size_t PSP_SQ_Count(const PSP_SQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_SQ_Count, size_t);
    UT_GenStub_AddParam(PSP_SQ_Count, const PSP_SQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_SQ_Count, Basic, UT_DefaultHandler_PSP_SQ_Count);
    return UT_GenStub_GetReturnValue(PSP_SQ_Count, size_t);
}

size_t PSP_DQ_Count(const PSP_DQ_Queue_t *queue)
{
    UT_GenStub_SetupReturnBuffer(PSP_DQ_Count, size_t);
    UT_GenStub_AddParam(PSP_DQ_Count, const PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_Count, Basic, UT_DefaultHandler_PSP_DQ_Count);
    return UT_GenStub_GetReturnValue(PSP_DQ_Count, size_t);
}

void PSP_DQ_AddFirstNonEmpty(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_AddFirstNonEmpty, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_AddFirstNonEmpty, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_AddFirstNonEmpty, Basic, NULL);
}

void PSP_DQ_RemHead(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    UT_GenStub_AddParam(PSP_DQ_RemHead, PSP_DQ_Entry_t *, node);
    UT_GenStub_AddParam(PSP_DQ_RemHead, PSP_DQ_Queue_t *, queue);
    UT_GenStub_Execute(PSP_DQ_RemHead, Basic, NULL);
}

void PSP_DQ_RemMid(PSP_DQ_Entry_t *node)
{
    UT_GenStub_AddParam(PSP_DQ_RemMid, PSP_DQ_Entry_t *, node);
    UT_GenStub_Execute(PSP_DQ_RemMid, Basic, NULL);
}

void PSP_DQ_InsertMid(PSP_DQ_Entry_t *prev, PSP_DQ_Entry_t *mid, PSP_DQ_Entry_t *next)
{
    UT_GenStub_AddParam(PSP_DQ_InsertMid, PSP_DQ_Entry_t *, prev);
    UT_GenStub_AddParam(PSP_DQ_InsertMid, PSP_DQ_Entry_t *, mid);
    UT_GenStub_AddParam(PSP_DQ_InsertMid, PSP_DQ_Entry_t *, next);
    UT_GenStub_Execute(PSP_DQ_InsertMid, Basic, NULL);
}
