// colision.h
// todo lo que choca con algo. Disparos, aliens, ovni, barreras y la nave
#ifndef COLISION_H
#define COLISION_H

#include "const.h"

// se fija contra que le pega el tiro de la nave (barrera, alien, ovni o un tiro alien)
void colision_disparo_nave(juego_t *juego);

// mira si los tiros de los aliens dan en una barrera o en la nave
void colisiones_disparos_alien(juego_t *juego);

// los aliens van rompiendo las barreras que pisan. Si llegan a la fila de la nave se termina la partida
void colision_bloque(juego_t *juego);

#endif
