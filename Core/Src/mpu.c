#include "mpu.h"
#include "stm32f3xx_hal.h"
#include "game.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// Costanti
#define DT 0.02f   // intervallo 10ms in secondi
#define GRAVITY 9.81f
#define ACCEL_SENSITIVITY_2G 16384.0f
// MPU6050 indirizzo I2C (7 bit)
#define MPU6050_ADDR        0x68 << 1  // spostato a 8 bit per HAL


// Registri MPU6050
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_REG_ACCEL_ZOUT_H 0x3F
#define MPU6050_REG_ACCEL_ZOUT_L 0x40
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_REG_GYRO_YOUT_H 0x45
#define MPU6050_REG_GYRO_YOUT_L 0x46
#define GYRO_SENSITIVITY_250DPS 131.0f  // per ±250°/s
#define GYRO_READ_TIMEOUT_MS 10U

extern I2C_HandleTypeDef hi2c1;
// Dichiarala da qualche parte nel file, magari in cima:
volatile float debug_signal = 0;
extern UART_HandleTypeDef huart2;


void mpu_init(void){
	uint8_t data;

	// Wake up the MPU6050 (clear sleep bit)
	data = 0;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, MPU6050_PWR_MGMT_1, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);

	// Set accelerometer full-scale range to ±2g (ACCEL_CONFIG = 0x00)
	data = 0x00;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, MPU6050_ACCEL_CONFIG, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
}


int update_player(int posizione_iniziale) {

    static float gyro_filtered = 0.0f;
    const float alpha = 0.2f;
    const float dead_zone = 1.0f; // °/s

    float gyro_y = read_gyro_y(); // velocità angolare in °/s

    // Filtro passa basso
    gyro_filtered = alpha * gyro_y + (1.0f - alpha) * gyro_filtered;

    // Dead zone
    if (fabsf(gyro_filtered) < dead_zone)
        gyro_filtered = 0.0f;

    // Debug
    debug_signal = gyro_filtered;


    // Calcola nuova velocità logica
    //float vel_fin = velocita_iniziale + gyro_filtered * DT * 0.5f; // coefficiente da regolare


    // Limiti
    //const float max_vel = 80.0f;
    //if (vel_fin > max_vel) vel_fin = max_vel;
    //if (vel_fin < -max_vel) vel_fin = -max_vel;

    // Posizione
    float pos_fin_f = posizione_iniziale + gyro_filtered*0.1;
    if (pos_fin_f > LCD_HEIGHT - 1) pos_fin_f = LCD_HEIGHT - 1;
    if (pos_fin_f < 0.0f) pos_fin_f = 0.0f;

    //stato.pos = (int)(pos_fin_f + 0.5f);
    //stato.vel = vel_fin;

    // ✅ Stampa ogni mezzo secondo (debug)
    /*static int call_count = 0;
    call_count++;
    const int print_interval = (int)(0.5f / DT); // esempio: 0.5 / 0.01 = 50

    if (call_count >= print_interval) {
        call_count = 0;

        char msg[128];
        snprintf(msg, sizeof(msg),
                 "gyro_y=%.2f, filtered=%.2f, vel=%.2f, pos_f=%.2f, pos=%d\r\n",
                 gyro_y, gyro_filtered, vel_fin, pos_fin_f, stato.pos);
        //HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
    }*/
    return pos_fin_f;


}


float read_gyro_y(void){
    uint8_t data[2];
    if (HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, MPU6050_REG_GYRO_YOUT_H,
                        I2C_MEMADD_SIZE_8BIT, data, sizeof(data),
                        GYRO_READ_TIMEOUT_MS) != HAL_OK) {
        return 0.0f;
    }

    int16_t raw_gyro_y = (int16_t)(data[0] << 8 | data[1]);
    return (float)raw_gyro_y / GYRO_SENSITIVITY_250DPS;
}

void power_off_mpu(void) {
    uint8_t data = 0x40; // Set sleep bit (bit 6) in PWR_MGMT_1
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, MPU6050_PWR_MGMT_1, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
}
