// sonido.h   efectos de sonido. En la PC van con Allegro y en la Raspi con la biblioteca de audio de la cátedra
#ifndef SONIDO_H
#define SONIDO_H

#include "const.h"

// Prende el audio y carga los efectos de sonidos/. Si algo falla el juego sigue, pero mudo
void sonido_iniciar(void);

// corta lo que esté sonando y libera los efectos
void sonido_cerrar(void);

// compara el juego con el del tick anterior y hace sonar lo que haya que sonar
void sonido_actualizar(const juego_t *juego, const juego_t *anterior);

#endif
