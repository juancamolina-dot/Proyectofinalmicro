#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <cmath>
#include "Constants.h"
#include "Types.h"

// Forward declaration
class Control;

/**
 * Responsabilidades:
 * - Mantener estado del juego (STATE_MENU, STATE_RUNNING, etc.)
 * - Actualizar posición y estado del jugador
 * - Actualizar posición y estado de asteroides
 * - Actualizar posición y estado de enemigos
 * - Actualizar posición y estado de balas (jugador y enemigos)
 * - Actualizar posición y estado de power-ups
 * - Detectar colisiones
 * - Generar asteroides, enemigos y power-ups
 * - Manejar disparo del jugador
 */
class GameLogic {
private:
  // ============ ESTADO DEL JUEGO ============
  GameState gameState;
  Player player;
  Asteroid asteroids[MAX_ASTEROIDS];
  Enemy enemies[MAX_ENEMIES];
  Bullet bullets[MAX_BULLETS];
  Bullet enemyBullets[MAX_ENEMY_BULLETS];
  PowerUp powerups[MAX_POWERUPS];
  
  // ============ TIMERS ============
  unsigned long lastUpdateTime;
  unsigned long asteroidSpawnTimer;
  unsigned long enemySpawnTimer;
  unsigned long powerupSpawnTimer;
  
  // ============ MÉTODOS PRIVADOS DE ACTUALIZACIÓN ============
  void updatePlayer(const Control& ctrl);
  void updateAsteroids();
  void updateEnemies();
  void updateBullets();
  void updatePowerUps();
  void checkCollisions();
  void playerShoot();
  
  // ============ MÉTODOS PRIVADOS DE SPAWNING ============
  void spawnAsteroid();
  void spawnEnemy();
  void spawnPowerUp();
  
  // ============ MÉTODOS PRIVADOS AUXILIARES ============
  int countActiveAsteroids() const;
  int countActiveEnemies() const;

public:
  /**
   * @brief Constructor de la clase GameLogic
   */
  GameLogic();
  
  /**
   * @brief Inicializa el juego (primera vez)
   */
  void inicializar();
  
  /**
   * @brief Reinicia el juego (desde game over)
   */
  void reiniciar();
  
  /**
   * @brief Actualiza toda la lógica del juego
   * @param ctrl Referencia al control de entrada
   */
  void actualizar(const Control& ctrl);
  
  // ============ GETTERS ============
  
  /**
   * @brief Obtiene el estado actual del juego
   * @return GameState (MENU, RUNNING, GAME_OVER)
   */
  GameState getEstado() const;
  
  /**
   * @brief Obtiene referencia constante al jugador
   * @return const Player&
   */
  const Player& getPlayer() const;
  
  /**
   * @brief Obtiene puntero a array de asteroides
   * @return const Asteroid*
   */
  const Asteroid* getAsteroides() const;
  
  /**
   * @brief Obtiene puntero a array de enemigos
   * @return const Enemy*
   */
  const Enemy* getEnemigos() const;
  
  /**
   * @brief Obtiene puntero a array de balas del jugador
   * @return const Bullet*
   */
  const Bullet* getBalas() const;
  
  /**
   * @brief Obtiene puntero a array de balas enemigas
   * @return const Bullet*
   */
  const Bullet* getBalasEnemigas() const;
  
  /**
   * @brief Obtiene puntero a array de power-ups
   * @return const PowerUp*
   */
  const PowerUp* getPowerups() const;
  
  /**
   * @brief Obtiene número de asteroides activos
   * @return int
   */
  int getNumAsteroides() const;
  
  /**
   * @brief Obtiene número de enemigos activos
   * @return int
   */
  int getNumEnemigos() const;
  
  /**
   * @brief Obtiene número de balas activas del jugador
   * @return int
   */
  int getNumBalas() const;
  
  /**
   * @brief Obtiene número de balas enemigas activas
   * @return int
   */
  int getNumBalasEnemigas() const;
  
  /**
   * @brief Obtiene número de power-ups activos
   * @return int
   */
  int getNumPowerups() const;
};

#endif // GAMELOGIC_H