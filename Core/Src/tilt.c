/*
 * tilt.c
 *
 *  Created on: Dec 17, 2026
 *      Author: matei
 */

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

}
