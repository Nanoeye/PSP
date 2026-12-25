/************************************************************************
 * Intrusive Singly- and Doubly-Linked Queue Implementation
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Include Files
*/
#include "psp_queue_api.h"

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
void PSP_SQ_Init(PSP_SQ_Queue_t *queue)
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
void PSP_DQ_Init(PSP_DQ_Queue_t *queue)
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
void PSP_SQ_Move(PSP_SQ_Queue_t *src, PSP_SQ_Queue_t *dst)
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
void PSP_DQ_Move(PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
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
void PSP_SQ_AddFirst(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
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
void PSP_DQ_AddFirst(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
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
void PSP_SQ_AddLast(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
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
void PSP_DQ_AddLast(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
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
void PSP_DQ_AddBefore(PSP_DQ_Entry_t *next, PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || next == NULL || next == queue->head)
    {
        PSP_DQ_AddFirst(node, queue);
    }
    else
    {
        PSP_DQ_Entry_t *prev = next->blink;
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
void PSP_SQ_AddAfter(PSP_SQ_Entry_t *prev, PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || prev == NULL || prev == queue->tail)
    {
        PSP_SQ_AddLast(node, queue);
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
void PSP_DQ_AddAfter(PSP_DQ_Entry_t *prev, PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    if (node == NULL || queue == NULL)
    {
        return;
    }

    if (queue->head == NULL || prev == NULL || prev == queue->tail)
    {
        PSP_DQ_AddLast(node, queue);
    }
    else
    {
        PSP_DQ_Entry_t *next = prev->flink;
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
void PSP_SQ_Rem(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    PSP_SQ_Entry_t *prev;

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
    PSP_SQ_FOR_EVERY(queue, prev)
    {
        if (prev->flink == node)
        {
            (void)PSP_SQ_RemAfter(prev, queue);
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
void PSP_DQ_Rem(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    PSP_DQ_Entry_t *prev;
    PSP_DQ_Entry_t *next;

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
PSP_SQ_Entry_t *PSP_SQ_RemAfter(PSP_SQ_Entry_t *node, PSP_SQ_Queue_t *queue)
{
    PSP_SQ_Entry_t *ret;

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
PSP_DQ_Entry_t *PSP_DQ_RemAfter(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    PSP_DQ_Entry_t *ret;

    if (node == NULL || queue == NULL || queue->head == NULL)
    {
        return NULL;
    }

    ret = node->flink;
    if (ret != NULL)
    {
        PSP_DQ_Rem(ret, queue);
    }

    return ret;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_SQ_Entry_t *PSP_SQ_RemLast(PSP_SQ_Queue_t *queue)
{
    PSP_SQ_Entry_t *ret;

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
        PSP_SQ_Entry_t *prev;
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
PSP_DQ_Entry_t *PSP_DQ_RemLast(PSP_DQ_Queue_t *queue)
{
    PSP_DQ_Entry_t *ret;
    PSP_DQ_Entry_t *prev;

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
PSP_SQ_Entry_t *PSP_SQ_RemFirst(PSP_SQ_Queue_t *queue)
{
    PSP_SQ_Entry_t *ret;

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
PSP_DQ_Entry_t *PSP_DQ_RemFirst(PSP_DQ_Queue_t *queue)
{
    PSP_DQ_Entry_t *ret;
    PSP_DQ_Entry_t *next;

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
void PSP_SQ_Cat(PSP_SQ_Queue_t *src, PSP_SQ_Queue_t *dst)
{
    if (src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (PSP_SQ_Empty(dst))
    {
        PSP_SQ_Move(src, dst);
    }
    else if (!PSP_SQ_Empty(src))
    {
        dst->tail->flink = src->head;
        dst->tail        = src->tail;
        PSP_SQ_Init(src);
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void PSP_DQ_Cat(PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
{
    if (src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (PSP_DQ_Empty(dst))
    {
        PSP_DQ_Move(src, dst);
    }
    else if (!PSP_DQ_Empty(src))
    {
        dst->tail->flink = src->head;
        src->head->blink = dst->tail;
        dst->tail        = src->tail;
        PSP_DQ_Init(src);
    }
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void PSP_DQ_Split(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *src, PSP_DQ_Queue_t *dst)
{
    if (node == NULL || src == NULL || dst == NULL || src == dst)
    {
        return;
    }

    if (src->head == node)
    {
        PSP_DQ_Move(src, dst);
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
bool PSP_SQ_Empty(const PSP_SQ_Queue_t *queue)
{
    return (queue == NULL || queue->head == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool PSP_DQ_Empty(const PSP_DQ_Queue_t *queue)
{
    return (queue == NULL || queue->head == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_SQ_Entry_t *PSP_SQ_Next(const PSP_SQ_Entry_t *node)
{
    return (node != NULL) ? node->flink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_DQ_Entry_t *PSP_DQ_Next(const PSP_DQ_Entry_t *node)
{
    return (node != NULL) ? node->flink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_DQ_Entry_t *PSP_DQ_Prev(const PSP_DQ_Entry_t *node)
{
    return (node != NULL) ? node->blink : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_SQ_Entry_t *PSP_SQ_Peek(const PSP_SQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->head : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_DQ_Entry_t *PSP_DQ_Peek(const PSP_DQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->head : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_SQ_Entry_t *PSP_SQ_Tail(const PSP_SQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->tail : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
PSP_DQ_Entry_t *PSP_DQ_Tail(const PSP_DQ_Queue_t *queue)
{
    return (queue != NULL) ? queue->tail : NULL;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool PSP_SQ_InQueue(const PSP_SQ_Entry_t *node, const PSP_SQ_Queue_t *queue)
{
    return (node != NULL && queue != NULL && (node->flink != NULL || queue->tail == node));
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool PSP_DQ_InQueue(const PSP_DQ_Entry_t *node, const PSP_DQ_Queue_t *queue)
{
    return (node != NULL && queue != NULL && (node->flink != NULL || queue->tail == node));
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool PSP_SQ_IsSingular(const PSP_SQ_Queue_t *queue)
{
    return (!PSP_SQ_Empty(queue) && queue->head->flink == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
bool PSP_DQ_IsSingular(const PSP_DQ_Queue_t *queue)
{
    return (!PSP_DQ_Empty(queue) && queue->head->flink == NULL);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
size_t PSP_SQ_Count(const PSP_SQ_Queue_t *queue)
{
    const PSP_SQ_Entry_t *node;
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
size_t PSP_DQ_Count(const PSP_DQ_Queue_t *queue)
{
    const PSP_DQ_Entry_t *node;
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
void PSP_DQ_AddFirstNonEmpty(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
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
void PSP_DQ_RemHead(PSP_DQ_Entry_t *node, PSP_DQ_Queue_t *queue)
{
    PSP_DQ_Entry_t *next = node->flink;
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
void PSP_DQ_RemMid(PSP_DQ_Entry_t *node)
{
    PSP_DQ_Entry_t *prev = node->blink;
    PSP_DQ_Entry_t *next = node->flink;
    prev->flink              = next;
    next->blink              = prev;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void PSP_DQ_InsertMid(PSP_DQ_Entry_t *prev, PSP_DQ_Entry_t *mid, PSP_DQ_Entry_t *next)
{
    mid->flink  = next;
    mid->blink  = prev;
    prev->flink = mid;
    next->blink = mid;
}
