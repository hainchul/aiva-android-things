#include "icm42670p_app.h"

#include <errno.h>

#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>

/*
 * Device binding strategy:
 * - Recommended: provide DT alias "icm42670p" in your board overlay.
 *   See boards/*.overlay in this repo.
 */
#if !DT_NODE_HAS_STATUS(DT_ALIAS(icm42670p), okay)
#error "Devicetree alias 'icm42670p' is missing or disabled. Add aliases { icm42670p = &<sensor_node>; };"
#endif

static const struct device *const icm_dev = DEVICE_DT_GET(DT_ALIAS(icm42670p));

int icm42670p_app_init(void)
{
	if (!device_is_ready(icm_dev)) {
		return -ENODEV;
	}

	/*
	 * Most sensor drivers are ready after device_is_ready().
	 * If you need specific attributes (ODR/FSR), set them here with:
	 * sensor_attr_set(icm_dev, SENSOR_CHAN_..., SENSOR_ATTR_..., &val);
	 */
	return 0;
}

static int read_vec3(const struct device *dev, enum sensor_channel chan, double out[3])
{
	struct sensor_value v[3];
	int ret = sensor_channel_get(dev, chan, v);
	if (ret) {
		return ret;
	}

	out[0] = sensor_value_to_double(&v[0]);
	out[1] = sensor_value_to_double(&v[1]);
	out[2] = sensor_value_to_double(&v[2]);
	return 0;
}

int icm42670p_app_read(struct icm42670p_sample *out)
{
	if (out == NULL) {
		return -EINVAL;
	}
	if (!device_is_ready(icm_dev)) {
		return -ENODEV;
	}

	int ret = sensor_sample_fetch(icm_dev);
	if (ret) {
		return ret;
	}

	ret = read_vec3(icm_dev, SENSOR_CHAN_ACCEL_XYZ, out->accel_m_s2);
	if (ret) {
		return ret;
	}

	ret = read_vec3(icm_dev, SENSOR_CHAN_GYRO_XYZ, out->gyro_rad_s);
	if (ret) {
		return ret;
	}

	struct sensor_value t;
	ret = sensor_channel_get(icm_dev, SENSOR_CHAN_DIE_TEMP, &t);
	if (ret) {
		return ret;
	}
	out->temp_c = sensor_value_to_double(&t);

	return 0;
}

