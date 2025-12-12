#ifndef CONSTANTS_H
#define CONSTANTS_H

// ============================================
// CONFIGURACIÓN BLE
// ============================================
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_RX_UUID "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_TX_UUID "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// ============================================
// CONFIGURACIÓN PANTALLA TFT
// ============================================
#define SCREEN_WIDTH  480
#define SCREEN_HEIGHT 320

// ============================================
// LÍMITES DE ENTIDADES
// ============================================
#define MAX_ASTEROIDS      10
#define MAX_ENEMIES        5
#define MAX_BULLETS        20
#define MAX_ENEMY_BULLETS  15
#define MAX_POWERUPS       2

// ============================================
// COLORES TFT
// ============================================
#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_BLUE    0x001F
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_YELLOW  0xFFE0
#define COLOR_ORANGE  0xFD20
#define COLOR_CYAN    0x07FF
#define COLOR_GRAY    0x8410

#endif // CONSTANTS_H