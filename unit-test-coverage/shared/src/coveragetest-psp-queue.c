/** @file Deterministic white-box coverage tests for psp_queue.c and psp_queue_api.h */
#include "psp_queue_api.h"
#include <stdio.h>
#include <string.h>

#define CHECK(expr)                                                           \
    do                                                                        \
    {                                                                         \
        if (!(expr))                                                          \
        {                                                                     \
            fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); \
            return 1;                                                         \
        }                                                                     \
    } while (0)

typedef struct
{
    int                id;
    PSP_SQ_Entry_t sq_link;
    PSP_DQ_Entry_t dq_link;
} test_item_t;

static int test_sq_operations(void)
{
    PSP_SQ_Queue_t  q1;
    PSP_SQ_Queue_t  q2;
    test_item_t         items[5];
    PSP_SQ_Entry_t *node;
    PSP_SQ_Entry_t *tmp;
    test_item_t        *entry;
    test_item_t        *entry_tmp;
    size_t              i;
    int                 seen;

    memset(items, 0, sizeof(items));
    for (i = 0; i < 5U; ++i)
    {
        items[i].id = (int)i;
    }

    /* NULL safety checks */
    PSP_SQ_Init(NULL);
    PSP_SQ_Move(NULL, &q1);
    PSP_SQ_Move(&q1, NULL);
    PSP_SQ_AddFirst(NULL, &q1);
    PSP_SQ_AddLast(NULL, &q1);
    PSP_SQ_AddAfter(NULL, NULL, &q1);
    PSP_SQ_Rem(NULL, &q1);
    PSP_SQ_Cat(NULL, &q1);
    CHECK(PSP_SQ_Empty(NULL) == true);
    CHECK(PSP_SQ_Peek(NULL) == NULL);
    CHECK(PSP_SQ_Tail(NULL) == NULL);
    CHECK(PSP_SQ_Next(NULL) == NULL);
    CHECK(PSP_SQ_InQueue(NULL, NULL) == false);
    CHECK(PSP_SQ_IsSingular(NULL) == false);
    CHECK(PSP_SQ_RemFirst(NULL) == NULL);
    CHECK(PSP_SQ_RemLast(NULL) == NULL);
    CHECK(PSP_SQ_RemAfter(NULL, NULL) == NULL);
    CHECK(PSP_SQ_Count(NULL) == 0U);
    CHECK(PSP_SQ_CONTAINER_OF((PSP_SQ_Entry_t *)NULL, test_item_t, sq_link) == NULL);

    PSP_SQ_Init(&q1);
    PSP_SQ_Init(&q2);
    CHECK(PSP_SQ_Empty(&q1));
    CHECK(PSP_SQ_Count(&q1) == 0U);
    CHECK(PSP_SQ_RemFirst(&q1) == NULL);
    CHECK(PSP_SQ_RemLast(&q1) == NULL);
    CHECK(PSP_SQ_RemAfter(&items[0].sq_link, &q1) == NULL);
    PSP_SQ_Rem(&items[0].sq_link, &q1);

    /* AddFirst / AddLast / AddAfter: order [0, 1, 2, 3] */
    PSP_SQ_AddFirst(&items[1].sq_link, &q1);
    CHECK(PSP_SQ_IsSingular(&q1));
    CHECK(PSP_SQ_InQueue(&items[1].sq_link, &q1));
    PSP_SQ_AddFirst(&items[0].sq_link, &q1);
    PSP_SQ_AddLast(&items[3].sq_link, &q1);
    PSP_SQ_AddAfter(&items[1].sq_link, &items[2].sq_link, &q1);
    CHECK(!PSP_SQ_IsSingular(&q1));
    CHECK(PSP_SQ_Count(&q1) == 4U);
    CHECK(PSP_SQ_Peek(&q1) == &items[0].sq_link);
    CHECK(PSP_SQ_Tail(&q1) == &items[3].sq_link);
    CHECK(PSP_SQ_Next(&items[1].sq_link) == &items[2].sq_link);

    /* AddAfter tail appends */
    PSP_SQ_AddAfter(&items[3].sq_link, &items[4].sq_link, &q1);
    CHECK(PSP_SQ_Tail(&q1) == &items[4].sq_link);
    CHECK(PSP_SQ_Count(&q1) == 5U);

    /* Forward iteration */
    seen = 0;
    PSP_SQ_FOR_EVERY_ENTRY(&q1, entry, test_item_t, sq_link)
    {
        CHECK(entry->id == seen);
        seen++;
    }
    CHECK(seen == 5);

    /* Rem: remove middle (2), tail (4), non-member (2), head (0) */
    PSP_SQ_Rem(&items[2].sq_link, &q1);
    CHECK(items[2].sq_link.flink == NULL);
    CHECK(!PSP_SQ_InQueue(&items[2].sq_link, &q1));
    CHECK(PSP_SQ_Count(&q1) == 4U);

    PSP_SQ_Rem(&items[4].sq_link, &q1);
    CHECK(PSP_SQ_Tail(&q1) == &items[3].sq_link);
    CHECK(PSP_SQ_Count(&q1) == 3U);

    PSP_SQ_Rem(&items[2].sq_link, &q1); /* non-member no-op */
    CHECK(PSP_SQ_Count(&q1) == 3U);

    PSP_SQ_Rem(&items[0].sq_link, &q1);
    CHECK(PSP_SQ_Peek(&q1) == &items[1].sq_link);
    CHECK(PSP_SQ_Count(&q1) == 2U);

    /* RemLast, RemFirst, single-element Rem */
    CHECK(PSP_SQ_RemLast(&q1) == &items[3].sq_link);
    CHECK(PSP_SQ_IsSingular(&q1));
    CHECK(PSP_SQ_RemFirst(&q1) == &items[1].sq_link);
    CHECK(PSP_SQ_Empty(&q1));

    PSP_SQ_AddLast(&items[0].sq_link, &q1);
    PSP_SQ_Rem(&items[0].sq_link, &q1);
    CHECK(PSP_SQ_Empty(&q1) && PSP_SQ_Tail(&q1) == NULL);

    /* Move & Cat */
    PSP_SQ_AddLast(&items[0].sq_link, &q1);
    PSP_SQ_AddLast(&items[1].sq_link, &q1);
    PSP_SQ_Move(&q1, &q2);
    CHECK(PSP_SQ_Empty(&q1) && PSP_SQ_Count(&q2) == 2U);

    PSP_SQ_AddLast(&items[2].sq_link, &q1);
    PSP_SQ_Cat(&q1, &q2);
    CHECK(PSP_SQ_Empty(&q1) && PSP_SQ_Count(&q2) == 3U);

    /* Safe iteration removal */
    PSP_SQ_FOR_EVERY_SAFE(&q2, node, tmp)
    {
        PSP_SQ_Rem(node, &q2);
    }
    CHECK(PSP_SQ_Empty(&q2));

    PSP_SQ_AddLast(&items[0].sq_link, &q2);
    PSP_SQ_AddLast(&items[1].sq_link, &q2);
    PSP_SQ_FOR_EVERY_ENTRY_SAFE(&q2, entry, entry_tmp, test_item_t, sq_link)
    {
        PSP_SQ_Rem(&entry->sq_link, &q2);
    }
    CHECK(PSP_SQ_Empty(&q2));

    /* Cat into empty destination */
    PSP_SQ_AddLast(&items[0].sq_link, &q1);
    PSP_SQ_Cat(&q1, &q2);
    CHECK(PSP_SQ_Empty(&q1) && PSP_SQ_IsSingular(&q2));

    /* RemAfter tail & middle */
    PSP_SQ_AddLast(&items[1].sq_link, &q2);
    PSP_SQ_AddLast(&items[2].sq_link, &q2);
    CHECK(PSP_SQ_RemAfter(&items[0].sq_link, &q2) == &items[1].sq_link);
    CHECK(PSP_SQ_RemAfter(&items[0].sq_link, &q2) == &items[2].sq_link);
    CHECK(PSP_SQ_RemAfter(&items[0].sq_link, &q2) == NULL);
    CHECK(PSP_SQ_Tail(&q2) == &items[0].sq_link);
    CHECK(PSP_SQ_RemLast(&q2) == &items[0].sq_link);
    CHECK(PSP_SQ_Empty(&q2));

    return 0;
}

