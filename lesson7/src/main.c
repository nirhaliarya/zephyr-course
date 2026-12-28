#include <stdlib.h>
#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>
#include "led_sensor.h"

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

    shell_print(sh, "fetch: called sensor_sample_fetch()");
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

    shell_print(sh, "read: val1=%d, val2=%d", val.val1, val.val2);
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

static int cmd_sensor_set(const struct shell *sh, size_t argc, char **argv)
{
    if (argc != 2) {
        shell_error(sh, "Usage: sensorroot set <0|1>");
        return -EINVAL;
    }

    char *endptr = NULL;
    errno = 0;
    long val = strtol(argv[1], &endptr, 10);

    if (errno != 0 || endptr == argv[1] || *endptr != '\0') {
        shell_error(sh, "Invalid argument '%s'. Expected 0 or 1.", argv[1]);
        return -EINVAL;
    }

    if (val < 0 || val > 1) {
        shell_error(sh, "Value %ld out of range. Expected 0 (normal) or 1 (inverted).", val);
        return -ERANGE;
    }

    int ret = led_sensor_set_invert(led_dev, val == 1);
    if (ret != 0) {
        shell_error(sh, "Failed to set invert: %d", ret);
        return ret;
    }

    shell_print(sh, "invert set to %ld", val);
    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensorroot,
    SHELL_CMD(fetch, NULL, "Call sensor_sample_fetch()", cmd_sensor_fetch),
    SHELL_CMD(read, NULL, "Call sensor_channel_get() and print result", cmd_sensor_read),
    SHELL_CMD(info, NULL, "Print device name and ready state", cmd_sensor_info),
    SHELL_CMD_ARG(set, NULL, "Set invert mode: <0|1>", cmd_sensor_set, 2, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensorroot, &sub_sensorroot, "LED sensor driver commands", NULL);

int main(void)
{
    return 0;
}
