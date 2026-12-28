#ifndef LED_SENSOR_H_
#define LED_SENSOR_H_

#include <stdbool.h>
#include <zephyr/device.h>

int led_sensor_set_invert(const struct device *dev, bool invert);

#endif /* LED_SENSOR_H_ */
