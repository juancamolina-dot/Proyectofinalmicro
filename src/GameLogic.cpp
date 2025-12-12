#include "GameLogic.h"
#include "Control.h"

// ============================================
// CONSTRUCTOR
// ============================================
GameLogic::GameLogic() {
  gameState = STATE_MENU;
}

// ============================================
// INICIALIZACIÓN Y REINICIO
// ============================================
void GameLogic::inicializar() {
  player.x = SCREEN_WIDTH / 2;
  player.y = SCREEN_HEIGHT / 2;
  player.vx = 0;
  player.vy = 0;
  player.lives = 4;
  player.score = 0;
  player.invincible = false;
  player.shootCooldown = 0;
  player.autoShoot = true;
  
  // Desactivar todas las entidades
  for (int i = 0; i < MAX_ASTEROIDS; i++) asteroids[i].active = false;
  for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
  for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
  for (int i = 0; i < MAX_ENEMY_BULLETS; i++) enemyBullets[i].active = false;
  for (int i = 0; i < MAX_POWERUPS; i++) powerups[i].active = false;
  
  // Crear asteroides iniciales (4 asteroides)
  for (int i = 0; i < 4; i++) {
    asteroids[i].active = true;
    asteroids[i].size = random(1, 4);
    asteroids[i].x = random(0, SCREEN_WIDTH);
    asteroids[i].y = random(0, SCREEN_HEIGHT);
    float angle = random(0, 628) / 100.0;
    float speed = random(10, 30) / 10.0;
    asteroids[i].vx = cos(angle) * speed;
    asteroids[i].vy = sin(angle) * speed;
  }
  
  // Inicializar timers
  asteroidSpawnTimer = millis() + 3000;
  enemySpawnTimer = millis() + 5000;
  powerupSpawnTimer = millis() + 15000;
}

void GameLogic::reiniciar() {
  inicializar();
  gameState = STATE_RUNNING;
}

// ============================================
// ACTUALIZACIÓN PRINCIPAL
// ============================================
void GameLogic::actualizar(const Control& ctrl) {
  if (gameState != STATE_RUNNING) return;
  
  updatePlayer(ctrl);
  updateAsteroids();
  updateEnemies();
  updateBullets();
  updatePowerUps();
  checkCollisions();
  
  unsigned long currentTime = millis();
  
  // Spawn de asteroides
  if (currentTime > asteroidSpawnTimer) {
    spawnAsteroid();
    asteroidSpawnTimer = currentTime + random(2000, 4000);
  }
  
  // Spawn de enemigos
  if (currentTime > enemySpawnTimer) {
    spawnEnemy();
    enemySpawnTimer = currentTime + random(4000, 6000);
  }
  
  // Spawn de power-ups
  if (currentTime > powerupSpawnTimer) {
    spawnPowerUp();
    powerupSpawnTimer = currentTime + random(10000, 20000);
  }
}

// ============================================
// ACTUALIZACIÓN DE JUGADOR
// ============================================
void GameLogic::updatePlayer(const Control& ctrl) {
  player.vx = 0;
  player.vy = 0;
  
  float speed = 3.5;
  if (ctrl.getMoveUp()) player.vy = -speed;
  if (ctrl.getMoveDown()) player.vy = speed;
  if (ctrl.getMoveLeft()) player.vx = -speed;
  if (ctrl.getMoveRight()) player.vx = speed;
  
  player.x += player.vx;
  player.y += player.vy;
  
  // Limites de pantalla
  if (player.x < 10) player.x = 10;
  if (player.x > SCREEN_WIDTH - 10) player.x = SCREEN_WIDTH - 10;
  if (player.y < 10) player.y = 10;
  if (player.y > SCREEN_HEIGHT - 10) player.y = SCREEN_HEIGHT - 10;
  
  // Disparo automático
  if (player.autoShoot && millis() > player.shootCooldown) {
    playerShoot();
    player.shootCooldown = millis() + 250;
  }
  
  // Disparo manual (por botón)
  if (ctrl.getShoot() && millis() > player.shootCooldown) {
    playerShoot();
    player.shootCooldown = millis() + 200;
  }
  
  // Fin de invulnerabilidad
  if (player.invincible && millis() > player.invincibleTime) {
    player.invincible = false;
  }
}

// ============================================
// ACTUALIZACIÓN DE ASTEROIDES
// ============================================
void GameLogic::updateAsteroids() {
  for (int i = 0; i < MAX_ASTEROIDS; i++) {
    if (asteroids[i].active) {
      asteroids[i].x += asteroids[i].vx;
      asteroids[i].y += asteroids[i].vy;
      
      // Wrap around
      if (asteroids[i].x < -30) asteroids[i].x = SCREEN_WIDTH + 30;
      if (asteroids[i].x > SCREEN_WIDTH + 30) asteroids[i].x = -30;
      if (asteroids[i].y < -30) asteroids[i].y = SCREEN_HEIGHT + 30;
      if (asteroids[i].y > SCREEN_HEIGHT + 30) asteroids[i].y = -30;
    }
  }
}

