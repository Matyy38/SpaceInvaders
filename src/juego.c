/*
 * Arma las partidas y los niveles, y en cada tick le pide a cada modulo que se
 * actualice, en el orden que tiene que ser. Los choques estan en colision.c
 */

#include <string.h>
#include "juego.h"
#include "jugador.h"
#include "aliens.h"
#include "barreras.h"
#include "puntaje.h"
#include "ovni.h"
#include "colision.h"

// Arma un nivel nuevo. El puntaje, las vidas y el nivel no se tocan
static void iniciar_nivel(juego_t *juego)
{
    // borra todo lo que habia en pantalla (memset llena de 0 esos bytes)
    memset(juego->barreras, 0, sizeof(juego->barreras));
    memset(juego->disparos_alien, 0, sizeof(juego->disparos_alien));
    memset(&juego->disparo_nave, 0, sizeof(juego->disparo_nave));
    memset(&juego->ovni, 0, sizeof(juego->ovni));

    juego->nave_x = ANCHO / 2; // la nave de nuevo al centro
    juego->ticks_nivel = 0;    // el reloj del nivel arranca en 0
    juego->contador_ovni = 0;
    aliens_init(juego);
    barreras_init(juego);
}

// pasar de nivel = un nivel mas, una vida de regalo y 100 puntos
static void siguiente_nivel(juego_t *juego)
{
    juego->nivel++;
    juego->vidas++;
    puntaje_sumar(juego, PUNTOS_NIVEL);
    iniciar_nivel(juego);
}

void juego_actualizar(juego_t *juego, accion_t accion)
{
    if (juego->estado != ESTADO_JUGANDO)
    {
        return;
    }
    juego->ticks_nivel++;
    // Primero se mueve el jugador con su tiro y chequeamos los choques antes de
    // mover a los enemigos. Asi ningun tiro "atraviesa" a otro
    jugador_actualizar(juego, accion);
    colision_disparo_nave(juego);

    if (juego->aliens_vivos == 0) // matamos al ultimo, siguiente nivel
    {
        siguiente_nivel(juego);
        return;
    }

    aliens_actualizar(juego);
    ovni_actualizar(juego);
    colision_disparo_nave(juego); // de nuevo, porque el bloque o el ovni se pueden haber movido arriba del tiro
    colisiones_disparos_alien(juego);
    colision_bloque(juego);

    if (juego->vidas <= 0) // sin vidas se acabo
    {
        juego->estado = ESTADO_GAME_OVER;
    }
    else if (juego->aliens_vivos == 0)
    {
        siguiente_nivel(juego);
    }
}
//funcion que inicializa el juego, pone todo en cero y lo deja en el menu en pantalla para la pc y la raspy
void juego_init(juego_t *juego)
{
    memset(juego, 0, sizeof(*juego)); // todo el struct en 0 de una
    juego->estado = ESTADO_MENU;
    juego->nivel = 1;
}
//se inicializa una nueva partida, se pone todo en cero y se inicializan los modulos de jugador y nivel
void juego_nueva_partida(juego_t *juego)
{
    memset(juego, 0, sizeof(*juego)); // de cero, sin puntaje, sin tiros, nada
    juego->estado = ESTADO_JUGANDO;
    juego->nivel = 1;
    jugador_init(juego);
    iniciar_nivel(juego);
}
