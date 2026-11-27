/* scheduler_o1.c
 * Cooperative scheduler: delta-linked-list, Update O(1).
 * Nodes come from a static pool (no malloc/free on STM32).
 * Delay = ticks after the preceding task; only the head is updated in ISR.
 */
#include "scheduler.h"
#include "sch_port.h"
#include <stddef.h>

typedef struct sTask {
    void (*pTask)(void);
    volatile uint32_t Delay;       /* shared with timer ISR */
    uint32_t Period;
    volatile uint8_t RunMe;        /* meaningful for list head */
    uint32_t TaskID;
    struct sTask *next;
} sTask;

static sTask SCH_pool[SCH_MAX_TASKS];
static sTask * volatile SCH_head = NULL;
static sTask *SCH_free = NULL;
static uint8_t SCH_count = 0;
static uint32_t newTaskID = 0;

static uint32_t Get_New_Task_ID(void) {
    if (++newTaskID == NO_TASK_ID) ++newTaskID;
    return newTaskID;
}

void SCH_Init(void) {
    uint32_t lock = SCH_Lock();
    SCH_head = NULL;
    SCH_count = 0;
    newTaskID = 0;

    /* Link available nodes into a free list. */
    SCH_free = &SCH_pool[0];
    for (uint8_t i = 0; i < SCH_MAX_TASKS - 1; ++i)
        SCH_pool[i].next = &SCH_pool[i + 1];
    SCH_pool[SCH_MAX_TASKS - 1].next = NULL;
    SCH_Unlock(lock);
}

/* Timer ISR: constant time, independent of task count. */
void SCH_Update(void) {
    if (SCH_head == NULL) return;
    if (SCH_head->Delay > 0) --SCH_head->Delay;
    if (SCH_head->Delay == 0) SCH_head->RunMe = 1;
}

/* O(N) to find its sorted place, O(1) to link the node. */
static uint32_t Insert(void (*pF)(void), uint32_t delay,
                       uint32_t period, uint32_t id) {
    uint32_t lock = SCH_Lock();
    if (SCH_count >= SCH_MAX_TASKS || SCH_free == NULL) {
        SCH_Unlock(lock);
        return NO_TASK_ID;
    }

    sTask *t = SCH_free;
    SCH_free = t->next;
    t->pTask = pF;
    t->Period = period;
    t->TaskID = id;
    t->RunMe = 0;

    sTask *prev = NULL;
    sTask *curr = SCH_head;
    uint32_t remaining = delay;

    /* <= keeps FIFO order for tasks scheduled at the same tick. */
    while (curr != NULL && curr->Delay <= remaining) {
        remaining -= curr->Delay;
        prev = curr;
        curr = curr->next;
    }

    t->Delay = remaining;
    t->next = curr;
    if (curr != NULL) curr->Delay -= t->Delay;

    if (prev == NULL) {
        SCH_head = t;
        t->RunMe = (t->Delay == 0);
    } else {
        prev->next = t;
    }

    ++SCH_count;
    SCH_Unlock(lock);
    return id;
}

uint32_t SCH_Add_Task(void (*pFunction)(void),
                      uint32_t DELAY, uint32_t PERIOD) {
    if (pFunction == NULL) return NO_TASK_ID;

    uint32_t lock = SCH_Lock();
    uint32_t id = Get_New_Task_ID();
    SCH_Unlock(lock);
    return Insert(pFunction, DELAY, PERIOD, id);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) return 0;

    uint32_t lock = SCH_Lock();
    sTask *prev = NULL;
    sTask *curr = SCH_head;

    while (curr != NULL && curr->TaskID != taskID) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        SCH_Unlock(lock);
        return 0;
    }

    /* Give the removed delay back to its successor. */
    if (curr->next != NULL) {
        curr->next->Delay += curr->Delay;
        if (prev == NULL)
            curr->next->RunMe = (curr->next->Delay == 0);
    }

    if (prev == NULL) SCH_head = curr->next;
    else prev->next = curr->next;

    /* Return the node to the preallocated free list. */
    curr->next = SCH_free;
    SCH_free = curr;
    --SCH_count;
    SCH_Unlock(lock);
    return 1;
}

void SCH_Dispatch_Tasks(void) {
    while (1) {
        uint32_t lock = SCH_Lock();
        if (SCH_head == NULL || SCH_head->RunMe == 0) {
            SCH_Unlock(lock);
            return;
        }
        /* Save fields because the task can delete itself or change modes. */
        void (*function)(void) = SCH_head->pTask;
        uint32_t id = SCH_head->TaskID;
        uint32_t period = SCH_head->Period;
        SCH_Unlock(lock);

        function();

        /* Do not reinsert a task if its callback deleted it. */
        if (SCH_Delete_Task(id) && period != 0) {
            /* A released pool node is always available here, provided
             * SCH_Add_Task/Delete_Task are not called from an ISR. */
            (void)Insert(function, period, period, id);
        }
    }
}
