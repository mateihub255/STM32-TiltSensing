/*
 * tilt.h
 *
 *  Created on: Dec 17, 2026
 *      Author: matei
 */

#ifndef INC_TILT_H_
#define INC_TILT_H_

#include "stm32l4xx_hal.h"

#define RAD_TO_DEG (57.29577f)

typedef struct Tilt {
	float pitch;
	float roll;
	float filter_coeff;
	uint8_t initialized; /* variable for calculating around the first read instead of starting from 0*/
} tilt_t;

void Tilt_Init (tilt_t *tilt_data, float filter_coeff);

void Calculate_Tilt (tilt_t *tilt_data, float Ax, float Ay, float Az, float Gx, float Gy, float dt);

#endif /* INC_TILT_H_ */
