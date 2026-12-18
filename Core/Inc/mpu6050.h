/*
 * mpu6050.h
 *
 *  Created on: Dec 16, 2026
 *      Author: matei
 */
#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#define MPU6050_MOCK_DATA_MODE

#include "stm32l4xx_hal.h"

typedef enum Status {
	MPU6050_OK 		= 0,
	MPU6050_ERR_I2C = 1,
	MPU6050_ERR_ID	= 2,
	MPU6050_ERR_PARAM = 3,
} MPU6050_status_t;

typedef struct ReadData {
	float accel_x;
	float accel_y;
	float accel_z;
	float gyro_x;
	float gyro_y;
	float gyro_z;
	float offset_gyro_x;
	float offset_gyro_y;
	float offset_gyro_z;
} MPU6050_read_data_t;

typedef struct MPU6050Data {
	I2C_HandleTypeDef *hi2c;
	uint8_t i2c_addr;
	float accel_scale;
	float gyro_scale;
} MPU6050_sensor_data_t;

MPU6050_status_t MPU6050_Init (MPU6050_sensor_data_t *sensor_data);

MPU6050_status_t MPU6050_Get_Accel (MPU6050_sensor_data_t *sensor_data, MPU6050_read_data_t *read_data);

MPU6050_status_t MPU6050_Get_Gyro (MPU6050_sensor_data_t *sensor_data, MPU6050_read_data_t *read_data);

MPU6050_status_t MPU6050_Calibrate (MPU6050_sensor_data_t *sensor_data,
								MPU6050_read_data_t *read_data, uint16_t num_samples);

#endif /* INC_MPU6050_H_ */
