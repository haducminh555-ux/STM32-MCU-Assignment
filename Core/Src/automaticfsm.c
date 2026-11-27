/*
 * automaticfsm.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Win
 */

/*
 * automaticfsm.c
 *
 * MODE 1: Den giao thong tu dong
 *
 * Trang thai den:
 * 0 = Do
 * 1 = Xanh
 * 2 = Vang
 *
 * Duong 0: Duong chinh
 * Duong 1: Duong phu
 */

#include "automaticfsm.h"
#include "global.h"
#include "button.h"
#include "scheduler.h"
#include "traffic_light.h"


// Lay thoi gian cua mau den theo duong va trang thai
static int getTime(int road, int state)
{
    // DUONG CHINH
    if (road == 0)
    {
        if (state == 0) return redTime;
        if (state == 1) return greenTime;
        if (state == 2) return yellowTime;
    }

    // DUONG PHU
    if (road == 1)
    {
        // Den do duong phu
        if (state == 0)
        {
            return greenTime + yellowTime;
        }

        // Den xanh duong phu
        if (state == 1)
        {
            return redTime - yellowTime;
        }

        // Den vang duong phu
        if (state == 2)
        {
            return yellowTime;
        }
    }

    return 0;
}


// ID cua task 1 giay trong scheduler (NO_TASK_ID = chua co task)
static uint32_t autoTaskID = NO_TASK_ID;

// Khoi dong che do tu dong
void startNormal(void)
{
    // Dam bao khong tao trung task
    stopNormal();

    // DUONG CHINH: bat den do
    roadState[0] = 0;
    roadCounter[0] = getTime(0, roadState[0]);

    // DUONG PHU: bat den xanh
    roadState[1] = 1;
    roadCounter[1] = getTime(1, roadState[1]);

    // Xuat trang thai den ra GPIO
    traffic_apply(roadState[0], roadState[1]);

    // display_task doc roadCounter[] de hien thi hai dong LCD.

    // Tao task chay moi 1 giay (1000 ms), lan dau chay sau 1 giay
    autoTaskID = SCH_Add_Task(fsm_automatic_run, MS_TO_TICKS(1000), MS_TO_TICKS(1000));
    if (autoTaskID == NO_TASK_ID)
    {
        roadState[0] = roadState[1] = LIGHT_RED;
        traffic_apply(LIGHT_RED, LIGHT_RED);
        Error_Handler();
    }
}


// Dung che do tu dong: xoa task 1 giay khoi scheduler
void stopNormal(void)
{
    if (autoTaskID != NO_TASK_ID)
    {
        SCH_Delete_Task(autoTaskID);
        autoTaskID = NO_TASK_ID;
    }
}


// Cap nhat trang thai cua mot duong
static void runRoad(int road)
{
    // BUOC 1: Giam thoi gian con lai
    roadCounter[road]--;

    // BUOC 2: Neu het thoi gian thi chuyen mau
    if (roadCounter[road] <= 0)
    {
        // Chuyen sang trang thai tiep theo
        roadState[road]++;

        // Sau mau vang thi quay lai mau do
        if (roadState[road] > 2)
        {
            roadState[road] = 0;
        }

        // Nap thoi gian cho mau moi
        roadCounter[road] = getTime(road, roadState[road]);


        // Chua xuat GPIO o day. Cap nhat ca hai FSM truoc,
        // sau do traffic_apply() dat tuyen do truoc tuyen xanh.
    }
}


// TASK scheduler (chu ky 1 giay): cap nhat hai FSM va bo dem LCD
void fsm_automatic_run(void)
{
    if (mode != MODE_AUTO) return;
    // Cap nhat thoi gian va trang thai cua hai duong
    runRoad(0);
    runRoad(1);
    traffic_apply(roadState[0], roadState[1]);

    // display_task doc roadCounter[] de hien thi hai dong LCD.
}
