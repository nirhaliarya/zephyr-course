#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>
#include "led_sensor.h"

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(led_sensor0));
    struct sensor_value val;
    bool inverted = false;
    int cycle = 0;

    if (!device_is_ready(dev)) {
        printk("LED sensor device not ready\n");
        return -1;
    }

    printk("Extended LED Sensor Driver started\n");

    while (1) {
        if (cycle > 0 && (cycle % 3 == 0)) {
            inverted = !inverted;
            led_sensor_set_invert(dev, inverted);
            printk("Custom API -> invert = %s\n", inverted ? "true" : "false");
        }

        sensor_sample_fetch(dev);
        printk("sample_fetch (invert=%d)\n", inverted);
        k_msleep(1000);

        sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
        printk("channel_get  (prev state=%d, invert=%d)\n", val.val1, inverted);
        k_msleep(1000);

        cycle++;
    }

    return 0;
}
