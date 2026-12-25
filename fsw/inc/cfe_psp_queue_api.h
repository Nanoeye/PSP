/************************************************************************
 * Intrusive Singly- and Doubly-Linked Queue Public API
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Purpose:  This file contains the cFE Platform Support Package (PSP)
**            intrusive singly-linked (CFE_PSP_SQ_*) and doubly-linked
**            (CFE_PSP_DQ_*) queue types, container/traversal macros,
**            and function prototypes.
**            All operations are implemented in cfe_psp_queue.c with zero
**            OS dependency and zero dynamic memory allocation.
*/

#ifndef CFE_PSP_QUEUE_API_H
#define CFE_PSP_QUEUE_API_H

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include <stddef.h>
#include "common_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 TYPE DEFINITIONS
 ******************************************************************************/

/** @brief Intrusive singly-linked queue node */
typedef struct CFE_PSP_SQ_Entry
{
    struct CFE_PSP_SQ_Entry *flink;
} CFE_PSP_SQ_Entry_t;

/** @brief Intrusive doubly-linked queue node */
typedef struct CFE_PSP_DQ_Entry
{
    struct CFE_PSP_DQ_Entry *flink;
    struct CFE_PSP_DQ_Entry *blink;
} CFE_PSP_DQ_Entry_t;

/** @brief Singly-linked queue header tracking both head and tail */
typedef struct CFE_PSP_SQ_Queue
{
    CFE_PSP_SQ_Entry_t *head;
    CFE_PSP_SQ_Entry_t *tail;
} CFE_PSP_SQ_Queue_t;

/** @brief Doubly-linked queue header tracking both head and tail */
typedef struct CFE_PSP_DQ_Queue
{
    CFE_PSP_DQ_Entry_t *head;
    CFE_PSP_DQ_Entry_t *tail;
} CFE_PSP_DQ_Queue_t;

/******************************************************************************
 PRE-PROCESSOR DEFINITIONS
 ******************************************************************************/

/**
 * @brief Recover the enclosing structure pointer from a singly-linked entry pointer
 *
 * Returns NULL if @p ptr is NULL.
 */
#define CFE_PSP_SQ_CONTAINER_OF(ptr, type, member) \
    ((ptr) != NULL ? ((type *)(void *)((uintptr_t)(ptr) - offsetof(type, member))) : NULL)

/** @brief Recover the enclosing structure pointer from a doubly-linked entry pointer */
#define CFE_PSP_DQ_CONTAINER_OF(ptr, type, member) CFE_PSP_SQ_CONTAINER_OF(ptr, type, member)

/** @brief Iterate over every node pointer in a singly-linked queue */
#define CFE_PSP_SQ_FOR_EVERY(queue, node) \
    for ((node) = (queue)->head; (node) != NULL; (node) = (node)->flink)

/** @brief Iterate over every enclosing entry pointer in a singly-linked queue */
#define CFE_PSP_SQ_FOR_EVERY_ENTRY(queue, entry, type, member)           \
    for ((entry) = CFE_PSP_SQ_CONTAINER_OF((queue)->head, type, member); \
         (entry) != NULL;                                                \
         (entry) = CFE_PSP_SQ_CONTAINER_OF((entry)->member.flink, type, member))

/** @brief Iterate over a singly-linked queue safely allowing removal of @p node */
#define CFE_PSP_SQ_FOR_EVERY_SAFE(queue, node, tmp)                               \
    for ((node) = (queue)->head, (tmp) = ((node) != NULL) ? (node)->flink : NULL; \
         (node) != NULL;                                                          \
         (node) = (tmp), (tmp) = ((node) != NULL) ? (node)->flink : NULL)

/** @brief Iterate over enclosing entries safely allowing removal of @p entry */
#define CFE_PSP_SQ_FOR_EVERY_ENTRY_SAFE(queue, entry, tmp, type, member)                                      \
    for ((entry) = CFE_PSP_SQ_CONTAINER_OF((queue)->head, type, member),                                      \
        (tmp)    = ((entry) != NULL) ? CFE_PSP_SQ_CONTAINER_OF((entry)->member.flink, type, member) : NULL;   \
         (entry) != NULL;                                                                                     \
         (entry) = (tmp),                                                                                     \
        (tmp)    = ((tmp) != NULL) ? CFE_PSP_SQ_CONTAINER_OF((tmp)->member.flink, type, member) : NULL)

