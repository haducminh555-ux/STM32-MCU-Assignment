/* Hai bit A/B: OFF=00, YELLOW=01, GREEN=10, RED=11. */
#include "main.h"
#include "global.h"
#include "traffic_light.h"
static void setLight(int road, int color) {
    uint16_t a = road == ROAD_MAIN ? GPIO_PIN_3 : GPIO_PIN_4;
    uint16_t b = road == ROAD_MAIN ? GPIO_PIN_5 : GPIO_PIN_10;
    /* Ghi ca hai bit trong mot lan BSRR, tranh mau trung gian. */
    uint32_t bits = 0;
    if (color == LIGHT_RED || color == LIGHT_GREEN) bits |= a;
    if (color == LIGHT_RED || color == LIGHT_YELLOW) bits |= b;
    GPIOB->BSRR = bits | ((uint32_t)((a | b) & ~bits) << 16);
}
void traffic_apply(int mainColor, int sideColor) {
    /* Cho phep tat ca hai tuyen trong mode cam bien doc lap. */
    if (mainColor == LIGHT_OFF && sideColor == LIGHT_OFF) {
        GPIOB->BSRR = (uint32_t)(GPIO_PIN_3 | GPIO_PIN_5 |
                                  GPIO_PIN_4 | GPIO_PIN_10) << 16;
        return;
    }
    /* Chi chap nhan hai do hoac mot do + mot xanh/vang. */
    if (mainColor < LIGHT_RED || mainColor > LIGHT_YELLOW ||
        sideColor < LIGHT_RED || sideColor > LIGHT_YELLOW ||
        (mainColor != LIGHT_RED && sideColor != LIGHT_RED)) {
        mainColor = sideColor = LIGHT_RED;
    }
    /* Dat tuyen can do TRUOC khi cho tuyen con lai xanh/vang. */
    if (mainColor == LIGHT_RED) setLight(ROAD_MAIN, LIGHT_RED);
    if (sideColor == LIGHT_RED) setLight(ROAD_SIDE, LIGHT_RED);
    if (mainColor != LIGHT_RED) setLight(ROAD_MAIN, mainColor);
    if (sideColor != LIGHT_RED) setLight(ROAD_SIDE, sideColor);
}
