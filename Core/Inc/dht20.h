#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"
#include <stdint.h>

// Địa chỉ I2C 7-bit mặc định của DHT20 là 0x38
#define DHT20_I2C_ADDR  (0x38 << 1)

// Khởi tạo DHT20 (gọi 1 lần trong main())
void dht20_init(I2C_HandleTypeDef *hi2c);

// Task 100 ms; cho chuyen doi 100 ms, bat dau phep do moi sau 2 giay.
void dht20_task_run(void);

// Các hàm lấy giá trị mới nhất để module khác (LCD/FSM) sử dụng
float dht20_get_temperature(void);
float dht20_get_humidity(void);

// Bat/tat khi vao/roi mode 6. Khong giao tiep I2C khi tat.
void dht20_set_enabled(int enabled);
int dht20_has_data(void);
int dht20_has_error(void);
#endif /* INC_DHT20_H_ */
