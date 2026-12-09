#include "jugador.h"

//Funcion que prepara la nave para una nueva partida.
void jugador_init(juego_t *juego)
{
    juego->nave_x = ANCHO / 2; // La nave arranca en el medio
    juego->disparo_nave.activo = 0; // Arranca sin disparar
    juego->vidas = VIDAS_INICIALES; // Reiniciamos las vidas a la cantidad inicial de las mismas
}

//Funcion que actualiza los eventos del jugador: puede moverse horizontalemente o disparar
void jugador_actualizar(juego_t *juego, accion_t accion)
{
    // Actualizamos movimiento horizontal
    if ((accion & ACC_IZQ) && juego->nave_x > 0) // Verificamos si se mueve hacia la izquierda. Chequeamos que no se pase del borde izquierdo
    {
        juego->nave_x--;
    }
    if ((accion & ACC_DER) && juego->nave_x < ANCHO - 1) // Verificamos si se mueve hacia la derecha. Chequeamos que no se pase del borde derecho
    {
        juego->nave_x++;
    }

    //Actualizamos los disparos del jugador.
    if (juego->disparo_nave.activo) // Si ya hay un disparo activo...
    {
        juego->disparo_nave.y--; // El disparo sube de a un tick por vez.
        if (juego->disparo_nave.y < FILA_OVNI) // Desactivamos el disparo si se fue por arriba de la zona de juego
        {
            juego->disparo_nave.activo = 0;
        }
    }
    else if (accion & ACC_DISPARO) // Si no hay un disparo activo
    {
        juego->disparo_nave.x = juego->nave_x; // Creamos el disparo en la misma columna en la que se encuentra la nave
        juego->disparo_nave.y = FILA_NAVE - 1; // La bala sale una fila arriba de la posicion en y de la nave
        juego->disparo_nave.activo = 1; //Ahora ya tenemos un disparo activo
    }
}
