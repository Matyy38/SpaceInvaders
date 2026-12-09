/*
 * raspy.c interfaz para la raspberry pi con display de 16x16 leds y joystick
 *
 * cumple el mismo contrato que allegro.c (frontend.h) y cada cosa del juego prende un led
 * los menus de opciones (jugar reiniciar y salir) los manejamos aca
 * con el joystick se elige un simbolo y aca lo pasamos a una accion del contrato
 * necesita los drivers de la catedra (disdrv.h y joydrv.h) que estan en drivers/
 * el sonido esta en sonido.c (biblioteca de audio de la catedra) y aca solo lo llamamos
 */

#define _POSIX_C_SOURCE 200809L // para poder usar nanosleep

#include "plataforma.h"

#if PLATAFORMA == PLAT_RPI

#include "frontend.h"
#include "disdrv.h"
#include "joydrv.h"
#include "sonido.h"
#include <stdio.h>
#include <time.h>

#define UMBRAL 65          // zona muerta para que el ruido del joystick quieto no mueva la nave
#define TICKS_PAUSA (2000 / TICK_MS) // si mantenes el boton 2 segundos en la partida se pausa
#define FILA_VIDAS 0        // la fila de arriba queda libre para las vidas (el ovni va por la 1)
#define LEDS_VIDAS 3        // mostramos 3 vidas como mucho arriba a la derecha

// cada simbolo son 5 filas y cada fila usa los 3 bits de la derecha
// (7 = 111b prende los tres leds) del 0 al 9 son los digitos
typedef enum { PLAY = 10, LETRA_R, EQUIS, LETRA_F, LETRA_I, LETRA_N } simbolo_t; //para acceder mas facil a los simbolos no numericos
static const int dibujos[][5] = {
    {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7}, //0 1 2 3
    {5, 5, 7, 1, 1}, {7, 4, 7, 1, 7}, {7, 4, 7, 5, 7}, {7, 1, 1, 1, 1}, //4 5 6 7
    {7, 5, 7, 5, 7}, {7, 5, 7, 1, 7}, //8 9
    {4, 6, 7, 6, 4}, // el triangulito de jugar / continuar
    {6, 5, 6, 5, 5}, {5, 5, 2, 5, 5}, //r x
    {7, 4, 6, 4, 4}, {7, 2, 2, 2, 7}, {5, 7, 7, 5, 5} //f i n
};

// la opcion elegida es cosa del display y al motor le llega la orden final directo
static int opcion; // el simbolo que va a estar subrayado en el menu (0 = el de la izquierda)
static int eje_x_anterior, eje_y_anterior, boton_anterior; // lo que leimos en el tick anterior para ver si cambio algo
static int ticks_apretado; // cuantos ticks seguidos lleva apretado el boton en la partida
static juego_t anterior;   // el juego del tick anterior que sonido.c compara para saber que paso

// para que los leds no parpadeen nunca borramos el display entre cuadro y cuadro
// disp_clear() apaga el display de verdad (no solo el buffer) y eso se notaba como un
// parpadeo en cada tick que nos volvio locos un rato
// ahora armamos el cuadro nuevo en "pantalla" y al final le mandamos al driver
// solo los leds que cambiaron respecto de "mostrado"
static int pantalla[ALTO][ANCHO]; // el cuadro que estamos armando (1 = prendido)
static int mostrado[ALTO][ANCHO]; // lo que tiene prendido el display ahora

// prende el led (x, y) en el cuadro que se esta armando si cae dentro del display
static void encender(int x, int y)
{
    if (x >= 0 && x < ANCHO && y >= 0 && y < ALTO)
        pantalla[y][x] = 1;
}

// manda al display los leds que cambiaron y si el cuadro es igual al anterior no hace nada
static void mostrar_pantalla(void)
{
    int hubo_cambios = 0;
    for (int y = 0; y < ALTO; y++) {
        for (int x = 0; x < ANCHO; x++) {
            if (pantalla[y][x] != mostrado[y][x]) {
                dcoord_t punto = {x, y}; // el display usa las mismas coordenadas que el juego
                disp_write(punto, pantalla[y][x] ? D_ON : D_OFF);
                mostrado[y][x] = pantalla[y][x];
                hubo_cambios = 1;
            }
        }
    }
    if (hubo_cambios)
        disp_update(); // la imagen va entera de una recien cuando esta completa
}

// valor de cada columna dentro de una fila (izquierda 100 medio 010 derecha 001)
static const int VALOR_COLUMNA[3] = {0b100, 0b010, 0b001};

