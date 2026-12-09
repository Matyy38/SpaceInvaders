// Este archivo contiene los prototipos de las funciones publicas de puntaje.c, las cuales van a ser llamadas por otros archivos
#ifndef PUNTAJE_H
#define PUNTAJE_H

#include "const.h"

// Prototipo de la funcion que devuelve cuantos puntos vale cada alien
int puntaje_por_alien(tipo_alien_t tipo);

// Protoripo de la funcion que suma los puntos a la partida
void puntaje_sumar(juego_t *juego, int puntos);

#endif
