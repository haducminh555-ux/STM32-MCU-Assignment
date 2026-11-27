/* Dua tren driver ban gui: giu CRC, giai ma 20-bit va cong thuc doi.
 * Tach cac khoang doi thanh trang thai; khong goi HAL_Delay.
 * HAL I2C van polling ngan (timeout 2 ms), khong phai DMA.
 */
#include "dht20.h"
static I2C_HandleTypeDef *dht20_i2c;
static float current_temp, current_humi;
static int active, valid, error;
static uint32_t next_time, cycle_start;
static unsigned reg_index;
static uint8_t reg_data[3];
static const uint8_t regs[3] = {0x1B, 0x1C, 0x1E};
typedef enum {
    CHECK_STATUS, RESET_SEND, RESET_READ, RESET_WRITE, TRIGGER, READ
} DHT20_State_t;
static DHT20_State_t dht_state;

static uint8_t dht20_calc_crc8(uint8_t *data, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ 0x31;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

void dht20_init(I2C_HandleTypeDef *hi2c) {
    dht20_i2c = hi2c;
    active = valid = error = 0;
    current_temp = current_humi = 0.0f;
}
void dht20_set_enabled(int enabled) {
    active = enabled != 0;
    valid = error = 0;
    dht_state = CHECK_STATUS;
    reg_index = 0;
    next_time = HAL_GetTick() + 100;
}
int dht20_has_data(void) { return valid; }
int dht20_has_error(void) { return error; }
static void retry(void) {
    valid = 0; error = 1;
    dht_state = CHECK_STATUS;
    next_time = HAL_GetTick() + 2000;
}
void dht20_task_run(void) {
    uint8_t cmd[3], status, rx_data[7];
    uint32_t now = HAL_GetTick();
    if (!active || !dht20_i2c || (int32_t)(now-next_time) < 0) return;
    next_time = now + 100;
    switch (dht_state) {
    case CHECK_STATUS:
        if (HAL_I2C_Master_Receive(dht20_i2c,DHT20_I2C_ADDR,&status,1,2) != HAL_OK) { retry(); break; }
        if (status & 0x80) { retry(); break; }
        if ((status & 0x18) == 0x18) dht_state = TRIGGER;
        else { reg_index = 0; dht_state = RESET_SEND; }
        break;
    case RESET_SEND:
        cmd[0]=regs[reg_index]; cmd[1]=0; cmd[2]=0;
        if (HAL_I2C_Master_Transmit(dht20_i2c,DHT20_I2C_ADDR,cmd,3,2) != HAL_OK) { retry(); break; }
        dht_state=RESET_READ;
        break;
    case RESET_READ:
        if (HAL_I2C_Master_Receive(dht20_i2c,DHT20_I2C_ADDR,reg_data,3,2) != HAL_OK) { retry(); break; }
        dht_state=RESET_WRITE;
        break;
    case RESET_WRITE:
        cmd[0]=0xB0 | regs[reg_index]; cmd[1]=reg_data[1]; cmd[2]=reg_data[2];
        if (HAL_I2C_Master_Transmit(dht20_i2c,DHT20_I2C_ADDR,cmd,3,2) != HAL_OK) { retry(); break; }
        if (++reg_index < 3) dht_state=RESET_SEND;
        else dht_state=CHECK_STATUS;
        break;
    case TRIGGER:
        cmd[0]=0xAC; cmd[1]=0x33; cmd[2]=0x00;
        if (HAL_I2C_Master_Transmit(dht20_i2c,DHT20_I2C_ADDR,cmd,3,2) != HAL_OK) { retry(); break; }
        cycle_start=now;
        dht_state=READ;
        break;
    case READ:
        if (HAL_I2C_Master_Receive(dht20_i2c,DHT20_I2C_ADDR,rx_data,7,2) != HAL_OK) { retry(); break; }
        if ((rx_data[0] & 0x80) || dht20_calc_crc8(rx_data,6) != rx_data[6]) { retry(); break; }
                uint32_t raw_humi = ((uint32_t)rx_data[1] << 12) |
                                    ((uint32_t)rx_data[2] << 4)  |
                                    ((uint32_t)rx_data[3] >> 4);
                current_humi = ((float)raw_humi / 1048576.0f) * 100.0f;

                uint32_t raw_temp = (((uint32_t)rx_data[3] & 0x0F) << 16) |
                                    ((uint32_t)rx_data[4] << 8)  |
                                    ((uint32_t)rx_data[5]);
                current_temp = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;

        valid=1; error=0;
        dht_state=TRIGGER;
        next_time=cycle_start+2000;
        break;
    }
}
float dht20_get_temperature(void) { return current_temp; }
float dht20_get_humidity(void) { return current_humi; }
