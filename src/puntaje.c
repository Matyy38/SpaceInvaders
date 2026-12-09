#include "puntaje.h"

//Funcion que recibe el tipo de alien y devuelve cuantos puntos vale
int puntaje_por_alien(tipo_alien_t tipo)
{
    switch (tipo)
    {
        case ALIEN_CHICO: // fila de arriba
            return 30;
        case ALIEN_MEDIANO: // fila del medio
            return 20;
        case ALIEN_GRANDE: // fila de abajo
        default:
            return 10;
    }
}

//Funcion que suma los puntos al total de la partida
void puntaje_sumar(juego_t *juego, int puntos)
{
    juego->puntaje += puntos;
}
