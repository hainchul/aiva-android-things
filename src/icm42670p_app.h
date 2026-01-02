#pragma once

#include <zephyr/device.h>

#ifdef __cplusplus
extern "C" {
#endif

struct icm42670p_sample {
	double accel_m_s2[3]; /* x,y,z */
	double gyro_rad_s[3]; /* x,y,z */
	double temp_c;
};

/**
 * @brief Initialize ICM42670P device (checks DT + readiness).
 *
 * @return 0 on success, negative errno otherwise.
 */
int icm42670p_app_init(void);

/**
 * @brief Read one sample from the sensor (fetch + channel_get).
 *
 * @param out Sample output (must be non-NULL).
 * @return 0 on success, negative errno otherwise.
 */
int icm42670p_app_read(struct icm42670p_sample *out);

#ifdef __cplusplus
}
#endif

