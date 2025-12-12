#include "Graficos.h"
#include "GameLogic.h"

// ============================================
// CONSTRUCTOR
// ============================================
Graficos::Graficos() {
  // Constructor vacío - TFT_eSPI se inicializa automáticamente
}

// ============================================
// INICIALIZACIÓN
// ============================================
void Graficos::init() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(COLOR_BLACK);
  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("Iniciando...");
}

// ============================================
// RENDERIZADO PRINCIPAL
// ============================================
void Graficos::render(const GameLogic& game) {
  GameState estado = game.getEstado();
  
  if (estado == STATE_MENU) {
    drawMenu();
  }
  else if (estado == STATE_RUNNING) {
    // Obtener datos del juego
    const Player& player = game.getPlayer();
    const Asteroid* asteroids = game.getAsteroides();
    const Enemy* enemies = game.getEnemigos();
    const Bullet* bullets = game.getBalas();
    const Bullet* ebullets = game.getBalasEnemigas();
    const PowerUp* powerups = game.getPowerups();
    
    // Dibujar escena
    tft.fillScreen(COLOR_BLACK);
    
    // Dibujar asteroides
    for (int i = 0; i < MAX_ASTEROIDS; i++) {
      if (asteroids[i].active) {
        int radius = asteroids[i].size * 10;
        tft.fillCircle(asteroids[i].x, asteroids[i].y, radius, COLOR_ORANGE);
      }
    }
    
    // Dibujar enemigos
    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (enemies[i].active) {
        tft.fillTriangle(
          enemies[i].x, enemies[i].y + 10,
          enemies[i].x - 10, enemies[i].y - 10,
          enemies[i].x + 10, enemies[i].y - 10,
          COLOR_RED
        );
      }
    }
    
    // Dibujar balas del jugador
    for (int i = 0; i < MAX_BULLETS; i++) {
      if (bullets[i].active) {
        tft.fillRect(bullets[i].x - 1, bullets[i].y - 3, 2, 6, COLOR_GREEN);
      }
    }
    
    // Dibujar balas enemigas
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
      if (ebullets[i].active) {
        tft.fillCircle(ebullets[i].x, ebullets[i].y, 3, COLOR_RED);
      }
    }
    
    // Dibujar power-ups
    for (int i = 0; i < MAX_POWERUPS; i++) {
      if (powerups[i].active) {
        tft.fillCircle(powerups[i].x, powerups[i].y, 6, COLOR_RED);
      }
    }
    
    // Dibujar jugador
    if (!player.invincible || (millis() / 100) % 2) {
      tft.fillTriangle(
        player.x, player.y - 8,
        player.x - 8, player.y + 8,
        player.x + 8, player.y + 8,
        COLOR_BLUE
      );
    }
    
    // HUD
    tft.setTextSize(2);
    tft.setTextColor(COLOR_YELLOW);
    tft.setCursor(10, 5);
    tft.printf("PTS:%d", player.score);
    
    tft.setCursor(10, 25);
    tft.printf("VIDAS:%d", player.lives);
  }
  else if (estado == STATE_GAME_OVER) {
    drawGameOver(game.getPlayer().score);
  }
}

// ============================================
// MENÚ PRINCIPAL
// ============================================
void Graficos::drawMenu() {
  tft.fillScreen(COLOR_BLACK);
  
  tft.setTextColor(COLOR_CYAN);
  tft.setTextSize(3);
  tft.setCursor(60, 80);
  tft.println("ODISEA DE");
  tft.setCursor(40, 120);
  tft.println("ASTEROIDES");
  
  tft.setTextSize(2);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(40, 200);
  tft.println("Presiona boton");
  
  tft.setTextSize(1);
  tft.setTextColor(COLOR_GREEN);
  tft.setCursor(10, 300);
  tft.println("BLE: CONECTADO");
}

// ============================================
// GAME OVER
// ============================================
void Graficos::drawGameOver(int score) {
  tft.fillScreen(COLOR_BLACK);
  
  tft.setTextColor(COLOR_RED);
  tft.setTextSize(3);
  tft.setCursor(80, 100);
  tft.println("GAME OVER");
  
  tft.setTextSize(2);
  tft.setTextColor(COLOR_YELLOW);
  tft.setCursor(70, 150);
  tft.printf("PUNTOS: %d", score);
  
  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(100, 220);
  tft.println("Presiona para reiniciar");
}