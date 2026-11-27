/*
 * scheduler_on.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Win
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0u
#define TICK_MS         10u     /* chu kỳ ngắt timer (ms) */

void     SCH_Init(void);
void     SCH_Update(void);          /* gọi trong ISR của timer */
void     SCH_Dispatch_Tasks(void);  /* gọi trong while(1) của main() */
/* DELAY, PERIOD tính bằng tick; PERIOD = 0 -> tác vụ chạy một lần */
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);  /* 1 = đã xóa, 0 = không tìm thấy */

#endif /* INC_SCHEDULER_H_ */
