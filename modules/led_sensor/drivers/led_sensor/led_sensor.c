#define DT_DRV_COMPAT david_led_sensor

#include <zephyr/drivers/gpio.h>

#include <led_sensor/led_sensor.h>

struct led_sensor_config {
	struct gpio_dt_spec led;
};

struct led_sensor_data {
	int32_t last_state;
	uint16_t hold_ms;
};

static int led_sensor_init(const struct device *dev)
{
	const struct led_sensor_config *cfg = dev->config;

	if (!gpio_is_ready_dt(&cfg->led)) {
		return -ENODEV;
	}

	return gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
}

// Own functions

void led_sensor_set_hold_ms(const struct device *dev, uint16_t hold_ms)
{
	struct led_sensor_data *data = dev->data;

	data->hold_ms = hold_ms;
}

// Sensor API

static int led_sensor_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
	const struct led_sensor_config *cfg = dev->config;
	struct led_sensor_data *data = dev->data;

	if (chan != SENSOR_CHAN_ALL && chan != LED_SENSOR_CHAN_STATE) {
		return -ENOTSUP;
	}

	int ret = gpio_pin_set_dt(&cfg->led, 1);
	if (ret < 0) {
		return ret;
	}

	if (data->hold_ms > 0) {
		k_msleep(data->hold_ms);
	}

	data->last_state = 1;
	return 0;
}

static int led_sensor_channel_get(const struct device *dev, enum sensor_channel chan,
				  struct sensor_value *val)
{
	const struct led_sensor_config *cfg = dev->config;
	struct led_sensor_data *data = dev->data;

	if (chan != SENSOR_CHAN_ALL && chan != LED_SENSOR_CHAN_STATE) {
		return -ENOTSUP;
	}

	int ret = gpio_pin_set_dt(&cfg->led, 0);
	if (ret < 0) {
		return ret;
	}

	val->val1 = data->last_state;
	val->val2 = 0;

	return 0;
}

static DEVICE_API(sensor, led_sensor_api) = {
	.sample_fetch = led_sensor_sample_fetch,
	.channel_get = led_sensor_channel_get,
};

#define LED_SENSOR_DEFINE(inst)                                                                    \
	static struct led_sensor_data led_sensor_data_##inst;                                      \
	static struct led_sensor_config led_sensor_config_##inst = {                               \
		.led = GPIO_DT_SPEC_GET(DT_INST_PHANDLE(inst, led), gpios)};                       \
	SENSOR_DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL, &led_sensor_data_##inst,         \
				     &led_sensor_config_##inst, POST_KERNEL,                       \
				     CONFIG_SENSOR_INIT_PRIORITY, &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_DEFINE)