/** @brief Iterate over every node pointer in a doubly-linked queue */
#define CFE_PSP_DQ_FOR_EVERY(queue, node) \
    for ((node) = (queue)->head; (node) != NULL; (node) = (node)->flink)

/** @brief Iterate over every enclosing entry pointer in a doubly-linked queue */
#define CFE_PSP_DQ_FOR_EVERY_ENTRY(queue, entry, type, member)           \
    for ((entry) = CFE_PSP_DQ_CONTAINER_OF((queue)->head, type, member); \
         (entry) != NULL;                                                \
         (entry) = CFE_PSP_DQ_CONTAINER_OF((entry)->member.flink, type, member))

/** @brief Iterate over a doubly-linked queue safely allowing removal of @p node */
#define CFE_PSP_DQ_FOR_EVERY_SAFE(queue, node, tmp)                               \
    for ((node) = (queue)->head, (tmp) = ((node) != NULL) ? (node)->flink : NULL; \
         (node) != NULL;                                                          \
         (node) = (tmp), (tmp) = ((node) != NULL) ? (node)->flink : NULL)

/** @brief Iterate over enclosing entries safely allowing removal of @p entry */
#define CFE_PSP_DQ_FOR_EVERY_ENTRY_SAFE(queue, entry, tmp, type, member)                                      \
    for ((entry) = CFE_PSP_DQ_CONTAINER_OF((queue)->head, type, member),                                      \
        (tmp)    = ((entry) != NULL) ? CFE_PSP_DQ_CONTAINER_OF((entry)->member.flink, type, member) : NULL;   \
         (entry) != NULL;                                                                                     \
         (entry) = (tmp),                                                                                     \
        (tmp)    = ((tmp) != NULL) ? CFE_PSP_DQ_CONTAINER_OF((tmp)->member.flink, type, member) : NULL)

/******************************************************************************
 FUNCTION PROTOTYPES
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initializes a singly-linked queue to empty state
 *
 * @param[out] queue Target singly-linked queue (no-op if NULL)
 */
