/*
 * tilt.c
 *
 *  Created on: Dec 17, 2026
 *      Author: matei
 */

#include <math.h>
#include <stddef.h>
#include "tilt.h"


void Tilt_Init (tilt_t *tilt_data, float filter_coeff) {
	if (tilt_data == NULL) {
		return;
	}
	if (filter_coeff > 1) {
		filter_coeff = 1;
	} else if (filter_coeff < 0) {
		filter_coeff = 0;
	}

	tilt_data->pitch = 0.0;
	tilt_data->roll = 0.0;
	tilt_data->filter_coeff = filter_coeff;
	tilt_data->initialized = 0;
}

void Calculate_Tilt (tilt_t *tilt_data, float Ax, float Ay, float Az, float Gx, float Gy, float dt) {
	if (tilt_data == NULL) {
		return;
	}

	/* Accelerometer angles in degrees */
	float pitch_acc = atan2f(-Ax, sqrtf(Ay * Ay + Az * Az)) * RAD_TO_DEG;
	float roll_acc  = atan2f(Ay, Az) * RAD_TO_DEG;

	if (tilt_data->initialized == 0) {
		tilt_data->pitch = pitch_acc;
		tilt_data->roll = roll_acc;
		tilt_data->initialized = 1;
		return;
	}
	if (dt <= 0.0) {
		return;
	}
	/*
	 * roll is calculated around the X (longitudinal) axis
	 * pitch is calculated around the Y (transverse) axis
	 * */
	tilt_data->pitch = tilt_data->filter_coeff * (tilt_data->pitch + Gy * dt)
	                     + (1.0f - tilt_data->filter_coeff) * pitch_acc;
	tilt_data->roll  = tilt_data->filter_coeff * (tilt_data->roll  + Gx * dt)
	                     + (1.0f - tilt_data->filter_coeff) * roll_acc;
}



