// aliens.h  -> el bloque de aliens, como se arma, como se mueve y como dispara
#ifndef ALIENS_H
#define ALIENS_H

#include "const.h"

// arma la matriz de aliens y pone el bloque arriba, centrado
void aliens_init(juego_t *juego);

// un tick de los aliens: mueve el bloque y de paso disparan
void aliens_actualizar(juego_t *juego);

#endif
