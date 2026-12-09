// bucle principal del juego
// se utiliza tanto en la computadora como en la raspberry
// la plataforma se elige al compilar

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "const.h"
#include "frontend.h"
#include "juego.h"
#include "flujojuego.h"

int main(void)
{
    juego_t juego;   // guarda el estado del juego
    accion_t accion; // guarda la accion del jugador

    srand(time(NULL)); // semilla para el rand
    
    // iniciamos la interfaz y verificamos que no haya errores
    if (frontend_init() != 0)
    {
        fprintf(stderr, "No se pudo iniciar la interfaz.\n");   //stderr: salida estandar de erroes
        return 1;
    }

    juego_init(&juego); // inicializamos el juego en el menu

    // repetimos el ciclo hasta que el jugador decida salir AKA game loop
    while (juego.estado != ESTADO_SALIR)
    {
        frontend_dibujar(&juego);              // dibujamos el estado actual del juego
        accion = frontend_leer_accion(&juego); // leemos la accion del jugador
        flujo_actualizar(&juego, accion);      // actualizamos el estado del juego
        frontend_esperar(TICK_MS);             // esperamos para controlar la velocidad del juego
    }

    frontend_close();   // liberamos los recursos de la interfaz
    return 0;
}
