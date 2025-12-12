#include "Audio.h"

// Constructor - IGUAL QUE TU AMIGO
Audio::Audio(int pinBuzzer) : pin(pinBuzzer) {}

// Inicialización
void Audio::init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

// Sonido de disparo
void Audio::playShoot() {
    tone(pin, 1000, 100);
}

// Sonido de colisión
void Audio::playCollision() {
    tone(pin, 200, 200);
}

// Sonido de game over
void Audio::playGameOver() {
    tone(pin, 400, 500);
    delay(100);
    tone(pin, 300, 500);
}

// Sonido de power-up
void Audio::playPowerUp() {
    tone(pin, 1500, 300);
    delay(100);
    tone(pin, 2000, 300);
}