/** @file Deterministic white-box coverage tests for cfe_psp_queue.c and cfe_psp_queue_api.h */
#include "cfe_psp_queue_api.h"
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
    CFE_PSP_SQ_Entry_t sq_link;
    CFE_PSP_DQ_Entry_t dq_link;
} test_item_t;

static int test_sq_operations(void)
{
    CFE_PSP_SQ_Queue_t  q1;
    CFE_PSP_SQ_Queue_t  q2;
    test_item_t         items[5];
    CFE_PSP_SQ_Entry_t *node;
    CFE_PSP_SQ_Entry_t *tmp;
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
    CFE_PSP_SQ_Init(NULL);
    CFE_PSP_SQ_Move(NULL, &q1);
    CFE_PSP_SQ_Move(&q1, NULL);
    CFE_PSP_SQ_AddFirst(NULL, &q1);
    CFE_PSP_SQ_AddLast(NULL, &q1);
    CFE_PSP_SQ_AddAfter(NULL, NULL, &q1);
    CFE_PSP_SQ_Rem(NULL, &q1);
    CFE_PSP_SQ_Cat(NULL, &q1);
    CHECK(CFE_PSP_SQ_Empty(NULL) == true);
    CHECK(CFE_PSP_SQ_Peek(NULL) == NULL);
    CHECK(CFE_PSP_SQ_Tail(NULL) == NULL);
    CHECK(CFE_PSP_SQ_Next(NULL) == NULL);
    CHECK(CFE_PSP_SQ_InQueue(NULL, NULL) == false);
    CHECK(CFE_PSP_SQ_IsSingular(NULL) == false);
    CHECK(CFE_PSP_SQ_RemFirst(NULL) == NULL);
    CHECK(CFE_PSP_SQ_RemLast(NULL) == NULL);
    CHECK(CFE_PSP_SQ_RemAfter(NULL, NULL) == NULL);
    CHECK(CFE_PSP_SQ_Count(NULL) == 0U);
    CHECK(CFE_PSP_SQ_CONTAINER_OF((CFE_PSP_SQ_Entry_t *)NULL, test_item_t, sq_link) == NULL);

    CFE_PSP_SQ_Init(&q1);
    CFE_PSP_SQ_Init(&q2);
    CHECK(CFE_PSP_SQ_Empty(&q1));
    CHECK(CFE_PSP_SQ_Count(&q1) == 0U);
    CHECK(CFE_PSP_SQ_RemFirst(&q1) == NULL);
    CHECK(CFE_PSP_SQ_RemLast(&q1) == NULL);
    CHECK(CFE_PSP_SQ_RemAfter(&items[0].sq_link, &q1) == NULL);
    CFE_PSP_SQ_Rem(&items[0].sq_link, &q1);

    /* AddFirst / AddLast / AddAfter: order [0, 1, 2, 3] */
    CFE_PSP_SQ_AddFirst(&items[1].sq_link, &q1);
    CHECK(CFE_PSP_SQ_IsSingular(&q1));
    CHECK(CFE_PSP_SQ_InQueue(&items[1].sq_link, &q1));
    CFE_PSP_SQ_AddFirst(&items[0].sq_link, &q1);
    CFE_PSP_SQ_AddLast(&items[3].sq_link, &q1);
    CFE_PSP_SQ_AddAfter(&items[1].sq_link, &items[2].sq_link, &q1);
    CHECK(!CFE_PSP_SQ_IsSingular(&q1));
    CHECK(CFE_PSP_SQ_Count(&q1) == 4U);
    CHECK(CFE_PSP_SQ_Peek(&q1) == &items[0].sq_link);
    CHECK(CFE_PSP_SQ_Tail(&q1) == &items[3].sq_link);
    CHECK(CFE_PSP_SQ_Next(&items[1].sq_link) == &items[2].sq_link);

    /* AddAfter tail appends */
    CFE_PSP_SQ_AddAfter(&items[3].sq_link, &items[4].sq_link, &q1);
    CHECK(CFE_PSP_SQ_Tail(&q1) == &items[4].sq_link);
    CHECK(CFE_PSP_SQ_Count(&q1) == 5U);

    /* Forward iteration */
    seen = 0;
    CFE_PSP_SQ_FOR_EVERY_ENTRY(&q1, entry, test_item_t, sq_link)
    {
        CHECK(entry->id == seen);
        seen++;
    }
    CHECK(seen == 5);

    /* Rem: remove middle (2), tail (4), non-member (2), head (0) */
    CFE_PSP_SQ_Rem(&items[2].sq_link, &q1);
    CHECK(items[2].sq_link.flink == NULL);
    CHECK(!CFE_PSP_SQ_InQueue(&items[2].sq_link, &q1));
    CHECK(CFE_PSP_SQ_Count(&q1) == 4U);

    CFE_PSP_SQ_Rem(&items[4].sq_link, &q1);
    CHECK(CFE_PSP_SQ_Tail(&q1) == &items[3].sq_link);
    CHECK(CFE_PSP_SQ_Count(&q1) == 3U);

    CFE_PSP_SQ_Rem(&items[2].sq_link, &q1); /* non-member no-op */
    CHECK(CFE_PSP_SQ_Count(&q1) == 3U);

    CFE_PSP_SQ_Rem(&items[0].sq_link, &q1);
    CHECK(CFE_PSP_SQ_Peek(&q1) == &items[1].sq_link);
    CHECK(CFE_PSP_SQ_Count(&q1) == 2U);

    /* RemLast, RemFirst, single-element Rem */
    CHECK(CFE_PSP_SQ_RemLast(&q1) == &items[3].sq_link);
    CHECK(CFE_PSP_SQ_IsSingular(&q1));
    CHECK(CFE_PSP_SQ_RemFirst(&q1) == &items[1].sq_link);
    CHECK(CFE_PSP_SQ_Empty(&q1));

    CFE_PSP_SQ_AddLast(&items[0].sq_link, &q1);
    CFE_PSP_SQ_Rem(&items[0].sq_link, &q1);
    CHECK(CFE_PSP_SQ_Empty(&q1) && CFE_PSP_SQ_Tail(&q1) == NULL);

    /* Move & Cat */
    CFE_PSP_SQ_AddLast(&items[0].sq_link, &q1);
    CFE_PSP_SQ_AddLast(&items[1].sq_link, &q1);
    CFE_PSP_SQ_Move(&q1, &q2);
    CHECK(CFE_PSP_SQ_Empty(&q1) && CFE_PSP_SQ_Count(&q2) == 2U);

    CFE_PSP_SQ_AddLast(&items[2].sq_link, &q1);
    CFE_PSP_SQ_Cat(&q1, &q2);
    CHECK(CFE_PSP_SQ_Empty(&q1) && CFE_PSP_SQ_Count(&q2) == 3U);

    /* Safe iteration removal */
    CFE_PSP_SQ_FOR_EVERY_SAFE(&q2, node, tmp)
    {
        CFE_PSP_SQ_Rem(node, &q2);
    }
    CHECK(CFE_PSP_SQ_Empty(&q2));

    CFE_PSP_SQ_AddLast(&items[0].sq_link, &q2);
    CFE_PSP_SQ_AddLast(&items[1].sq_link, &q2);
    CFE_PSP_SQ_FOR_EVERY_ENTRY_SAFE(&q2, entry, entry_tmp, test_item_t, sq_link)
    {
        CFE_PSP_SQ_Rem(&entry->sq_link, &q2);
    }
    CHECK(CFE_PSP_SQ_Empty(&q2));

    /* Cat into empty destination */
    CFE_PSP_SQ_AddLast(&items[0].sq_link, &q1);
    CFE_PSP_SQ_Cat(&q1, &q2);
    CHECK(CFE_PSP_SQ_Empty(&q1) && CFE_PSP_SQ_IsSingular(&q2));

    /* RemAfter tail & middle */
    CFE_PSP_SQ_AddLast(&items[1].sq_link, &q2);
    CFE_PSP_SQ_AddLast(&items[2].sq_link, &q2);
    CHECK(CFE_PSP_SQ_RemAfter(&items[0].sq_link, &q2) == &items[1].sq_link);
    CHECK(CFE_PSP_SQ_RemAfter(&items[0].sq_link, &q2) == &items[2].sq_link);
    CHECK(CFE_PSP_SQ_RemAfter(&items[0].sq_link, &q2) == NULL);
    CHECK(CFE_PSP_SQ_Tail(&q2) == &items[0].sq_link);
    CHECK(CFE_PSP_SQ_RemLast(&q2) == &items[0].sq_link);
    CHECK(CFE_PSP_SQ_Empty(&q2));

    return 0;
}