// dibuja un simbolo de 3 x 5 con la esquina de arriba a la izq en (x, y)
static void dibujar_simbolo(int simbolo, int x, int y)
{
    for (int fila = 0; fila < 5; fila++) {
        for (int col = 0; col < 3; col++) {

            if (dibujos[simbolo][fila] & VALOR_COLUMNA[col]) { //da 0 si la fila tiene un led apagado y da 1 si lo tiene prendido
                                                                // compara cada bit de la fila para ver si esta prendido o no
                encender(x + col, y + fila);
            }
        }
    }
}



// dibuja varios simbolos centrados en una fila y subraya el que esta elegido
static void dibujar_opciones(const int simbolos[], int cantidad, int y)
{
    int inicio = (ANCHO - (cantidad * 5 - 2)) / 2; //formula para que quede centrado (cada simbolo ocupa 3 y hay 2 de separacion entre simbolos)
    for (int i = 0; i < cantidad; i++) {
        int x = inicio + 5 * i;
        dibujar_simbolo(simbolos[i], x, y);

        if (i == opcion) {
            for (int col = 0; col < 3; col++)
                encender(x + col, y + 6);
        }
    }
}

// muestra un numero centrado donde cada cifra ocupa 3 columnas y deja 1 de separacion
static void dibujar_numero(int numero)
{
    char cifras[16];
    int largo = snprintf(cifras, sizeof(cifras), "%d", numero); //guardo el numero en cifras[] y guardo su largo 
    int x = (ANCHO - (4 * largo - 1)) / 2;

    for (int i = 0; i < largo; i++) {
        dibujar_simbolo(cifras[i] - '0', x + 4 * i, 9); //imprimo el numero 
    }
}

// dibuja la partida con un led por cada cosa del juego
//sirve tanto para el estado inicial como para ir actualizandolo
static void dibujar_partida(const juego_t *j)
{
    encender(j->nave_x, FILA_NAVE);

    for (int fila = 0; fila < ALTO; fila++) {
        for (int col = 0; col < ANCHO; col++) {
            if (j->barreras[fila][col] > 0) { //cuando la casilla de la barrera es 1 prendemos el led de esa
                encender(col, fila);
            }
        }
    }


    for (int fila = 0; fila < FILAS_ALIENS; fila++) {
        for (int col = 0; col < COLS_ALIENS; col++) {

            if (j->aliens[fila][col].vida > 0)
                encender(j->bloque_x + col * SEP_X, j->bloque_y + fila * SEP_Y);

        }
    }

    if (j->ovni.activo) {
        encender(j->ovni.x, FILA_OVNI);
    }


    // un led por vida de derecha a izquierda en la fila de arriba
    for (int i = 0; i < j->vidas && i < LEDS_VIDAS; i++) {
        encender(ANCHO - 1 - i, FILA_VIDAS);
    }
    
    if (j->disparo_nave.activo) {
        encender(j->disparo_nave.x, j->disparo_nave.y);
    } 

    for (int i = 0; i < MAX_DISPAROS_ALIEN; i++) { //como puede haber mas de 1 disparo de alien al mismo tiempo tneemos q mirar todos
        if (j->disparos_alien[i].activo)
            encender(j->disparos_alien[i].x, j->disparos_alien[i].y);
    }
}

int frontend_init(void)
{
    disp_init();
    joy_init();
    disp_clear();
    disp_update();

    for (int y = 0; y < ALTO; y++) {
        for (int x = 0; x < ANCHO; x++)
            mostrado[y][x] = 0; // el display arranca todo apagado
    }

    opcion = eje_x_anterior = eje_y_anterior = boton_anterior = ticks_apretado = 0;

    sonido_iniciar(); // está hecho para que si falla sigue sin audio
    return 0;  
}

void frontend_close(void)
{
    sonido_cerrar();
    disp_clear();
    disp_update();
}


//Para el joystick

// pasa lo que lee un eje a -1, 0 o 1 y lo que cae en la zona muerta se ignora
static int direccion_eje(int valor)
{
    if (valor > UMBRAL)
        return 1;
    if (valor < -UMBRAL)
        return -1;
    return 0;
}

// mueve la opcion un paso sin salirse de las que hay
static int elegir(int actual, int paso, int cantidad)
{
    int siguiente = actual + paso;
    if (siguiente < 0 || siguiente >= cantidad) { //como proteccion para que no se desborde, capaz despues le podemos 
                                                    //poner que pase para el otro lado
        return actual;
    }
    return siguiente;
}

