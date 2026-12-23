#ifndef LED_SENSOR_H_
#define LED_SENSOR_H_

#include <stdbool.h>
#include <zephyr/device.h>

/**
 * @brief Custom extension API to invert LED polarity in dynamic driver data.
 *
 * @param dev Pointer to the led_sensor device instance.
 * @param invert When true, sample_fetch turns LED OFF and channel_get turns it ON.
 * @return 0 on success, -EINVAL if dev is NULL.
 */
int led_sensor_set_invert(const struct device *dev, bool invert);

#endif /* LED_SENSOR_H_ */
