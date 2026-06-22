/* imu.c — Implémentation driver MPU-6050
 * Bug corrigé : délai de synchronisation après wake-up I2C (voir note) */

#include "imu.h"
#include <Wire.h>    /* Arduino Wire pour AVR I2C */
#include <math.h>

/* ── Écriture registre ────────────────────────────────────── */
static void write_reg(uint8_t reg, uint8_t val)
{
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

/* ── Initialisation ───────────────────────────────────────── */
void imu_init(void)
{
    Wire.begin();
    Wire.setClock(400000);   /* I2C Fast Mode 400 kHz */

    /* Sortie du mode sleep */
    write_reg(REG_PWR_MGMT_1, 0x00);

    /*
     * BUG CORRIGÉ — Sans ce délai, la première lecture renvoyait
     * 0x00 sur tous les registres accel/gyro.
     * Cause : le MPU-6050 nécessite ≥ 30 ms après wake-up avant
     * que les registres de données soient stables (datasheet §4.28).
     */
    delay(50);

    write_reg(REG_SMPLRT_DIV, 0x07);   /* Sample Rate = 1 kHz / 8 = 125 Hz */
    write_reg(REG_CONFIG,      0x06);   /* DLPF 5 Hz — filtre vibrations */
}

/* ── Lecture 6 axes ───────────────────────────────────────── */
uint8_t imu_read(ImuData_t *out)
{
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(REG_ACCEL_XOUT_H);
    if (Wire.endTransmission(false) != 0) return 0;   /* erreur bus */

    Wire.requestFrom(MPU6050_ADDR, (uint8_t)14, (uint8_t)true);
    if (Wire.available() < 14) return 0;

    out->ax = (int16_t)(Wire.read() << 8 | Wire.read());
    out->ay = (int16_t)(Wire.read() << 8 | Wire.read());
    out->az = (int16_t)(Wire.read() << 8 | Wire.read());
    Wire.read(); Wire.read();   /* température — ignorée */
    out->gx = (int16_t)(Wire.read() << 8 | Wire.read());
    out->gy = (int16_t)(Wire.read() << 8 | Wire.read());
    out->gz = (int16_t)(Wire.read() << 8 | Wire.read());

    return 1;
}

/* ── Magnitude vecteur accél (en g) ──────────────────────── */
float imu_magnitude(const ImuData_t *d)
{
    float x = d->ax / 16384.0f;
    float y = d->ay / 16384.0f;
    float z = d->az / 16384.0f;
    return sqrtf(x*x + y*y + z*z);
}
