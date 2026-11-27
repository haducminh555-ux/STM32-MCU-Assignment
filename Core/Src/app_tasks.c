#include "app_tasks.h"
#include "scheduler.h"
#include "global.h"
#include "automaticfsm.h"
#include "manualfsm.h"
#include "phasefsm.h"
#include "button.h"
#include "display.h"
#include "dht20.h"
#include "main.h"
void App_RegisterTasks(void) {
    startNormal();
    if (SCH_Add_Task(getKeyInput, 1, 1) == NO_TASK_ID) Error_Handler();
    // Thu tu cung deadline: doc nut -> doi mode -> chinh -> chuyen pha -> LCD.
    if (SCH_Add_Task(fsm_mode_run, 1, 1) == NO_TASK_ID) Error_Handler();
    if (SCH_Add_Task(fsm_manual_run, 1, 1) == NO_TASK_ID) Error_Handler();
    if (SCH_Add_Task(fsm_phase_run, 1, 1) == NO_TASK_ID) Error_Handler();
    if (SCH_Add_Task(dht20_task_run, 10, 10) == NO_TASK_ID) Error_Handler();
    if (SCH_Add_Task(display_task, 1, 1) == NO_TASK_ID) Error_Handler();
}
