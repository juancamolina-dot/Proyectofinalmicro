#ifndef CONTROL_H
#define CONTROL_H

#include <Arduino.h>
#include "Constants.h"

/**
 * @class Control
 * @brief Gestiona la entrada del jugador desde BLE
 * 
 * Responsabilidades:
 * - Procesar comandos BLE (W, A, S, D, SPACE, etc.)
 * - Mantener estado de movimiento (arriba, abajo, izquierda, derecha)
 * - Mantener estado de disparo
 * - Proporcionar getters para acceder al estado
 */
class Control {
private:
  // Estado de movimiento
  bool moveUp;
  bool moveDown;
  bool moveLeft;
  bool moveRight;
  
  // Estado de disparo
  bool shootButton;
  
  /**
   * @brief Procesa un comando BLE recibido
   * @param cmd String con el comando (W, A, S, D, SPACE, etc.)
   */
  void procesarCommandoInterno(String cmd);

public:
  /**
   * @brief Constructor de la clase Control
   */
  Control();
  
  /**
   * @brief Procesa un comando BLE
   * @param cmd String con el comando recibido
   */
  void procesarComando(String cmd);
  
  /**
   * @brief Obtiene el estado de movimiento hacia arriba
   * @return true si se está presionando W/arriba
   */
  bool getMoveUp() const;
  
  /**
   * @brief Obtiene el estado de movimiento hacia abajo
   * @return true si se está presionando S/abajo
   */
  bool getMoveDown() const;
  
  /**
   * @brief Obtiene el estado de movimiento hacia la izquierda
   * @return true si se está presionando A/izquierda
   */
  bool getMoveLeft() const;
  
  /**
   * @brief Obtiene el estado de movimiento hacia la derecha
   * @return true si se está presionando D/derecha
   */
  bool getMoveRight() const;
  
  /**
   * @brief Obtiene el estado del botón de disparo
   * @return true si se ha presionado SPACE/disparo
   */
  bool getShoot() const;
  
  /**
   * @brief Reinicia todos los flags de movimiento
   */
  void resetMovement();
  
  /**
   * @brief Reinicia el flag de disparo
   */
  void resetShoot();
  
  /**
   * @brief Reinicia todos los estados (movimiento + disparo)
   */
  void resetAll();
};

#endif // CONTROL_H