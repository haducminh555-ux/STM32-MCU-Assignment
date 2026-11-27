#include "lcd.h"
#include <string.h>
static I2C_HandleTypeDef *lcdBus;
static char desired[32], shown[32];
static unsigned initStep, position;
static uint32_t nextAttempt;
volatile uint32_t lcd_error_count = 0;
static int writeNibble(uint8_t nibble, uint8_t rs) {
    uint8_t base = (nibble & 0xF0u) | 0x08u | rs;
    uint8_t bytes[3] = {base, base | 0x04u, base};
    return HAL_I2C_Master_Transmit(lcdBus, LCD_ADDRESS_7BIT << 1,
                                  bytes, 3, 2) == HAL_OK;
}
static int writeByte(uint8_t value, uint8_t rs) {
    return writeNibble(value, rs) && writeNibble(value << 4, rs);
}
void LCD_Init(I2C_HandleTypeDef *bus) {
    lcdBus = bus;
    memset(desired, ' ', sizeof desired);
    memset(shown, 0, sizeof shown);
    initStep = position = 0;
    nextAttempt = HAL_GetTick() + 50;
}
void LCD_SetLines(const char *line1, const char *line2) {
    const char *lines[2] = {line1, line2};
    for (int row = 0; row < 2; ++row) {
        unsigned len = (unsigned)strlen(lines[row]);
        for (unsigned col = 0; col < 16; ++col)
            desired[row * 16 + col] = col < len ? lines[row][col] : ' ';
    }
}
void LCD_Task(void) {
    int ok = 1;
    if ((int32_t)(HAL_GetTick() - nextAttempt) < 0) return;
    if (initStep < 8) {
        /* Moi buoc cach nhau >=10 ms, khong dung HAL_Delay. */
        static const uint8_t commands[4] = {0x28, 0x08, 0x01, 0x06};
        if (initStep < 3) ok = writeNibble(0x30, 0);
        else if (initStep == 3) ok = writeNibble(0x20, 0);
        else ok = writeByte(commands[initStep - 4], 0);
        if (ok) ++initStep;
    } else if (initStep == 8) {
        ok = writeByte(0x0C, 0); /* display on, cursor off */
        if (ok) ++initStep;
    } else {
        /* Chi gui ky tu thay doi; khong xoa man hinh moi lan cap nhat. */
        for (unsigned n = 0; n < 32; ++n) {
            unsigned i = position;
            position = (position + 1) % 32;
            if (desired[i] == shown[i]) continue;
            uint8_t addr = i < 16 ? i : 0x40 + i - 16;
            ok = writeByte(0x80 | addr, 0) && writeByte((uint8_t)desired[i], 1);
            if (ok) shown[i] = desired[i];
            break;
        }
    }
    if (!ok) {
        ++lcd_error_count;
        initStep = 0;
        memset(shown, 0, sizeof shown);
        nextAttempt = HAL_GetTick() + 1000; /* LCD loi: den van tiep tuc chay */
    } else nextAttempt = HAL_GetTick() + 10;
}
