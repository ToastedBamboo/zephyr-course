#ifndef LED_SENSOR_H
#define LED_SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include <zephyr/drivers/sensor.h>

#define LED_SENSOR_CHAN_STATE SENSOR_CHAN_PRIV_START

void led_sensor_set_hold_ms(const struct device *dev, uint16_t hold_ms);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // LED_SENSOR_H
