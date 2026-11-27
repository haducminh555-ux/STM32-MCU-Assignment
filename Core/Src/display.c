#include "display.h"
#include "lcd.h"
#include "dht20.h"
#include "global.h"
#include <stdio.h>
void display_task(void) {
    static const char *colors[] = {"RED", "GREEN", "YELLOW", "OFF"};
    char line1[32], line2[32];
    if (mode == MODE_DHT20) {
        if (dht20_has_error()) {
            snprintf(line1, sizeof line1, "DHT20: LOI DOC");
            snprintf(line2, sizeof line2, "DANG THU LAI...");
        } else if (!dht20_has_data()) {
            snprintf(line1, sizeof line1, "DHT20: DANG DOC");
            snprintf(line2, sizeof line2, "B1: VE TU DONG");
        } else {
            // Dung so nguyen de khong can bat printf float trong CubeIDE.
            float temp = dht20_get_temperature();
            int t = (int)((temp < 0 ? -temp : temp) * 10.0f + 0.5f);
            int h = (int)(dht20_get_humidity() * 10.0f + 0.5f);
            snprintf(line1, sizeof line1, "Nhiet:%s%d.%d C", temp < 0 ? "-" : "", t/10, t%10);
            snprintf(line2, sizeof line2, "Do am:%d.%d %%", h/10, h%10);
        }
    } else if (mode == MODE_AUTO) {
        snprintf(line1, sizeof line1, "CHINH %-6s%3ds", colors[roadState[0]], roadCounter[0]);
        snprintf(line2, sizeof line2, "PHU   %-6s%3ds", colors[roadState[1]], roadCounter[1]);
    } else if (mode == MODE_PHASE) {
        snprintf(line1, sizeof line1, "M D1 %-6s", colors[roadState[0]]);
        snprintf(line2, sizeof line2, "M D2 %-6s B2>", colors[roadState[1]]);
    } else {
        const char *name = mode == MODE_SET_RED ? "RED" :
                           mode == MODE_SET_YELLOW ? "YELLOW" : "GREEN";
        snprintf(line1, sizeof line1, "SET %-6s %2ds", name, tempValue);
        snprintf(line2, sizeof line2, "%s", settingSaved ? "SAVED  B1:NEXT" : "B2:+ B4:- B3:SAVE");
    }
    LCD_SetLines(line1, line2);
    LCD_Task();
}
