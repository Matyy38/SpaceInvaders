/*
 * flujojuego.c - la maquina de estados del programa
 *
 *
 * En el MENU el Esc cierra todo. La R reinicia desde JUGANDO, PAUSA o GAME_OVER
 */

#include "flujojuego.h"
#include "juego.h"

void flujo_actualizar(juego_t *juego, accion_t accion)
{
    // cerrar la ventana corta el programa, este donde este
    if (accion & ACC_SALIR) //misma logica de los and bitwise para las acciones
    {
        juego->estado = ESTADO_SALIR;
        return;
    }

    // el Esc hace cosas distintas segun donde estemos
    if (accion & ACC_MENU)
    {
        if (juego->estado == ESTADO_MENU)
        {
            juego->estado = ESTADO_SALIR; // si está en el menu sale del programa
        }
        else if (juego->estado == ESTADO_JUGANDO || juego->estado == ESTADO_PAUSA)
        {
            juego->estado = ESTADO_GAME_OVER; // abandona y muestra el puntaje
        }
        else if (juego->estado == ESTADO_GAME_OVER)
        {
            juego_init(juego); // de vuelta al menu
        }
        return;
    }

    // con la R arranca una partida nueva sin pasar por el menu
    if ((accion & ACC_REINICIAR) &&
        (juego->estado == ESTADO_JUGANDO || juego->estado == ESTADO_PAUSA ||
         juego->estado == ESTADO_GAME_OVER))
    {
        juego_nueva_partida(juego);
        return;
    }

    switch (juego->estado)
    {
        case ESTADO_MENU:
            if (accion & ACC_ENTER)
            {
                juego_nueva_partida(juego);
            }
            break;

        case ESTADO_JUGANDO:
            if (accion & ACC_PAUSA)
            {
                juego->estado = ESTADO_PAUSA;
            }
            else
            {
                juego_actualizar(juego, accion); // el unico lugar donde avanza la partida!!
            }
            break;

        case ESTADO_PAUSA:
            // en pausa no se llama a juego_actualizar, entonces queda todo congelado
            if (accion & ACC_PAUSA)
            {
                juego->estado = ESTADO_JUGANDO;
            }
            break;

        case ESTADO_GAME_OVER:
            if (accion & ACC_ENTER)
            {
                juego_init(juego);
            }
            break;

        case ESTADO_SALIR:
        default:
            break;
    }
}