accion_t frontend_leer_accion(const juego_t *j) //la vamos a ir ejecutando en bucle
{
    int accion = ACC_NADA;
    int x, y, boton; 
    joy_update(); // lee el joystick y despues joy_get_coord y joy_get_switch te dan lo leido
    jcoord_t pos = joy_get_coord();
    x = direccion_eje(pos.x);
    y = -direccion_eje(pos.y); // el joystick da y positivo para arriba y en el juego y crece para abajo

    boton = (joy_get_switch() == J_PRESS); //booleana del boton

    // en los menus cuenta el cambio de direccion y no tenerlo inclinado
    // asi si dejas el joystick inclinado no te pasa las opciones a mil
    int paso_x = (x != eje_x_anterior) ? x : 0;
    int paso_y = (y != eje_y_anterior) ? y : 0;

    int pulsado = boton && !boton_anterior; //revisar si funciona

    eje_x_anterior = x;
    eje_y_anterior = y;
    boton_anterior = boton;

    // en la partida contamos cuanto hace que el boton esta apretado sin soltarlo
    if (boton && j->estado == ESTADO_JUGANDO) {
        ticks_apretado++;
    }
    else {
        ticks_apretado = 0;
    }
    
    switch (j->estado) {
        case ESTADO_MENU:
            opcion = elegir(opcion, paso_x, 2);
            if (pulsado) {
                accion = (opcion == 0) ? ACC_ENTER : ACC_SALIR; //actualizo el estado de accion, que es lo que recibe de input flujo juego
            }
            break;

        case ESTADO_JUGANDO:
            // para pausar se mantiene el boton unos segundos (el primer toque igual dispara)
            // o se tira el joystick para abajo sin moverlo a los costados
            if (ticks_apretado >= TICKS_PAUSA || (paso_y == 1 && x == 0)) {
                accion = ACC_PAUSA;
            } else {

                if (x < 0) {
                    accion |= ACC_IZQ; // |= para sumar solo el bit de la accion que detectamos
                }                       // asi podemos disparar e ir a la izquierda al mismo tiempo
                if (x > 0) { 
                    accion |= ACC_DER;
                }
                if (pulsado) {
                    accion |= ACC_DISPARO;
                } 
            }
            break;

        case ESTADO_PAUSA:
            // al pausar queda elegido el triangulo entonces tocar el boton de nuevo reanuda
            // como solo cuenta un toque nuevo hay que soltar el boton que usaste para pausar
            opcion = elegir(opcion, paso_x, 3);
            if (pulsado) {
                const accion_t ordenes[] = {ACC_PAUSA, ACC_REINICIAR, ACC_MENU};
                accion = ordenes[opcion];
            }
            break;

        case ESTADO_GAME_OVER:
            if (pulsado) {
                accion = ACC_ENTER;
            }
            break;

        case ESTADO_SALIR:
            break;
    }

    // si cambiamos de pantalla la que sigue arranca en la primera opcion
    if (accion & (ACC_PAUSA | ACC_MENU | ACC_ENTER | ACC_SALIR | ACC_REINICIAR)) //buscamos bit a bit que acciones seleccionar
        opcion = 0;
    return (accion_t)accion;
}

void frontend_dibujar(const juego_t *j)
{
    const int menu[] = {PLAY, EQUIS};
    const int pausa[] = {PLAY, LETRA_R, EQUIS};
    for (int y = 0; y < ALTO; y++) {
        for (int x = 0; x < ANCHO; x++)
            pantalla[y][x] = 0; // cuadro nuevo en blanco (solo en memoria y el display ni se entera)
    }
    switch (j->estado) {
    case ESTADO_MENU:
        dibujar_opciones(menu, 2, 4);
        break;
    case ESTADO_JUGANDO:
        dibujar_partida(j);
        break;
    case ESTADO_PAUSA:
        dibujar_opciones(pausa, 3, 0);
        dibujar_numero(j->vidas);
        break;
    case ESTADO_GAME_OVER:
        dibujar_simbolo(LETRA_F, 2, 0);
        dibujar_simbolo(LETRA_I, 6, 0);
        dibujar_simbolo(LETRA_N, 10, 0);
        dibujar_numero(j->puntaje);
        break;
    case ESTADO_SALIR:
        break;
    }
    mostrar_pantalla();

    sonido_actualizar(j, &anterior);
    anterior = *j; // copia para comparar en el proximo tick
}

void frontend_esperar(int ms)
{
    struct timespec demora = {ms / 1000, (ms % 1000) * 1000000L};
    nanosleep(&demora, NULL);
}

#endif // PLATAFORMA == PLAT_RPI
