/* main.c — Dé Électronique Intelligent
 * Quentin Jallais · Arduino Nano · 2025 */

#include "imu.h"
#include "dice.h"
#include "display.h"
#include <Arduino.h>

#define LOOP_PERIOD_MS 20   /* 50 Hz */

void setup(void)
{
    Serial.begin(115200);
    display_init();
    imu_init();
    Serial.println("[INIT] Dé prêt.");
}

void loop(void)
{
    ImuData_t data;

    if (imu_read(&data)) {
        uint8_t result = dice_update(&data);
        display_show(result);

        /* Debug série */
        Serial.print("[DICE] val=");
        Serial.print(result);
        Serial.print("  |  mag=");
        Serial.println(imu_magnitude(&data), 2);
    } else {
        Serial.println("[ERR] Lecture IMU échouée");
    }

    delay(LOOP_PERIOD_MS);
}
