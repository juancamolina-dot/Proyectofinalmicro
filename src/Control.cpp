#include "Control.h"

// ============================================
// CONSTRUCTOR
// ============================================
Control::Control() {
  moveUp = false;
  moveDown = false;
  moveLeft = false;
  moveRight = false;
  shootButton = false;
}

// ============================================
// PROCESAMIENTO DE COMANDOS
// ============================================
void Control::procesarComando(String cmd) {
  // Limpiar caracteres no imprimibles
  String cleanCmd = "";
  for (int i = 0; i < cmd.length(); i++) {
    char c = cmd.charAt(i);
    if (c >= 32 && c <= 126) cleanCmd += c;
  }
  cmd = cleanCmd;
  cmd.trim();
  
  // Ignorar comandos vacíos
  if (cmd.length() == 0) return;
  
  procesarCommandoInterno(cmd);
}

void Control::procesarCommandoInterno(String cmd) {
  // Convertir a mayúsculas para procesamiento consistente
  cmd.toUpperCase();
  
  // Comandos de teclado (W, A, S, D, SPACE)
  if (cmd.equals("W")) {
    moveUp = true;
    moveDown = false;
  }
  else if (cmd.equals("S")) {
    moveDown = true;
    moveUp = false;
  }
  else if (cmd.equals("A")) {
    moveLeft = true;
    moveRight = false;
  }
  else if (cmd.equals("D")) {
    moveRight = true;
    moveLeft = false;
  }
  else if (cmd.equals("STOP") || cmd.equals("X")) {
    // Detener movimiento
    moveUp = false;
    moveDown = false;
    moveLeft = false;
    moveRight = false;
  }
  else if (cmd.equals("SPACE") || cmd.equals("FIRE")) {
    // Disparar
    shootButton = true;
  }
  // Comando de joystick analógico (formato: d0xxx)
  // d0xxx = botón A (eje X)
  else if (cmd.startsWith("d0")) {
    // Si valor X > 900, disparar
    if (cmd.length() >= 5) {
      int val_x = cmd.substring(2, 5).toInt();
      if (val_x > 900) {
        shootButton = true;
      }
    }
  }
  // Comando de joystick analógico (formato: d1xxxyyy)
  // d1xxxyyy = joystick analógico (ejes X, Y)
  else if (cmd.startsWith("d1")) {
    if (cmd.length() >= 9) {
      int val_x = cmd.substring(2, 5).toInt();
      int val_y = cmd.substring(6, 9).toInt();
      
      // Determinar movimiento horizontal
      if (val_x < 400) {
        moveLeft = true;
        moveRight = false;
      }
      else if (val_x > 600) {
        moveRight = true;
        moveLeft = false;
      }
      else {
        moveLeft = false;
        moveRight = false;
      }
      
      // Determinar movimiento vertical
      if (val_y < 400) {
        moveUp = true;
        moveDown = false;
      }
      else if (val_y > 600) {
        moveDown = true;
        moveUp = false;
      }
      else {
        moveUp = false;
        moveDown = false;
      }
    }
  }
}

// ============================================
// GETTERS DE ESTADO
// ============================================
bool Control::getMoveUp() const {
  return moveUp;
}

bool Control::getMoveDown() const {
  return moveDown;
}

bool Control::getMoveLeft() const {
  return moveLeft;
}

bool Control::getMoveRight() const {
  return moveRight;
}

bool Control::getShoot() const {
  return shootButton;
}

// ============================================
// RESET DE ESTADOS
// ============================================
void Control::resetMovement() {
  moveUp = false;
  moveDown = false;
  moveLeft = false;
  moveRight = false;
}

void Control::resetShoot() {
  shootButton = false;
}

void Control::resetAll() {
  resetMovement();
  resetShoot();
}