// inicializacion de las barreras que protegen al jugador
// las barreras se guardan en una matriz del juego
// cada celda guarda la cantidad de golpes que puede recibir

#include "barreras.h"

#define CANT_BARRERAS   4
#define ANCHO_BARRERA   2
#define ALTO_BARRERA    2
#define SEP_BARRERAS    4   // distancia entre el inicio de cada barrera

void barreras_init(juego_t *juego)
{
    int b;      // indice de la barrera
    int dx, dy; // variables para recorrer las columnas y filas de cada barrera
    int x0;     // columna inicial de la barrera

    // recorremos todas las barreras
    for (b = 0; b < CANT_BARRERAS; b++)
    {
        x0 = 1 + b * SEP_BARRERAS; // calculamos donde empieza cada barrera

        // recorremos las filas de la barrera
        for (dy = 0; dy < ALTO_BARRERA; dy++)
        {
            // recorremos las columnas de la barrera
            for (dx = 0; dx < ANCHO_BARRERA; dx++)
            {
                juego->barreras[FILA_BARRERAS + dy][x0 + dx] = VIDA_BARRERA;    // asignamos la vida inicial a cada celda
            }
        }
    }
}
