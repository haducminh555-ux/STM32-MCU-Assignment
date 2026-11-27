/* Bang tay: KHONG dem nguoc. Khong nhan B2 thi giu nguyen pha.
 * Chu trinh: DO-XANH -> DO-VANG -> XANH-DO -> VANG-DO -> DO-XANH.
 * B1 do fsm_mode_run() xu ly, B4 du phong; chi file nay dung B2 o mode 5.
 */
#include "phasefsm.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"

// Xuat mau cua hai duong theo trang thai pha hien tai.
static void showPhase(void)
{
    switch (phaseState)
    {
        case PHASE_RED_GREEN:
            roadState[0] = LIGHT_RED;
            roadState[1] = LIGHT_GREEN;
            break;

        case PHASE_RED_YELLOW:
            roadState[0] = LIGHT_RED;
            roadState[1] = LIGHT_YELLOW;
            break;

        case PHASE_GREEN_RED:
            roadState[0] = LIGHT_GREEN;
            roadState[1] = LIGHT_RED;
            break;

        case PHASE_YELLOW_RED:
            roadState[0] = LIGHT_YELLOW;
            roadState[1] = LIGHT_RED;
            break;

        default:
            roadState[0] = LIGHT_RED;
            roadState[1] = LIGHT_RED;
            break;
    }

    traffic_apply(roadState[0], roadState[1]);
}

void startPhase(void)
{
    // Task tu dong da duoc fsm_mode_run() dung truoc khi vao day.
    roadCounter[0] = 0;
    roadCounter[1] = 0;
    phaseState = PHASE_RED_GREEN;
    showPhase();
}

void fsm_phase_run(void)
{
    if (mode != MODE_PHASE) return;

    // B3 khong co chuc nang trong mode chuyen pha.
    buttonFlag[2] = 0;
    if (buttonFlag[1] == 0) return;
    buttonFlag[1] = 0;

    switch (phaseState)
    {
        case PHASE_RED_GREEN:
            phaseState = PHASE_RED_YELLOW;
            break;

        case PHASE_RED_YELLOW:
            phaseState = PHASE_GREEN_RED;
            break;

        case PHASE_GREEN_RED:
            phaseState = PHASE_YELLOW_RED;
            break;

        case PHASE_YELLOW_RED:
            phaseState = PHASE_RED_GREEN;
            break;

        default:
            phaseState = PHASE_RED_GREEN;
            break;
    }

    showPhase();
}
