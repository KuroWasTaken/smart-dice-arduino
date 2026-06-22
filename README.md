# 🎲 Dé Électronique Intelligent — Arduino Nano + IMU

> C bare-metal · I2C · MPU-6050 · Arduino IDE  
> Projet académique — 2025

## Description

Dé électronique basé sur un Arduino Nano et un IMU MPU-6050. Le firmware détecte l'agitation et affiche un résultat aléatoire pondéré par les données accéléromètre. Développé en C bare-metal avec tests unitaires par module.
## Points techniques notables

- **Firmware bare-metal** en C sur Arduino Nano (pas de bibliothèques haut niveau)
- **Communication I2C** avec le MPU-6050 pour acquisition accéléromètre en temps réel
- **Bug corrigé** : problème de synchronisation I2C avec le MPU-6050, identifié et résolu par analyse du timing des trames

## Validation

- ✅ Tests unitaires par module avant intégration
- ✅ Validation acquisition I2C (oscilloscope)
- ✅ Correction bug synchronisation MPU-6050

## Stack technique

- **MCU** : Arduino Nano (ATmega328P)
- **Capteur** : MPU-6050 (accéléromètre/gyroscope) via I2C
- **Langage** : C bare-metal
- **IDE** : Arduino IDE