void CFE_PSP_SQ_Init(CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initializes a doubly-linked queue to empty state
 *
 * @param[out] queue Target doubly-linked queue (no-op if NULL)
 */
void CFE_PSP_DQ_Init(CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Moves all nodes from @p src to @p dst, leaving @p src empty
 *
 * @param[in, out] src Source singly-linked queue
 * @param[out]     dst Destination singly-linked queue
 */
void CFE_PSP_SQ_Move(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Moves all nodes from @p src to @p dst, leaving @p src empty
 *
 * @param[in, out] src Source doubly-linked queue
 * @param[out]     dst Destination doubly-linked queue
 */
void CFE_PSP_DQ_Move(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node at the head of a singly-linked queue
 *
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target singly-linked queue
 */
void CFE_PSP_SQ_AddFirst(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node at the head of a doubly-linked queue
 *
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target doubly-linked queue
 */
void CFE_PSP_DQ_AddFirst(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node at the tail of a singly-linked queue
 *
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target singly-linked queue
 */
void CFE_PSP_SQ_AddLast(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node at the tail of a doubly-linked queue
 *
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target doubly-linked queue
 */
void CFE_PSP_DQ_AddLast(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node immediately before @p next in a doubly-linked queue
 *
 * If @p queue is empty or @p next is NULL or equal to the head, @p node is
 * inserted at the head.
 *
 * @param[in, out] next  Reference node already in @p queue (or NULL)
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target doubly-linked queue
 */
void CFE_PSP_DQ_AddBefore(CFE_PSP_DQ_Entry_t *next, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node immediately after @p prev in a singly-linked queue
 *
 * If @p queue is empty or @p prev is NULL or equal to the tail, @p node is
 * appended to the tail.
 *
 * @param[in, out] prev  Reference node already in @p queue (or NULL)
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target singly-linked queue
 */
void CFE_PSP_SQ_AddAfter(CFE_PSP_SQ_Entry_t *prev, CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node immediately after @p prev in a doubly-linked queue
 *
 * If @p queue is empty or @p prev is NULL or equal to the tail, @p node is
 * appended to the tail.
 *
 * @param[in, out] prev  Reference node already in @p queue (or NULL)
 * @param[in, out] node  Node to insert
 * @param[in, out] queue Target doubly-linked queue
 */
void CFE_PSP_DQ_AddAfter(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes @p node from a singly-linked queue if present
 *
 * Safely ignores NULL pointers and stops scanning immediately once the node
 * is removed.
 *
 * @param[in, out] node  Node to remove
 * @param[in, out] queue Target singly-linked queue
 */
void CFE_PSP_SQ_Rem(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes @p node from a doubly-linked queue
 *
 * Safely ignores NULL pointers or an empty queue and clears both link pointers
 * on @p node upon removal.
 *
 * @param[in, out] node  Node belonging to @p queue
 * @param[in, out] queue Target doubly-linked queue
 */
void CFE_PSP_DQ_Rem(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the node immediately after @p node in a singly-linked queue
 *
 * @param[in, out] node  Predecessor node
 * @param[in, out] queue Target singly-linked queue
 *
 * @return Pointer to the removed node, or NULL if none exists or arguments are NULL
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemAfter(CFE_PSP_SQ_Entry_t *node, CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the node immediately after @p node in a doubly-linked queue
 *
 * @param[in, out] node  Predecessor node
 * @param[in, out] queue Target doubly-linked queue
 *
 * @return Pointer to the removed node, or NULL if none exists or arguments are NULL
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemAfter(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the tail node of a singly-linked queue
 *
 * @param[in, out] queue Target singly-linked queue
 *
 * @return Pointer to the removed tail node, or NULL if @p queue is NULL or empty
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemLast(CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the tail node of a doubly-linked queue
 *
 * @param[in, out] queue Target doubly-linked queue
 *
 * @return Pointer to the removed tail node, or NULL if @p queue is NULL or empty
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemLast(CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the head node of a singly-linked queue
 *
 * @param[in, out] queue Target singly-linked queue
 *
 * @return Pointer to the removed head node, or NULL if @p queue is NULL or empty
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_RemFirst(CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes and returns the head node of a doubly-linked queue
 *
 * @param[in, out] queue Target doubly-linked queue
 *
 * @return Pointer to the removed head node, or NULL if @p queue is NULL or empty
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_RemFirst(CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Appends all nodes from @p src to the tail of @p dst, leaving @p src empty
 *
 * @param[in, out] src Source singly-linked queue
 * @param[in, out] dst Destination singly-linked queue
 */
void CFE_PSP_SQ_Cat(CFE_PSP_SQ_Queue_t *src, CFE_PSP_SQ_Queue_t *dst);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Appends all nodes from @p src to the tail of @p dst, leaving @p src empty
 *
 * @param[in, out] src Source doubly-linked queue
 * @param[in, out] dst Destination doubly-linked queue
 */
void CFE_PSP_DQ_Cat(CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Splits @p src at @p node, moving [@p node .. tail] into @p dst
 *
 * @param[in, out] node Split point node within @p src
 * @param[in, out] src  Source doubly-linked queue
 * @param[out]     dst  Destination doubly-linked queue
 */
void CFE_PSP_DQ_Split(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *src, CFE_PSP_DQ_Queue_t *dst);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns true if @p queue is NULL or contains no nodes
 *
 * @param[in] queue Target singly-linked queue
 *
 * @return true if empty or NULL, false otherwise
 */
bool CFE_PSP_SQ_Empty(const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns true if @p queue is NULL or contains no nodes
 *
 * @param[in] queue Target doubly-linked queue
 *
 * @return true if empty or NULL, false otherwise
 */
bool CFE_PSP_DQ_Empty(const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the next node after @p node
 *
 * @param[in] node Reference node
 *
 * @return Next node pointer, or NULL if @p node is NULL or at tail
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Next(const CFE_PSP_SQ_Entry_t *node);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the next node after @p node
 *
 * @param[in] node Reference node
 *
 * @return Next node pointer, or NULL if @p node is NULL or at tail
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Next(const CFE_PSP_DQ_Entry_t *node);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the previous node before @p node
 *
 * @param[in] node Reference node
 *
 * @return Previous node pointer, or NULL if @p node is NULL or at head
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Prev(const CFE_PSP_DQ_Entry_t *node);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the head node of @p queue without removing it
 *
 * @param[in] queue Target singly-linked queue
 *
 * @return Head node pointer, or NULL if @p queue is NULL or empty
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Peek(const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the head node of @p queue without removing it
 *
 * @param[in] queue Target doubly-linked queue
 *
 * @return Head node pointer, or NULL if @p queue is NULL or empty
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Peek(const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the tail node of @p queue without removing it
 *
 * @param[in] queue Target singly-linked queue
 *
 * @return Tail node pointer, or NULL if @p queue is NULL or empty
 */
CFE_PSP_SQ_Entry_t *CFE_PSP_SQ_Tail(const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns the tail node of @p queue without removing it
 *
 * @param[in] queue Target doubly-linked queue
 *
 * @return Tail node pointer, or NULL if @p queue is NULL or empty
 */
CFE_PSP_DQ_Entry_t *CFE_PSP_DQ_Tail(const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Tests in O(1) whether a properly cleared node appears queued in @p queue
 *
 * @param[in] node  Node to test
 * @param[in] queue Target singly-linked queue
 *
 * @return true if @p node appears queued in @p queue, false otherwise
 */
bool CFE_PSP_SQ_InQueue(const CFE_PSP_SQ_Entry_t *node, const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Tests in O(1) whether a properly cleared node appears queued in @p queue
 *
 * @param[in] node  Node to test
 * @param[in] queue Target doubly-linked queue
 *
 * @return true if @p node appears queued in @p queue, false otherwise
 */
bool CFE_PSP_DQ_InQueue(const CFE_PSP_DQ_Entry_t *node, const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns true if @p queue contains exactly one node
 *
 * @param[in] queue Target singly-linked queue
 *
 * @return true if singular, false otherwise
 */
bool CFE_PSP_SQ_IsSingular(const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Returns true if @p queue contains exactly one node
 *
 * @param[in] queue Target doubly-linked queue
 *
 * @return true if singular, false otherwise
 */
bool CFE_PSP_DQ_IsSingular(const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Counts the number of nodes in a singly-linked queue
 *
 * @param[in] queue Target singly-linked queue
 *
 * @return Number of nodes in @p queue, or 0 if @p queue is NULL or empty
 */
size_t CFE_PSP_SQ_Count(const CFE_PSP_SQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Counts the number of nodes in a doubly-linked queue
 *
 * @param[in] queue Target doubly-linked queue
 *
 * @return Number of nodes in @p queue, or 0 if @p queue is NULL or empty
 */
size_t CFE_PSP_DQ_Count(const CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p node at the head of a non-empty doubly-linked queue (zero checks)
 *
 * @note Preconditions: @p node != NULL, @p queue != NULL, and @p queue->head != NULL.
 *
 * @param[in, out] node  Node to insert at head
 * @param[in, out] queue Non-empty doubly-linked queue
 */
void CFE_PSP_DQ_AddFirstNonEmpty(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Removes the head node from a doubly-linked queue with >= 2 nodes (zero checks)
 *
 * @note Preconditions: @p node != NULL, @p queue != NULL, @p node == @p queue->head,
 * and @p node->flink != NULL. Use CFE_PSP_DQ_RemFirst() if the queue may have < 2 nodes.
 *
 * @param[in, out] node  Head node to remove
 * @param[in, out] queue Doubly-linked queue containing at least two nodes
 */
void CFE_PSP_DQ_RemHead(CFE_PSP_DQ_Entry_t *node, CFE_PSP_DQ_Queue_t *queue);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Unlinks an interior node from a doubly-linked queue (zero checks)
 *
 * @note Preconditions: @p node != NULL, @p node->blink != NULL, and @p node->flink != NULL.
 *
 * @param[in] node Interior node to unlink
 */
void CFE_PSP_DQ_RemMid(CFE_PSP_DQ_Entry_t *node);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Inserts @p mid between two adjacent interior nodes @p prev and @p next (zero checks)
 *
 * @note Preconditions: @p prev, @p mid, and @p next are non-NULL and @p prev->flink == @p next.
 *
 * @param[in, out] prev Existing predecessor node
 * @param[in, out] mid  New node to insert
 * @param[in, out] next Existing successor node
 */
void CFE_PSP_DQ_InsertMid(CFE_PSP_DQ_Entry_t *prev, CFE_PSP_DQ_Entry_t *mid, CFE_PSP_DQ_Entry_t *next);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_QUEUE_API_H */
