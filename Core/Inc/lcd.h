#ifndef LCD_H
#define LCD_H
#include "main.h"
#define LCD_ADDRESS_7BIT 0x21u
/* PCF8574: P0=RS P1=RW P2=E P3=BL P4..P7=D4..D7. */
void LCD_Init(I2C_HandleTypeDef *bus);
void LCD_SetLines(const char *line1, const char *line2);
void LCD_Task(void); /* 10 ms; khoi tao va cap nhat tung ky tu */
extern volatile uint32_t lcd_error_count;
#endif
