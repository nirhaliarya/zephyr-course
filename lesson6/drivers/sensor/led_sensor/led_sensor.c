#define DT_DRV_COMPAT custom_led_sensor

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>
#include "led_sensor.h"

LOG_MODULE_REGISTER(led_sensor, CONFIG_SENSOR_LOG_LEVEL);

struct led_sensor_config {
    struct gpio_dt_spec led;
};

struct led_sensor_data {
    int state;
    bool invert;
};

static int led_sensor_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
    const struct led_sensor_config *cfg = dev->config;
    struct led_sensor_data *data = dev->data;

    ARG_UNUSED(chan);

    data->state = 1;
    int pin_val = data->invert ? 0 : 1;
    return gpio_pin_set_dt(&cfg->led, pin_val);
}

static int led_sensor_channel_get(const struct device *dev, enum sensor_channel chan,
                                  struct sensor_value *val)
{
    const struct led_sensor_config *cfg = dev->config;
    struct led_sensor_data *data = dev->data;

    ARG_UNUSED(chan);

    if (val != NULL) {
        val->val1 = data->state;
        val->val2 = 0;
    }

    data->state = 0;
    int pin_val = data->invert ? 1 : 0;
    return gpio_pin_set_dt(&cfg->led, pin_val);
}

int led_sensor_set_invert(const struct device *dev, bool invert)
{
    if (dev == NULL) {
        return -EINVAL;
    }

    struct led_sensor_data *data = dev->data;
    data->invert = invert;
    LOG_INF("LED sensor invert set to %s", invert ? "true" : "false");
    return 0;
}

static int led_sensor_init(const struct device *dev)
{
    const struct led_sensor_config *cfg = dev->config;
    struct led_sensor_data *data = dev->data;

    data->state = 0;
    data->invert = false;

    if (!gpio_is_ready_dt(&cfg->led)) {
        LOG_ERR("LED GPIO device not ready");
        return -ENODEV;
    }

    return gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
}

static DEVICE_API(sensor, led_sensor_api) = {
    .sample_fetch = led_sensor_sample_fetch,
    .channel_get = led_sensor_channel_get,
};

#define LED_SENSOR_INIT(inst)                                                \
    static struct led_sensor_data led_sensor_data_##inst;                    \
    static const struct led_sensor_config led_sensor_cfg_##inst = {          \
        .led = GPIO_DT_SPEC_INST_GET(inst, led_gpios),                       \
    };                                                                       \
    SENSOR_DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL,                \
                                 &led_sensor_data_##inst,                    \
                                 &led_sensor_cfg_##inst,                     \
                                 POST_KERNEL,                                \
                                 CONFIG_SENSOR_INIT_PRIORITY,                \
                                 &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_INIT)
