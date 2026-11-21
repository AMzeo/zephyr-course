
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

#define SENSOR_NODE DT_NODELABEL(our_driver0)

static const struct device *sensor_dev =
    DEVICE_DT_GET(SENSOR_NODE);

/* sensor fetch */
static int cmd_sensor_fetch(const struct shell *sh,
                            size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    int ret = sensor_sample_fetch(sensor_dev);

    if (ret != 0) {
        shell_error(sh, "Sensor fetch failed: %d", ret);
        return ret;
    }

    shell_print(sh, "Sensor sample fetched successfully");
    return 0;
}

/* sensor read */
static int cmd_sensor_read(const struct shell *sh,
                           size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    struct sensor_value val = {0};

    int ret = sensor_channel_get(sensor_dev,
                                 SENSOR_CHAN_AMBIENT_TEMP,
                                 &val);

    if (ret != 0) {
        shell_error(sh, "Sensor read failed: %d", ret);
        return ret;
    }

    shell_print(sh, "Ambient temperature: %d.%06d",
                val.val1, val.val2);

    return 0;
}

/* sensor info */
static int cmd_sensor_info(const struct shell *sh,
                           size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(sh, "Device name: %s", sensor_dev->name);
    shell_print(sh, "Device ready: %s",
                device_is_ready(sensor_dev) ? "Yes" : "No");

    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sensor_subcommands,
    SHELL_CMD_ARG(fetch, NULL, "Fetch a sensor sample",
                  cmd_sensor_fetch, 1, 0),
    SHELL_CMD_ARG(read, NULL, "Read ambient temperature",
                  cmd_sensor_read, 1, 0),
    SHELL_CMD_ARG(info, NULL, "Display sensor device information",
                  cmd_sensor_info, 1, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sensor_subcommands,
                   "Sensor commands", NULL);
