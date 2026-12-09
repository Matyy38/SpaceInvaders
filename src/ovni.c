// controla la aparicion y el movimiento de la nave nodriza
// usamos el mismo contador para controlar cuando aparece y cuando avanza

#include <stdlib.h>
#include "ovni.h"

void ovni_actualizar(juego_t *juego)
{
    juego->contador_ovni++;

    if (!juego->ovni.activo)
    {
        // verificamos si la nave nodriza esta fuera de la pantalla
        if (juego->contador_ovni >= TICKS_OVNI)
        {
            // esperamos hasta que sea momento de que aparezca
            juego->ovni.dir = (rand() % 2) ? 1 : -1;                // elegimos una direccion al azar
            juego->ovni.x = (juego->ovni.dir == 1) ? 0 : ANCHO - 1; // elegimos el borde segun la direccion
            juego->ovni.activo = 1;     // activamos la nave
            juego->contador_ovni = 0;   // reiniciamos el contador
        }
    }
    else if (juego->contador_ovni >= PASO_OVNI)
    {
        // si la nave esta activa y paso el tiempo necesario, la movemos una celda
        juego->contador_ovni = 0;
        juego->ovni.x += juego->ovni.dir;

        // verificamos si la nave salio de la pantalla
        if (juego->ovni.x < 0 || juego->ovni.x >= ANCHO)
        {
            juego->ovni.activo = 0;
        }
    }
}
