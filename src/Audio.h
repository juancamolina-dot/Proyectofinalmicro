#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

class Audio {
private:
    int pin;  // Pin del buzzer (variable, no constante)

public:
    Audio(int pinBuzzer = 25);  // Constructor con pin por defecto
    void init();
    void playShoot();
    void playCollision();
    void playGameOver();
    void playPowerUp();
};

#endif