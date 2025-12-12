#ifndef TYPES_H
#define TYPES_H

#include "Constants.h"

// ============================================
// MÁQUINA DE ESTADOS DEL JUEGO
// ============================================
enum GameState {
  STATE_MENU,
  STATE_RUNNING,
  STATE_PAUSED,
  STATE_GAME_OVER
};

// ============================================
// ESTRUCTURAS DE OBJETOS DEL JUEGO
// ============================================

/**
 * @struct Player
 * @brief Datos del jugador
 */
struct Player {
  float x, y;                    // Posición en pantalla
  float vx, vy;                  // Velocidad
  int lives;                     // Vidas restantes
  int score;                     // Puntuación
  bool invincible;               // ¿Está invulnerable?
  unsigned long invincibleTime;  // Tiempo de invulnerabilidad
  unsigned long shootCooldown;   // Cooldown del disparo
  bool autoShoot;                // ¿Disparo automático?
};

/**
 * @struct Asteroid
 * @brief Datos de un asteroide
 */
struct Asteroid {
  float x, y;      // Posición en pantalla
  float vx, vy;    // Velocidad
  int size;        // Tamaño (1-3)
  bool active;     // ¿Activo en el juego?
};

/**
 * @struct Enemy
 * @brief Datos de un enemigo
 */
struct Enemy {
  float x, y;                   // Posición en pantalla
  float vx, vy;                 // Velocidad
  int health;                   // Puntos de vida
  unsigned long shootCooldown;  // Cooldown del disparo
  bool active;                  // ¿Activo en el juego?
};

/**
 * @struct Bullet
 * @brief Datos de una bala (del jugador o enemigo)
 */
struct Bullet {
  float x, y;      // Posición en pantalla
  float vx, vy;    // Velocidad
  bool active;     // ¿Activa en el juego?
  bool fromPlayer; // ¿Es del jugador o enemigo?
};

/**
 * @struct PowerUp
 * @brief Datos de un power-up
 */
struct PowerUp {
  float x, y;              // Posición en pantalla
  unsigned long lifetime;  // Tiempo de vida (milisegundos)
  bool active;             // ¿Activo en el juego?
};

#endif // TYPES_H