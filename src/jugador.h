// Este archivo contiene los prototipos de las funciones publicas de jugador.c que pueden ser utilizadas por otros archivos del programa.
#ifndef JUGADOR_H
#define JUGADOR_H

#include "const.h"

// Prototipo de la funcion que prepara a la nave para una nueva partida.
void jugador_init(juego_t *juego);

// Prototipo que actualiza a la nave segun el movimiento que realice (disparar o moverse hacia la derecha o hacia la izquierda).
void jugador_actualizar(juego_t *juego, accion_t accion);

#endif
