/* Giu cach viet tu file manualfsm.c ban gui: switch(mode),
 * getValueOfMode(), increaseTemp(), fsm_mode_run(), fsm_manual_run().
 * MODE 1: tu dong; 2/3/4: chinh DO/VANG/XANH; 5: chuyen pha bang tay; 6: DHT20.
 * B1: MODE; B2: INCREASE / NEXT; B3: SAVE; B4: du phong, chua gan chuc nang.
 */
#include "manualfsm.h"
#include "global.h"
#include "button.h"
#include "automaticfsm.h"
#include "phasefsm.h"
#include "dht20.h"
#include "traffic_light.h"

static int getValueOfMode(void)
{
    switch (mode)
    {
        case MODE_SET_RED:    return redTime;
        case MODE_SET_YELLOW: return yellowTime;
        case MODE_SET_GREEN:  return greenTime;
        default:             return 0;
    }
}
static void decreaseTemp(void){
	int min = 1;
    int max = 99;

    if (mode == MODE_SET_RED) min = yellowTime + 1;
    if (mode == MODE_SET_YELLOW) max = redTime - 1;

    tempValue--;
    if (tempValue < min) tempValue = max;
    settingSaved = 0;
}
static void increaseTemp(void)
{
    int min = 1;
    int max = 99;

    if (mode == MODE_SET_RED) min = yellowTime + 1;
    if (mode == MODE_SET_YELLOW) max = redTime - 1;

    tempValue++;
    if (tempValue > max) tempValue = min;
    settingSaved = 0;
}

static void clearButtons(void)
{
    for (int i = 0; i < 4; i++) buttonFlag[i] = 0;
}

void fsm_mode_run(void)
{
    // B4 chua su dung. B1 la nut duyet ca sau mode theo so do.
	if (mode < MODE_SET_RED || mode > MODE_SET_GREEN) buttonFlag[3] = 0;
    if (buttonFlag[0] == 0)
    {
        if (mode == MODE_AUTO || mode == MODE_DHT20)
        {
            buttonFlag[1] = 0;
            buttonFlag[2] = 0;
        }
        return;
    }

    // B1 uu tien hon B2/B3; khong mang su kien sang mode moi.
    clearButtons();

    dht20_set_enabled(0);
    stopNormal();
    mode++;
    if (mode > MODE_DHT20) mode = MODE_AUTO;
    roadCounter[0] = roadCounter[1] = 0;

    if (mode == MODE_AUTO)
    {
        // DHT20 -> AUTO: khoi dong chu ky moi voi du thoi gian.
        startNormal();
        return;
    }

    if (mode == MODE_DHT20)
    {
        dht20_set_enabled(1);
        // Mode doc cam bien doc lap: khong dang ky task tu dong.
        roadState[0] = roadState[1] = LIGHT_OFF;
        traffic_apply(LIGHT_OFF, LIGHT_OFF);
        return;
    }

    if (mode == MODE_PHASE)
    {
        startPhase();
        return;
    }

    // Mode 2,3,4: hai tuyen DO lien tuc, khong nhay cung mau xanh.
    roadState[0] = roadState[1] = LIGHT_RED;
    traffic_apply(LIGHT_RED, LIGHT_RED);
    tempValue = getValueOfMode();
    settingSaved = 0;
    // LCD se tu doc mode/tempValue trong display_task().
}

void fsm_manual_run(void)
{
    if (mode < MODE_SET_RED || mode > MODE_SET_GREEN) return;

    if (buttonFlag[1] == 1)
    {
        buttonFlag[1] = 0;
        increaseTemp();
    }

    if (buttonFlag[3] == 1){
    	buttonFlag[3] = 0;
    	decreaseTemp();
    }

    if (buttonFlag[2] == 1)
    {
        int min = 1;
        int max = 99;
        buttonFlag[2] = 0;
        if (mode == MODE_SET_RED) min = yellowTime + 1;
        if (mode == MODE_SET_YELLOW) max = redTime - 1;
        if (tempValue < min || tempValue > max) return;

        switch (mode)
        {
            case MODE_SET_RED:    redTime = tempValue;    break;
            case MODE_SET_YELLOW: yellowTime = tempValue; break;
            case MODE_SET_GREEN:  greenTime = tempValue;  break;
        }
        settingSaved = 1;
    }
}
