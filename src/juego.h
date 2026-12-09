/*
 * juego.h - el nucleo del back-end
 * Arma la partida y la hace avanzar de a un tick. Es igual en la PC y en la Raspberry
 */
#ifndef JUEGO_H
#define JUEGO_H

#include "const.h"

// deja todo listo en el menu, sin ninguna partida empezada
void juego_init(juego_t *juego);

// arranca una partida nueva. Resetea todo y pasa a ESTADO_JUGANDO
void juego_nueva_partida(juego_t *juego);

// avanza la partida un tick (si no estamos en ESTADO_JUGANDO no hace nada)
void juego_actualizar(juego_t *juego, accion_t accion);

#endif
