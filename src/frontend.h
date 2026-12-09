//Guarda de inclusión
#ifndef FRONTEND_H
#define FRONTEND_H

#include "const.h"

// Prototipo de función que prepara la plataforma. Devuelve 0 si anduvo bien y cualquier otra cosa si fallo
int frontend_init(void);
// Prototipo de funcion que libera los recursos que pidio frontend_init
void frontend_close(void);
// Prototipo de funcion que lee lo que hizo el jugador (ya sea mediante el teclado o el joystick) y lo pasa a una accion
accion_t frontend_leer_accion(const juego_t *juego);
// Prototipo de la funcion que muestra el estado actual del juego. Solo lo lee, por eso el const.
void frontend_dibujar(const juego_t *juego);
// Prototipo de la funcion que espera los ms que dura un tick.
void frontend_esperar(int ms);

#endif
