#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <led_sensor/led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct device *led = DEVICE_DT_GET(DT_ALIAS(app_led));

int main(void)
{
	if (!device_is_ready(led)) {
		LOG_ERR("LED sensor failed to initialize");
		return -ENODEV;
	}

	led_sensor_set_hold_ms(led, 1000);

	struct sensor_value sample;

	for (;;) {
		int ret = sensor_sample_fetch(led);
		if (ret < 0) {
			LOG_ERR("Sample fetch failed (%d)", ret);
			return ret;
		}

		k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

		ret = sensor_channel_get(led, LED_SENSOR_CHAN_STATE, &sample);
		if (ret < 0) {
			LOG_ERR("Channel get failed (%d)", ret);
			return ret;
		}

		LOG_INF("Fetched LED state: %d", sample.val1);
		k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
	}
}
