/*
 * mpu6050_regs.h
 *
 *  Created on: Dec 16, 2026
 *      Author: matei
 */

#ifndef INC_MPU6050_REGS_H_
#define INC_MPU6050_REGS_H_

/* CONFIG register defines ---------------------- */

#define MPU6050_I2C_ADDR_AD0	(0x68U << 1)
#define MPU6050_WHO_AM_I 		(0x75U)
#define MPU6050_PWR_MGMT_1 	 	(0x6BU)
#define MPU6050_SMPLRT_DIV	 	(0x19U)
#define MPU6050_CONFIG 			(0x1AU)
#define MPU6050_GYRO_CONFIG		(0x1BU)
#define MPU6050_ACCEL_CONFIG 	(0x1CU)

/* ACCEL DATA register defines ------------------ */

#define MPU6050_ACCEL_XOUT_HIGH	(0x3BU)
#define MPU6050_ACCEL_XOUT_LOW	(0x3CU)
#define MPU6050_ACCEL_YOUT_HIGH	(0x3DU)
#define MPU6050_ACCEL_YOUT_LOW	(0x3EU)
#define MPU6050_ACCEL_ZOUT_HIGH	(0x3FU)
#define MPU6050_ACCEL_ZOUT_LOW	(0x40U)

/* GYRO DATA register defines ------------------- */

#define MPU6050_GYRO_XOUT_HIGH	(0x43U)
#define MPU6050_GYRO_XOUT_LOW	(0x44U)
#define MPU6050_GYRO_YOUT_HIGH	(0x45U)
#define MPU6050_GYRO_YOUT_LOW	(0x46U)
#define MPU6050_GYRO_ZOUT_HIGH	(0x47U)
#define MPU6050_GYRO_ZOUT_LOW	(0x48U)

/* ACCEL AND GYRO SCALE defines ----------------- */

/* sensitivity per LSB for +/- 2g full scale range is 16384 LSB/g - 4.17 Registers 59 to 64 */
#define MPU6050_ACCEL_SENSITIVITY	(16384.0f)

/* sensitivity per LSB for +/- 250 degs/s full scale range is 131 LSB/degs/s - 4.19 Registers 67 to 72 */
#define MPU6050_GYRO_SENSITIVITY	(131.0f)


#endif /* INC_MPU6050_REGS_H_ */
