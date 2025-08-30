#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "mpu6050_handler.h"

#define I2C_PORT i2c0
#define I2C_SDA  0   // Pino GPIO4 = SDA (ajuste conforme sua ligação)
#define I2C_SCL  1   // Pino GPIO5 = SCL (ajuste conforme sua ligação)

int main() {
    stdio_init_all();
    sleep_ms(2000); // espera inicial para abrir monitor serial

    printf("Iniciando I2C...\n");

    // Inicializa I2C a 400kHz
    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    printf("Iniciando MPU6050...\n");

    if (!mpu6050_init(I2C_PORT, GYRO_FS_250_DPS, ACCEL_FS_2G)) {
        printf("Falha ao inicializar MPU6050!\n");
        while (1) tight_loop_contents();
    }

    printf("MPU6050 inicializado com sucesso!\n");

    mpu6050_data_t data;

    while (true) {
        if (mpu6050_read_data(&data)) {
            printf("Accel[g]: X=%.2f, Y=%.2f, Z=%.2f | Gyro[°/s]: X=%.2f, Y=%.2f, Z=%.2f | Temp=%.2f°C\n",
                   data.accel_x, data.accel_y, data.accel_z,
                   data.gyro_x, data.gyro_y, data.gyro_z,
                   data.temperature);
        } else {
            printf("Falha na leitura do MPU6050\n");
        }
        sleep_ms(500);
    }

    return 0;
}