// ============================================
// ACTUALIZACIÓN DE ENEMIGOS
// ============================================
void GameLogic::updateEnemies() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) {
      // IA: seguir al jugador aleatoriamente
      if (random(0, 100) < 2) {
        if (enemies[i].x < player.x) enemies[i].vx = 0.8;
        else if (enemies[i].x > player.x) enemies[i].vx = -0.8;
      }
      
      enemies[i].x += enemies[i].vx;
      enemies[i].y += enemies[i].vy;
      
      // Disparar hacia el jugador
      if (millis() > enemies[i].shootCooldown && enemies[i].y > 0) {
        for (int j = 0; j < MAX_ENEMY_BULLETS; j++) {
          if (!enemyBullets[j].active) {
            enemyBullets[j].active = true;
            enemyBullets[j].x = enemies[i].x;
            enemyBullets[j].y = enemies[i].y + 10;
            
            float dx = player.x - enemies[i].x;
            float dy = player.y - enemies[i].y;
            float dist = sqrt(dx*dx + dy*dy);
            
            if (dist > 0) {
              enemyBullets[j].vx = (dx / dist) * 3;
              enemyBullets[j].vy = (dy / dist) * 3;
            }
            
            enemyBullets[j].fromPlayer = false;
            enemies[i].shootCooldown = millis() + random(1000, 2000);
            break;
          }
        }
      }
      
      // Remover si sale de pantalla
      if (enemies[i].y > SCREEN_HEIGHT + 30) enemies[i].active = false;
    }
  }
}

// ============================================
// ACTUALIZACIÓN DE BALAS
// ============================================
void GameLogic::updateBullets() {
  // Balas del jugador
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      bullets[i].x += bullets[i].vx;
      bullets[i].y += bullets[i].vy;
      
      if (bullets[i].x < 0 || bullets[i].x > SCREEN_WIDTH ||
          bullets[i].y < 0 || bullets[i].y > SCREEN_HEIGHT) {
        bullets[i].active = false;
      }
    }
  }
  
  // Balas enemigas
  for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
    if (enemyBullets[i].active) {
      enemyBullets[i].x += enemyBullets[i].vx;
      enemyBullets[i].y += enemyBullets[i].vy;
      
      if (enemyBullets[i].x < 0 || enemyBullets[i].x > SCREEN_WIDTH ||
          enemyBullets[i].y < 0 || enemyBullets[i].y > SCREEN_HEIGHT) {
        enemyBullets[i].active = false;
      }
    }
  }
}

// ============================================
// ACTUALIZACIÓN DE POWER-UPS
// ============================================
void GameLogic::updatePowerUps() {
  for (int i = 0; i < MAX_POWERUPS; i++) {
    if (powerups[i].active) {
      if (millis() > powerups[i].lifetime) {
        powerups[i].active = false;
      }
    }
  }
}

// ============================================
// DISPARO DEL JUGADOR
// ============================================
void GameLogic::playerShoot() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (!bullets[i].active) {
      bullets[i].active = true;
      bullets[i].x = player.x;
      bullets[i].y = player.y - 8;
      bullets[i].vx = 0;
      bullets[i].vy = -6;
      bullets[i].fromPlayer = true;
      break;
    }
  }
}

// ============================================
// DETECCIÓN DE COLISIONES
// ============================================
void GameLogic::checkCollisions() {
  if (!player.invincible) {
    // Colisiones jugador-asteroides
    for (int i = 0; i < MAX_ASTEROIDS; i++) {
      if (asteroids[i].active) {
        float dx = player.x - asteroids[i].x;
        float dy = player.y - asteroids[i].y;
        float dist = sqrt(dx*dx + dy*dy);
        float radius = asteroids[i].size * 10;
        
        if (dist < radius + 8) {
          player.lives--;
          asteroids[i].active = false;
          player.invincible = true;
          player.invincibleTime = millis() + 2000;
          
          if (player.lives <= 0) gameState = STATE_GAME_OVER;
        }
      }
    }
    
    // Colisiones jugador-enemigos
    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (enemies[i].active) {
        float dx = player.x - enemies[i].x;
        float dy = player.y - enemies[i].y;
        float dist = sqrt(dx*dx + dy*dy);
        
        if (dist < 18) {
          player.lives--;
          enemies[i].active = false;
          player.invincible = true;
          player.invincibleTime = millis() + 2000;
          
          if (player.lives <= 0) gameState = STATE_GAME_OVER;
        }
      }
    }
    
    // Colisiones jugador-balas enemigas
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
      if (enemyBullets[i].active) {
        float dx = player.x - enemyBullets[i].x;
        float dy = player.y - enemyBullets[i].y;
        float dist = sqrt(dx*dx + dy*dy);
        
        if (dist < 12) {
          player.lives--;
          enemyBullets[i].active = false;
          player.invincible = true;
          player.invincibleTime = millis() + 2000;
          
          if (player.lives <= 0) gameState = STATE_GAME_OVER;
        }
      }
    }
  }
  
  // Colisiones balas-asteroides
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      for (int j = 0; j < MAX_ASTEROIDS; j++) {
        if (asteroids[j].active) {
          float dx = bullets[i].x - asteroids[j].x;
          float dy = bullets[i].y - asteroids[j].y;
          float dist = sqrt(dx*dx + dy*dy);
          float radius = asteroids[j].size * 10;
          
          if (dist < radius + 3) {
            bullets[i].active = false;
            asteroids[j].active = false;
            player.score += 10 * asteroids[j].size;
          }
        }
      }
      
      // Colisiones balas-enemigos
      for (int j = 0; j < MAX_ENEMIES; j++) {
        if (enemies[j].active) {
          float dx = bullets[i].x - enemies[j].x;
          float dy = bullets[i].y - enemies[j].y;
          float dist = sqrt(dx*dx + dy*dy);
          
          if (dist < 12) {
            bullets[i].active = false;
            enemies[j].health--;
            
            if (enemies[j].health <= 0) {
              enemies[j].active = false;
              player.score += 50;
            }
          }
        }
      }
    }
  }
  
  // Colisiones jugador-power-ups
  for (int i = 0; i < MAX_POWERUPS; i++) {
    if (powerups[i].active) {
      float dx = player.x - powerups[i].x;
      float dy = player.y - powerups[i].y;
      float dist = sqrt(dx*dx + dy*dy);
      
      if (dist < 15) {
        if (player.lives < 5) {
          player.lives++;
          player.score += 25;
        }
        powerups[i].active = false;
      }
    }
  }
}

