// flujojuego.h - como va el programa: menu, jugar, pausa, fin de partida y salir
#ifndef FLUJOJUEGO_H
#define FLUJOJUEGO_H

#include "const.h"

// Recibe la accion del jugador y hace lo que toque segun el estado (la maquina de estados basicamente)
// Si estamos en ESTADO_JUGANDO tmb avanza la partida un tick
void flujo_actualizar(juego_t *juego, accion_t accion);

#endif