static int test_dq_operations(void)
{
    PSP_DQ_Queue_t  q1;
    PSP_DQ_Queue_t  q2;
    test_item_t         items[5];
    PSP_DQ_Entry_t *node;
    PSP_DQ_Entry_t *tmp;
    test_item_t        *entry;
    test_item_t        *entry_tmp;
    size_t              i;
    int                 seen;

    memset(items, 0, sizeof(items));
    for (i = 0; i < 5U; ++i)
    {
        items[i].id = (int)i;
    }

    /* NULL safety checks */
    PSP_DQ_Init(NULL);
    PSP_DQ_Move(NULL, &q1);
    PSP_DQ_AddFirst(NULL, &q1);
    PSP_DQ_AddLast(NULL, &q1);
    PSP_DQ_AddBefore(NULL, NULL, &q1);
    PSP_DQ_AddAfter(NULL, NULL, &q1);
    PSP_DQ_Rem(NULL, &q1);
    PSP_DQ_Cat(NULL, &q1);
    PSP_DQ_Split(NULL, &q1, &q2);
    CHECK(PSP_DQ_Empty(NULL) == true);
    CHECK(PSP_DQ_Peek(NULL) == NULL);
    CHECK(PSP_DQ_Tail(NULL) == NULL);
    CHECK(PSP_DQ_Next(NULL) == NULL);
    CHECK(PSP_DQ_Prev(NULL) == NULL);
    CHECK(PSP_DQ_InQueue(NULL, NULL) == false);
    CHECK(PSP_DQ_IsSingular(NULL) == false);
    CHECK(PSP_DQ_RemFirst(NULL) == NULL);
    CHECK(PSP_DQ_RemLast(NULL) == NULL);
    CHECK(PSP_DQ_RemAfter(NULL, NULL) == NULL);
    CHECK(PSP_DQ_Count(NULL) == 0U);

    PSP_DQ_Init(&q1);
    PSP_DQ_Init(&q2);
    CHECK(PSP_DQ_Empty(&q1));
    CHECK(PSP_DQ_RemFirst(&q1) == NULL);
    CHECK(PSP_DQ_RemLast(&q1) == NULL);
    CHECK(PSP_DQ_RemAfter(&items[0].dq_link, &q1) == NULL);

    /* Build [0, 1, 2, 3, 4] via AddFirst, AddLast, AddBefore, AddAfter */
    PSP_DQ_AddFirst(&items[2].dq_link, &q1);
    CHECK(PSP_DQ_IsSingular(&q1));
    CHECK(PSP_DQ_InQueue(&items[2].dq_link, &q1));
    PSP_DQ_AddBefore(&items[2].dq_link, &items[0].dq_link, &q1);
    PSP_DQ_AddBefore(&items[2].dq_link, &items[1].dq_link, &q1);
    PSP_DQ_AddAfter(&items[2].dq_link, &items[4].dq_link, &q1);
    PSP_DQ_AddAfter(&items[2].dq_link, &items[3].dq_link, &q1);
    CHECK(PSP_DQ_Count(&q1) == 5U);
    CHECK(PSP_DQ_Prev(&items[2].dq_link) == &items[1].dq_link);
    CHECK(PSP_DQ_Next(&items[2].dq_link) == &items[3].dq_link);

    seen = 0;
    PSP_DQ_FOR_EVERY_ENTRY(&q1, entry, test_item_t, dq_link)
    {
        CHECK(entry->id == seen);
        seen++;
    }
    CHECK(seen == 5);

    /* Split at middle: q1=[0,1], q2=[2,3,4] */
    PSP_DQ_Split(&items[2].dq_link, &q1, &q2);
    CHECK(PSP_DQ_Count(&q1) == 2U && PSP_DQ_Tail(&q1) == &items[1].dq_link);
    CHECK(PSP_DQ_Count(&q2) == 3U && PSP_DQ_Peek(&q2) == &items[2].dq_link);
    CHECK(items[1].dq_link.flink == NULL && items[2].dq_link.blink == NULL);

    /* Split at head moves entire queue back: q2=[], q1=[2,3,4] */
    PSP_DQ_Cat(&q2, &q1);
    CHECK(PSP_DQ_Count(&q1) == 5U && PSP_DQ_Empty(&q2));
    PSP_DQ_Split(&items[0].dq_link, &q1, &q2);
    CHECK(PSP_DQ_Empty(&q1) && PSP_DQ_Count(&q2) == 5U);

    /* RemAfter, Rem, RemFirst, RemLast */
    CHECK(PSP_DQ_RemAfter(&items[2].dq_link, &q2) == &items[3].dq_link);
    CHECK(PSP_DQ_Count(&q2) == 4U);
    PSP_DQ_Rem(&items[2].dq_link, &q2);
    CHECK(items[2].dq_link.flink == NULL && items[2].dq_link.blink == NULL);
    CHECK(PSP_DQ_RemLast(&q2) == &items[4].dq_link);
    CHECK(PSP_DQ_RemFirst(&q2) == &items[0].dq_link);
    CHECK(PSP_DQ_IsSingular(&q2));
    CHECK(PSP_DQ_RemLast(&q2) == &items[1].dq_link);
    CHECK(PSP_DQ_Empty(&q2));

    /* Safe iteration removal */
    PSP_DQ_AddLast(&items[0].dq_link, &q1);
    PSP_DQ_AddLast(&items[1].dq_link, &q1);
    PSP_DQ_FOR_EVERY_SAFE(&q1, node, tmp)
    {
        PSP_DQ_Rem(node, &q1);
    }
    CHECK(PSP_DQ_Empty(&q1));

    PSP_DQ_AddLast(&items[0].dq_link, &q1);
    PSP_DQ_AddLast(&items[1].dq_link, &q1);
    PSP_DQ_FOR_EVERY_ENTRY_SAFE(&q1, entry, entry_tmp, test_item_t, dq_link)
    {
        PSP_DQ_Rem(&entry->dq_link, &q1);
    }
    CHECK(PSP_DQ_Empty(&q1));

    /* Fast-path helpers from NuttX sched/sched/queue.h */
    PSP_DQ_AddFirst(&items[2].dq_link, &q1);
    PSP_DQ_AddFirstNonEmpty(&items[0].dq_link, &q1);
    PSP_DQ_InsertMid(&items[0].dq_link, &items[1].dq_link, &items[2].dq_link);
    CHECK(PSP_DQ_Count(&q1) == 3U);
    CHECK(PSP_DQ_Prev(&items[1].dq_link) == &items[0].dq_link);
    CHECK(PSP_DQ_Next(&items[1].dq_link) == &items[2].dq_link);

    PSP_DQ_RemMid(&items[1].dq_link);
    CHECK(PSP_DQ_Count(&q1) == 2U);
    CHECK(PSP_DQ_Next(&items[0].dq_link) == &items[2].dq_link);
    CHECK(PSP_DQ_Prev(&items[2].dq_link) == &items[0].dq_link);

    PSP_DQ_RemHead(&items[0].dq_link, &q1);
    CHECK(PSP_DQ_IsSingular(&q1));
    CHECK(PSP_DQ_Peek(&q1) == &items[2].dq_link);
    CHECK(items[2].dq_link.blink == NULL);
    CHECK(items[0].dq_link.flink == NULL);

    return 0;
}

int main(void)
{
    if (test_sq_operations() != 0)
    {
        return 1;
    }

    if (test_dq_operations() != 0)
    {
        return 1;
    }

    return 0;
}
