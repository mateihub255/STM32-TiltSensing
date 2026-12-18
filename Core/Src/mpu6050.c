/*
 * mpu6050.c
 *
 *  Created on: Dec 16, 2026
 *      Author: matei
 */
#include "mpu6050.h"
#include "mpu6050_regs.h"

MPU6050_status_t MPU6050_Init (MPU6050_sensor_data_t *sensor_data) {
	if (sensor_data == NULL || sensor_data->hi2c == NULL) {
		return MPU6050_ERR_PARAM;
	}

	sensor_data->i2c_addr = MPU6050_I2C_ADDR_AD0;
	sensor_data->accel_scale = MPU6050_ACCEL_SENSITIVITY;
	sensor_data->gyro_scale = MPU6050_GYRO_SENSITIVITY;

	uint8_t check = 0;

	#ifndef MPU6050_MOCK_DATA_MODE
	if (HAL_I2C_Mem_Read(sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_WHO_AM_I, 1, &check, 1, 1000) != HAL_OK){
		return MPU6050_ERR_I2C;
	}
	#else
	check = 0x68;
	#endif
	if (check == 0x68) {

		#ifndef MPU6050_MOCK_DATA_MODE

		uint8_t data = 0x00; // write 0 to pwr_mgmt_1 for internal 8 MHz clock,
		if (HAL_I2C_Mem_Write(
				sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_PWR_MGMT_1, 1, &data, 1, 1000
				) != HAL_OK) {
			return MPU6050_ERR_I2C;
		}

		data = 0x07;
		if (HAL_I2C_Mem_Write(
				sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_SMPLRT_DIV, 1, &data, 1, 1000
				) != HAL_OK) {
			return MPU6050_ERR_I2C;
		}

		data = 0x00;
		if (HAL_I2C_Mem_Write(
				sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_CONFIG, 1, &data, 1, 1000
				) != HAL_OK) {
			return MPU6050_ERR_I2C;
		}

		data = 0x00;
		if (HAL_I2C_Mem_Write(
				sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_GYRO_CONFIG, 1, &data, 1, 1000
				) != HAL_OK) {
			return MPU6050_ERR_I2C;
		}

		data = 0x00;
		if (HAL_I2C_Mem_Write(
				sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_ACCEL_CONFIG, 1, &data, 1, 1000
				) != HAL_OK) {
			return MPU6050_ERR_I2C;
		}

		return MPU6050_OK;
		#else

		return MPU6050_OK;

		#endif
	}
	return MPU6050_ERR_ID;
}

MPU6050_status_t MPU6050_Get_Accel (MPU6050_sensor_data_t *sensor_data, MPU6050_read_data_t *read_data) {
	if (sensor_data == NULL || read_data == NULL || sensor_data->hi2c == NULL || sensor_data->accel_scale == 0) {
		return MPU6050_ERR_PARAM;
	}
	int16_t raw_data[3];

	#ifndef MPU6050_MOCK_DATA_MODE

	uint8_t temp_data_buffer[6];
	if (HAL_I2C_Mem_Read(
			sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_ACCEL_XOUT_HIGH, 1, temp_data_buffer, 6, 1000
			) != HAL_OK){
		return MPU6050_ERR_I2C;
	}

	#else

	uint8_t temp_data_buffer[6] = {0x40, 0x00, 0x13, 0x37, 0xCA, 0xFE};

 	#endif

	raw_data[0] = (int16_t)((temp_data_buffer[0] << 8) | temp_data_buffer[1]);
	raw_data[1] = (int16_t)((temp_data_buffer[2] << 8) | temp_data_buffer[3]);
	raw_data[2] = (int16_t)((temp_data_buffer[4] << 8) | temp_data_buffer[5]);

	read_data->accel_x = (float)(raw_data[0] / sensor_data->accel_scale);
	read_data->accel_y = (float)(raw_data[1] / sensor_data->accel_scale);
	read_data->accel_z = (float)(raw_data[2] / sensor_data->accel_scale);

	return MPU6050_OK;
}

MPU6050_status_t MPU6050_Get_Gyro (MPU6050_sensor_data_t *sensor_data, MPU6050_read_data_t *read_data) {
	if (sensor_data == NULL || read_data == NULL || sensor_data->hi2c == NULL || sensor_data->gyro_scale == 0) {
		return MPU6050_ERR_PARAM;
	}

	int16_t raw_data[3];

	#ifndef MPU6050_MOCK_DATA_MODE

	uint8_t temp_data_buffer[6];
	if (HAL_I2C_Mem_Read(
			sensor_data->hi2c, sensor_data->i2c_addr, MPU6050_GYRO_XOUT_HIGH, 1, temp_data_buffer, 6, 1000
			) != HAL_OK) {
		return MPU6050_ERR_I2C;
	}

	#else

	uint8_t temp_data_buffer[6] = {0xDE, 0xAD, 0xC0, 0xDE, 0x00, 0x83};

	#endif

	raw_data[0] = (int16_t)((temp_data_buffer[0] << 8) | temp_data_buffer[1]);
	raw_data[1] = (int16_t)((temp_data_buffer[2] << 8) | temp_data_buffer[3]);
	raw_data[2] = (int16_t)((temp_data_buffer[4] << 8) | temp_data_buffer[5]);

	read_data->gyro_x = (float)(raw_data[0] / sensor_data->gyro_scale) - read_data->offset_gyro_x;
	read_data->gyro_y = (float)(raw_data[1] / sensor_data->gyro_scale) - read_data->offset_gyro_y;
	read_data->gyro_z = (float)(raw_data[2] / sensor_data->gyro_scale) - read_data->offset_gyro_z;

	return MPU6050_OK;
}

MPU6050_status_t MPU6050_Calibrate (MPU6050_sensor_data_t *sensor_data,
								MPU6050_read_data_t *read_data, uint16_t num_samples) {

	if (sensor_data == NULL || read_data == NULL || num_samples == 0) {
		return MPU6050_ERR_PARAM;
	}

	float sum_gyro_x = 0;
	float sum_gyro_y = 0;
	float sum_gyro_z = 0;

	/*in case of multiple calibration calls, reset the offsets*/
	read_data->offset_gyro_x = 0.0;
	read_data->offset_gyro_y = 0.0;
	read_data->offset_gyro_z = 0.0;

	for (int i = 0; i < num_samples; i++) {
		if (MPU6050_Get_Gyro(sensor_data, read_data) != MPU6050_OK) {
			return MPU6050_ERR_PARAM;
		}
		sum_gyro_x += read_data->gyro_x;
		sum_gyro_y += read_data->gyro_y;
		sum_gyro_z += read_data->gyro_z;

		HAL_Delay(10);
	}

	read_data->offset_gyro_x = sum_gyro_x / (float)num_samples;
	read_data->offset_gyro_y = sum_gyro_y / (float)num_samples;
	read_data->offset_gyro_z = sum_gyro_z / (float)num_samples;

	return MPU6050_OK;
}





