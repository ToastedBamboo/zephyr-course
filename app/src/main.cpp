#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/shell/shell.h>

#include <led_sensor/led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct device *led = DEVICE_DT_GET(DT_ALIAS(app_led));

int main(void)
{
	if (!device_is_ready(led)) {
		LOG_ERR("LED sensor failed to initialize");
		return -ENODEV;
	}

	return 0;
}

static int cmd_fetch(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(led)) {
		shell_error(sh, "Device is not ready");
		return -ENODEV;
	}

	int ret = sensor_sample_fetch(led);
	if (ret < 0) {
		shell_error(sh, "Could not fetch the LED sensor");
	};

	return ret;
}

static int cmd_read(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(led)) {
		shell_error(sh, "Device is not ready");
		return -ENODEV;
	}

	struct sensor_value sample;
	int ret = sensor_channel_get(led, LED_SENSOR_CHAN_STATE, &sample);
	if (ret < 0) {
		shell_error(sh, "Error while reading LED driver state");
		return ret;
	}

	shell_print(sh, "LED state: %d", sample.val1);

	return 0;
}

static int cmd_info(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	bool ready = device_is_ready(led);

	shell_print(sh, "LED device: name=%s, ready=%d", led->name, ready);

	return 0;
}

static int cmd_set(const struct shell *sh, size_t argc, char **argv)
{
	if (argc != 2) {
		shell_error(sh, "Usage: sensor set <hold_ms>");
		return -EINVAL;
	}

	int err = 0;
	long hold_ms = shell_strtol(argv[1], 10, &err);
	if (err != 0 || hold_ms < 0 || hold_ms > UINT16_MAX) {
		shell_error(sh, "Hold time must be an integer from 0 to 65535 ms");
		return -EINVAL;
	}

	if (!device_is_ready(led)) {
		shell_error(sh, "Device is not ready");
		return -ENODEV;
	}

	led_sensor_set_hold_ms(led, (uint16_t)hold_ms);
	shell_print(sh, "LED hold time set to %ld ms", hold_ms);

	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(
	sensor_subcommands, SHELL_CMD(fetch, NULL, "Fetch a sample and turn the LED on", cmd_fetch),
	SHELL_CMD(read, NULL, "Read the sample and turn the LED off", cmd_read),
	SHELL_CMD(info, NULL, "Show sensor name and readiness", cmd_info),
	SHELL_CMD_ARG(set, NULL, "Set the LED hold time in ms", cmd_set, 1, 1),
	SHELL_SUBCMD_SET_END);

SHELL_CMD_REGISTER(sensor, &sensor_subcommands, "LED sensor commands", NULL);
