#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <TFT_eSPI.h>
#include "Constants.h"
#include "Types.h"

// Forward declaration
class GameLogic;

/**
 * @class Graficos
 * @brief Gestiona todo el renderizado en la pantalla TFT
 * 
 * Responsabilidades:
 * - Inicializar la pantalla TFT
 * - Renderizar el menú
 * - Renderizar el juego
 * - Renderizar la pantalla de fin de juego
 * - Dibujar elementos del juego (jugador, asteroides, enemigos, balas, power-ups)
 */
class Graficos {
private:
  TFT_eSPI tft;  // Objeto de pantalla TFT
  
  // Métodos privados para dibujar elementos
  void drawPlayer(const Player& p);
  void drawAsteroids(const Asteroid* asteroids);
  void drawEnemies(const Enemy* enemies);
  void drawBullets(const Bullet* bullets);
  void drawEnemyBullets(const Bullet* ebullets);
  void drawPowerups(const PowerUp* powerups);
  void drawHUD(int score, int lives);
  void drawGameScene();

public:
  /**
   * @brief Constructor de la clase Graficos
   */
  Graficos();
  
  /**
   * @brief Inicializa la pantalla TFT
   */
  void init();
  
  /**
   * @brief Renderiza la pantalla según el estado del juego
   * @param game Referencia a la lógica del juego
   */
  void render(const GameLogic& game);
  
  /**
   * @brief Dibuja la pantalla del menú principal
   */
  void drawMenu();
  
  /**
   * @brief Dibuja la pantalla de fin de juego
   * @param score Puntuación final del jugador
   */
  void drawGameOver(int score);
};

#endif // GRAFICOS_H