// ============================================
// SPAWNING DE ENTIDADES
// ============================================
void GameLogic::spawnAsteroid() {
  for (int i = 0; i < MAX_ASTEROIDS; i++) {
    if (!asteroids[i].active) {
      asteroids[i].active = true;
      asteroids[i].size = random(1, 4);
      
      int edge = random(0, 4);
      if (edge == 0) { asteroids[i].x = random(0, SCREEN_WIDTH); asteroids[i].y = -20; }
      else if (edge == 1) { asteroids[i].x = random(0, SCREEN_WIDTH); asteroids[i].y = SCREEN_HEIGHT + 20; }
      else if (edge == 2) { asteroids[i].x = -20; asteroids[i].y = random(0, SCREEN_HEIGHT); }
      else { asteroids[i].x = SCREEN_WIDTH + 20; asteroids[i].y = random(0, SCREEN_HEIGHT); }
      
      float angle = random(0, 628) / 100.0;
      float speed = random(10, 30) / 10.0 * (4 - asteroids[i].size);
      asteroids[i].vx = cos(angle) * speed;
      asteroids[i].vy = sin(angle) * speed;
      break;
    }
  }
}

void GameLogic::spawnEnemy() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].active) {
      enemies[i].active = true;
      enemies[i].x = random(50, SCREEN_WIDTH - 50);
      enemies[i].y = -30;
      enemies[i].vx = 0;
      enemies[i].vy = random(15, 30) / 10.0;
      enemies[i].health = 2;
      enemies[i].shootCooldown = millis() + random(1000, 2000);
      break;
    }
  }
}

void GameLogic::spawnPowerUp() {
  for (int i = 0; i < MAX_POWERUPS; i++) {
    if (!powerups[i].active) {
      powerups[i].active = true;
      powerups[i].x = random(50, SCREEN_WIDTH - 50);
      powerups[i].y = random(50, SCREEN_HEIGHT - 50);
      powerups[i].lifetime = millis() + 5000;
      break;
    }
  }
}

// ============================================
// GETTERS
// ============================================
GameState GameLogic::getEstado() const {
  return gameState;
}

const Player& GameLogic::getPlayer() const {
  return player;
}

const Asteroid* GameLogic::getAsteroides() const {
  return asteroids;
}

const Enemy* GameLogic::getEnemigos() const {
  return enemies;
}

const Bullet* GameLogic::getBalas() const {
  return bullets;
}

const Bullet* GameLogic::getBalasEnemigas() const {
  return enemyBullets;
}

const PowerUp* GameLogic::getPowerups() const {
  return powerups;
}

int GameLogic::getNumAsteroides() const {
  return countActiveAsteroids();
}

int GameLogic::getNumEnemigos() const {
  return countActiveEnemies();
}

int GameLogic::getNumBalas() const {
  int count = 0;
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) count++;
  }
  return count;
}

int GameLogic::getNumBalasEnemigas() const {
  int count = 0;
  for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
    if (enemyBullets[i].active) count++;
  }
  return count;
}

int GameLogic::getNumPowerups() const {
  int count = 0;
  for (int i = 0; i < MAX_POWERUPS; i++) {
    if (powerups[i].active) count++;
  }
  return count;
}

// ============================================
// MÉTODOS AUXILIARES PRIVADOS
// ============================================
int GameLogic::countActiveAsteroids() const {
  int count = 0;
  for (int i = 0; i < MAX_ASTEROIDS; i++) {
    if (asteroids[i].active) count++;
  }
  return count;
}

int GameLogic::countActiveEnemies() const {
  int count = 0;
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) count++;
  }
  return count;
}