static int test_dq_operations(void)
{
    CFE_PSP_DQ_Queue_t  q1;
    CFE_PSP_DQ_Queue_t  q2;
    test_item_t         items[5];
    CFE_PSP_DQ_Entry_t *node;
    CFE_PSP_DQ_Entry_t *tmp;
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
    CFE_PSP_DQ_Init(NULL);
    CFE_PSP_DQ_Move(NULL, &q1);
    CFE_PSP_DQ_AddFirst(NULL, &q1);
    CFE_PSP_DQ_AddLast(NULL, &q1);
    CFE_PSP_DQ_AddBefore(NULL, NULL, &q1);
    CFE_PSP_DQ_AddAfter(NULL, NULL, &q1);
    CFE_PSP_DQ_Rem(NULL, &q1);
    CFE_PSP_DQ_Cat(NULL, &q1);
    CFE_PSP_DQ_Split(NULL, &q1, &q2);
    CHECK(CFE_PSP_DQ_Empty(NULL) == true);
    CHECK(CFE_PSP_DQ_Peek(NULL) == NULL);
    CHECK(CFE_PSP_DQ_Tail(NULL) == NULL);
    CHECK(CFE_PSP_DQ_Next(NULL) == NULL);
    CHECK(CFE_PSP_DQ_Prev(NULL) == NULL);
    CHECK(CFE_PSP_DQ_InQueue(NULL, NULL) == false);
    CHECK(CFE_PSP_DQ_IsSingular(NULL) == false);
    CHECK(CFE_PSP_DQ_RemFirst(NULL) == NULL);
    CHECK(CFE_PSP_DQ_RemLast(NULL) == NULL);
    CHECK(CFE_PSP_DQ_RemAfter(NULL, NULL) == NULL);
    CHECK(CFE_PSP_DQ_Count(NULL) == 0U);

    CFE_PSP_DQ_Init(&q1);
    CFE_PSP_DQ_Init(&q2);
    CHECK(CFE_PSP_DQ_Empty(&q1));
    CHECK(CFE_PSP_DQ_RemFirst(&q1) == NULL);
    CHECK(CFE_PSP_DQ_RemLast(&q1) == NULL);
    CHECK(CFE_PSP_DQ_RemAfter(&items[0].dq_link, &q1) == NULL);

    /* Build [0, 1, 2, 3, 4] via AddFirst, AddLast, AddBefore, AddAfter */
    CFE_PSP_DQ_AddFirst(&items[2].dq_link, &q1);
    CHECK(CFE_PSP_DQ_IsSingular(&q1));
    CHECK(CFE_PSP_DQ_InQueue(&items[2].dq_link, &q1));
    CFE_PSP_DQ_AddBefore(&items[2].dq_link, &items[0].dq_link, &q1);
    CFE_PSP_DQ_AddBefore(&items[2].dq_link, &items[1].dq_link, &q1);
    CFE_PSP_DQ_AddAfter(&items[2].dq_link, &items[4].dq_link, &q1);
    CFE_PSP_DQ_AddAfter(&items[2].dq_link, &items[3].dq_link, &q1);
    CHECK(CFE_PSP_DQ_Count(&q1) == 5U);
    CHECK(CFE_PSP_DQ_Prev(&items[2].dq_link) == &items[1].dq_link);
    CHECK(CFE_PSP_DQ_Next(&items[2].dq_link) == &items[3].dq_link);

    seen = 0;
    CFE_PSP_DQ_FOR_EVERY_ENTRY(&q1, entry, test_item_t, dq_link)
    {
        CHECK(entry->id == seen);
        seen++;
    }
    CHECK(seen == 5);

    /* Split at middle: q1=[0,1], q2=[2,3,4] */
    CFE_PSP_DQ_Split(&items[2].dq_link, &q1, &q2);
    CHECK(CFE_PSP_DQ_Count(&q1) == 2U && CFE_PSP_DQ_Tail(&q1) == &items[1].dq_link);
    CHECK(CFE_PSP_DQ_Count(&q2) == 3U && CFE_PSP_DQ_Peek(&q2) == &items[2].dq_link);
    CHECK(items[1].dq_link.flink == NULL && items[2].dq_link.blink == NULL);

    /* Split at head moves entire queue back: q2=[], q1=[2,3,4] */
    CFE_PSP_DQ_Cat(&q2, &q1);
    CHECK(CFE_PSP_DQ_Count(&q1) == 5U && CFE_PSP_DQ_Empty(&q2));
    CFE_PSP_DQ_Split(&items[0].dq_link, &q1, &q2);
    CHECK(CFE_PSP_DQ_Empty(&q1) && CFE_PSP_DQ_Count(&q2) == 5U);

    /* RemAfter, Rem, RemFirst, RemLast */
    CHECK(CFE_PSP_DQ_RemAfter(&items[2].dq_link, &q2) == &items[3].dq_link);
    CHECK(CFE_PSP_DQ_Count(&q2) == 4U);
    CFE_PSP_DQ_Rem(&items[2].dq_link, &q2);
    CHECK(items[2].dq_link.flink == NULL && items[2].dq_link.blink == NULL);
    CHECK(CFE_PSP_DQ_RemLast(&q2) == &items[4].dq_link);
    CHECK(CFE_PSP_DQ_RemFirst(&q2) == &items[0].dq_link);
    CHECK(CFE_PSP_DQ_IsSingular(&q2));
    CHECK(CFE_PSP_DQ_RemLast(&q2) == &items[1].dq_link);
    CHECK(CFE_PSP_DQ_Empty(&q2));

    /* Safe iteration removal */
    CFE_PSP_DQ_AddLast(&items[0].dq_link, &q1);
    CFE_PSP_DQ_AddLast(&items[1].dq_link, &q1);
    CFE_PSP_DQ_FOR_EVERY_SAFE(&q1, node, tmp)
    {
        CFE_PSP_DQ_Rem(node, &q1);
    }
    CHECK(CFE_PSP_DQ_Empty(&q1));

    CFE_PSP_DQ_AddLast(&items[0].dq_link, &q1);
    CFE_PSP_DQ_AddLast(&items[1].dq_link, &q1);
    CFE_PSP_DQ_FOR_EVERY_ENTRY_SAFE(&q1, entry, entry_tmp, test_item_t, dq_link)
    {
        CFE_PSP_DQ_Rem(&entry->dq_link, &q1);
    }
    CHECK(CFE_PSP_DQ_Empty(&q1));

    /* Fast-path helpers from NuttX sched/sched/queue.h */
    CFE_PSP_DQ_AddFirst(&items[2].dq_link, &q1);
    CFE_PSP_DQ_AddFirstNonEmpty(&items[0].dq_link, &q1);
    CFE_PSP_DQ_InsertMid(&items[0].dq_link, &items[1].dq_link, &items[2].dq_link);
    CHECK(CFE_PSP_DQ_Count(&q1) == 3U);
    CHECK(CFE_PSP_DQ_Prev(&items[1].dq_link) == &items[0].dq_link);
    CHECK(CFE_PSP_DQ_Next(&items[1].dq_link) == &items[2].dq_link);

    CFE_PSP_DQ_RemMid(&items[1].dq_link);
    CHECK(CFE_PSP_DQ_Count(&q1) == 2U);
    CHECK(CFE_PSP_DQ_Next(&items[0].dq_link) == &items[2].dq_link);
    CHECK(CFE_PSP_DQ_Prev(&items[2].dq_link) == &items[0].dq_link);

    CFE_PSP_DQ_RemHead(&items[0].dq_link, &q1);
    CHECK(CFE_PSP_DQ_IsSingular(&q1));
    CHECK(CFE_PSP_DQ_Peek(&q1) == &items[2].dq_link);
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
