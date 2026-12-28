#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

static const struct device *const led_dev = DEVICE_DT_GET(DT_NODELABEL(led_sensor0));

static int cmd_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(led_dev)) {
        shell_error(sh, "Device %s is not ready", led_dev->name);
        return -ENODEV;
    }

    int ret = sensor_sample_fetch(led_dev);
    if (ret != 0) {
        shell_error(sh, "sensor_sample_fetch failed: %d", ret);
        return ret;
    }

    shell_print(sh, "fetch: LED turned ON");
    return 0;
}

static int cmd_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(led_dev)) {
        shell_error(sh, "Device %s is not ready", led_dev->name);
        return -ENODEV;
    }

    struct sensor_value val = {0};
    int ret = sensor_channel_get(led_dev, SENSOR_CHAN_ALL, &val);
    if (ret != 0) {
        shell_error(sh, "sensor_channel_get failed: %d", ret);
        return ret;
    }

    shell_print(sh, "read: val1=%d, val2=%d (LED turned OFF)", val.val1, val.val2);
    return 0;
}

static int cmd_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(sh, "Device name: %s", led_dev->name);
    shell_print(sh, "Ready: %s", device_is_ready(led_dev) ? "yes" : "no");
    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensorroot,
    SHELL_CMD(fetch, NULL, "Call sensor_sample_fetch() (turns LED ON)", cmd_sensor_fetch),
    SHELL_CMD(read, NULL, "Call sensor_channel_get() and print result (turns LED OFF)", cmd_sensor_read),
    SHELL_CMD(info, NULL, "Print device name and ready state", cmd_sensor_info),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensorroot, &sub_sensorroot, "LED sensor driver commands", NULL);

int main(void)
{
    return 0;
}
