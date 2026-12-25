/************************************************************************
 * Intrusive Singly- and Doubly-Linked Queue Implementation
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Include Files
*/
#include "cfe_psp_queue_api.h"

/***************************************************************************
 **                    EXTERNAL FUNCTION DEFINITIONS
 **                   (Functions used by CFE or PSP)
 ***************************************************************************/

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_Init(CFE_PSP_SQ_Queue_t *queue)
{
    if (queue != NULL)
    {
        queue->head = NULL;
        queue->tail = NULL;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_Init(CFE_PSP_DQ_Queue_t *queue)
{
    if (queue != NULL)
    {
        queue->head = NULL;
        queue->tail = NULL;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_Move(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst)
{
    if (src != NULL && dst != NULL)
    {
        dst->head = src->head;
        dst->tail = src->tail;
        src->head = NULL;
        src->tail = NULL;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_Move(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    if (src != NULL && dst != NULL)
    {
        dst->head = src->head;
        dst->tail = src->tail;
        src->head = NULL;
        src->tail = NULL;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_AddFirst(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    if (node != NULL && queue != NULL)
    {
        node->flink = queue->head;
        if (queue->head == NULL)
        {
            queue->tail = node;
        }
        queue->head = node;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_AddFirst(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    if (node != NULL && queue != NULL)
    {
        node->blink = NULL;
        node->flink = queue->head;
        if (queue->head == NULL)
        {
            queue->head = node;
            queue->tail = node;
        }
        else
        {
            queue->head->blink = node;
            queue->head        = node;
        }
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_AddLast(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    if (node != NULL && queue != NULL)
    {
        node->flink = NULL;
        if (queue->head == NULL)
        {
            queue->head = node;
            queue->tail = node;
        }
        else
        {
            queue->tail->flink = node;
            queue->tail        = node;
        }
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_AddLast(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    if (node != NULL && queue != NULL)
    {
        node->flink = NULL;
        node->blink = queue->tail;
        if (queue->head == NULL)
        {
            queue->head = node;
            queue->tail = node;
        }
        else
        {
            queue->tail->flink = node;
            queue->tail        = node;
        }
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_AddBefore(CFE_PSP_DQ_Entry_t *next, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || next == NULL || next == queue->head)
    {
        CFE_PSP_DQ_AddFirst(node, queue);
    }
    else
    {
        CFE_PSP_DQ_Entry_t *prev = next->blink;
        node->flink              = next;
        node->blink              = prev;
        if (prev != NULL)
        {
            prev->flink = node;
        }
        next->blink = node;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_AddAfter(CFE_PSP_SQ_Entry_t *prev, CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || prev == NULL || prev == queue->tail)
    {
        CFE_PSP_SQ_AddLast(node, queue);
    }
    else
    {
        node->flink = prev->flink;
        prev->flink = node;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_AddAfter(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || prev == NULL || prev == queue->tail)
    {
        CFE_PSP_DQ_AddLast(node, queue);
    }
    else
    {
        CFE_PSP_DQ_Entry_t *next = prev->flink;
        node->blink              = prev;
        node->flink              = next;
        next->blink              = node;
        prev->flink              = node;
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_Rem(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    CFE_PSP_SQ_Entry_t *prev;

    if (node == NULL || queue == NULL || queue->head == NULL)
    {
        return;
    }

    if (node == queue->head)
    {
        queue->head = node->flink;
        if (node == queue->tail)
        {
            queue->tail = NULL;
        }
        node->flink = NULL;
        return;
    }

    /* Stop immediately once node is unlinked */
    CFE_PSP_SQ_FOR_EVERY(queue, prev)
    {
        if (prev->flink == node)
        {
            (void)CFE_PSP_SQ_RemAfter(prev, queue);
            break;
        }
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_Rem(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    CFE_PSP_DQ_Entry_t *prev;
    CFE_PSP_DQ_Entry_t *next;

    if (node == NULL || queue == NULL || queue->head == NULL)
    {
        return;
    }

    prev = node->blink;
    next = node->flink;

    if (prev == NULL)
    {
        queue->head = next;
    }
    else
    {
        prev->flink = next;
    }

    if (next == NULL)
    {
        queue->tail = prev;
    }
    else
    {
        next->blink = prev;
    }

    node->flink = NULL;
    node->blink = NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemAfter(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue)
{
    CFE_PSP_SQ_Entry_t *ret;

    if (node == NULL || queue == NULL || queue->head == NULL)
    {
        return NULL;
    }

    ret = node->flink;
    if (ret != NULL)
    {
        if (queue->tail == ret)
        {
            queue->tail = node;
            node->flink = NULL;
        }
        else
        {
            node->flink = ret->flink;
        }

        ret->flink = NULL;
    }

    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemAfter(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    CFE_PSP_DQ_Entry_t *ret;

    if (node == NULL || queue == NULL || queue->head == NULL)
    {
        return NULL;
    }

    ret = node->flink;
    if (ret != NULL)
    {
        CFE_PSP_DQ_Rem(ret, queue);
    }

    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemLast(CFE_PSP_SQ_Queue_t *queue)
{
    CFE_PSP_SQ_Entry_t *ret;

    if (queue == NULL || queue->tail == NULL)
    {
        return NULL;
    }

    ret = queue->tail;
    if (queue->head == queue->tail)
    {
        queue->head = NULL;
        queue->tail = NULL;
    }
    else
    {
        CFE_PSP_SQ_Entry_t *prev;
        for (prev = queue->head; prev != NULL && prev->flink != ret; prev = prev->flink)
        {
            /* Advance until predecessor of tail is found */
        }

        if (prev != NULL)
        {
            prev->flink = NULL;
            queue->tail = prev;
        }
    }

    ret->flink = NULL;
    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemLast(CFE_PSP_DQ_Queue_t *queue)
{
    CFE_PSP_DQ_Entry_t *ret;
    CFE_PSP_DQ_Entry_t *prev;

    if (queue == NULL || queue->tail == NULL)
    {
        return NULL;
    }

    ret  = queue->tail;
    prev = ret->blink;

    if (prev == NULL)
    {
        queue->head = NULL;
        queue->tail = NULL;
    }
    else
    {
        queue->tail = prev;
        prev->flink = NULL;
    }

    ret->flink = NULL;
    ret->blink = NULL;
    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemFirst(CFE_PSP_SQ_Queue_t *queue)
{
    CFE_PSP_SQ_Entry_t *ret;

    if (queue == NULL || queue->head == NULL)
    {
        return NULL;
    }

    ret         = queue->head;
    queue->head = ret->flink;
    if (queue->head == NULL)
    {
        queue->tail = NULL;
    }

    ret->flink = NULL;
    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemFirst(CFE_PSP_DQ_Queue_t *queue)
{
    CFE_PSP_DQ_Entry_t *ret;
    CFE_PSP_DQ_Entry_t *next;

    if (queue == NULL || queue->head == NULL)
    {
        return NULL;
    }

    ret  = queue->head;
    next = ret->flink;

    if (next == NULL)
    {
        queue->head = NULL;
        queue->tail = NULL;
    }
    else
    {
        queue->head = next;
        next->blink = NULL;
    }

    ret->flink = NULL;
    ret->blink = NULL;
    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_SQ_Cat(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst)
{
    if (src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (CFE_PSP_SQ_Empty(dst))
    {
        CFE_PSP_SQ_Move(src, dst);
    }
    else if (!CFE_PSP_SQ_Empty(src))
    {
        dst->tail->flink = src->head;
        dst->tail        = src->tail;
        CFE_PSP_SQ_Init(src);
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_Cat(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    if (src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (CFE_PSP_DQ_Empty(dst))
    {
        CFE_PSP_DQ_Move(src, dst);
    }
    else if (!CFE_PSP_DQ_Empty(src))
    {
        dst->tail->flink = src->head;
        src->head->blink = dst->tail;
        dst->tail        = src->tail;
        CFE_PSP_DQ_Init(src);
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_Split(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst)
{
    if (node == NULL || src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (src->head == node)
    {
        CFE_PSP_DQ_Move(src, dst);
    }
    else
    {
        dst->tail   = src->tail;
        dst->head   = node;
        src->tail   = node->blink;
        node->blink = NULL;
        if (src->tail != NULL)
        {
            src->tail->flink = NULL;
        }
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_SQ_Empty(const CFE_PSP_SQ_Queue_t *queue)
{
    return (queue == NULL || queue->head == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_DQ_Empty(const CFE_PSP_DQ_Queue_t *queue)
{
    return (queue == NULL || queue->head == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Next(const CFE_PSP_SQ_Entry_t *node)
{
    return (node != NULL) ? node->flink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Next(const CFE_PSP_DQ_Entry_t *node)
{
    return (node != NULL) ? node->flink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Prev(const CFE_PSP_DQ_Entry_t *node)
{
    return (node != NULL) ? node->blink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Peek(const CFE_PSP_SQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->head : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Peek(const CFE_PSP_DQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->head : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Tail(const CFE_PSP_SQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->tail : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Tail(const CFE_PSP_DQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->tail : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_SQ_InQueue(const CFE_PSP_SQ_Entry_t *node, const CFE_PSP_SQ_Queue_t *queue)
{
    return (node != NULL && queue != NULL && (node->flink != NULL || queue->tail == node));
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_DQ_InQueue(const CFE_PSP_DQ_Entry_t *node, const CFE_PSP_DQ_Queue_t *queue)
{
    return (node != NULL && queue != NULL && (node->flink != NULL || queue->tail == node));
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_SQ_IsSingular(const CFE_PSP_SQ_Queue_t *queue)
{
    return (!CFE_PSP_SQ_Empty(queue) && queue->head->flink == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool CFE_PSP_DQ_IsSingular(const CFE_PSP_DQ_Queue_t *queue)
{
    return (!CFE_PSP_DQ_Empty(queue) && queue->head->flink == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
size_t CFE_PSP_SQ_Count(const CFE_PSP_SQ_Queue_t *queue)
{
    const CFE_PSP_SQ_Entry_t *node;
    size_t                    count = 0;

    if (queue == NULL)
    {
        return 0;
    }

    for (node = queue->head; node != NULL; node = node->flink)
    {
        count++;
    }

    return count;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
size_t CFE_PSP_DQ_Count(const CFE_PSP_DQ_Queue_t *queue)
{
    const CFE_PSP_DQ_Entry_t *node;
    size_t                    count = 0;

    if (queue == NULL)
    {
        return 0;
    }

    for (node = queue->head; node != NULL; node = node->flink)
    {
        count++;
    }

    return count;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_AddFirstNonEmpty(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    node->blink        = NULL;
    node->flink        = queue->head;
    queue->head->blink = node;
    queue->head        = node;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_RemHead(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue)
{
    CFE_PSP_DQ_Entry_t *next = node->flink;
    queue->head              = next;
    next->blink              = NULL;
    node->flink              = NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_RemMid(CFE_PSP_DQ_Entry_t *node)
{
    CFE_PSP_DQ_Entry_t *prev = node->blink;
    CFE_PSP_DQ_Entry_t *next = node->flink;
    prev->flink              = next;
    next->blink              = prev;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_DQ_InsertMid(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *mid, CFE_PSP_DQ_Entry_t *next)
{
    mid->flink  = next;
    mid->blink  = prev;
    prev->flink = mid;
    next->blink = mid;
}
