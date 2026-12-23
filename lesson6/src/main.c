#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(led_sensor0));
    struct sensor_value val;

    if (!device_is_ready(dev)) {
        printk("LED sensor device not ready\n");
        return -1;
    }

    printk("LED Sensor Driver started\n");

    while (1) {
        /* Turns LED ON */
        sensor_sample_fetch(dev);
        printk("sample_fetch -> LED ON\n");
        k_msleep(1000);

        /* Turns LED OFF */
        sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
        printk("channel_get  -> LED OFF (prev state=%d)\n", val.val1);
        k_msleep(1000);
    }

    return 0;
}
