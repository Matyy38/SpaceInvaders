/*
 * const.h
 * Constantes, tipos y el famoso juego_t que usan todos los modulos.
 *
 * Esto lo acordamos entre los cuatro, si alguien lo toca que avise al grupo!!
 * El back-end lee y escribe el juego_t, los front-ends solo lo leen para dibujar
 */

#ifndef CONST_H
#define CONST_H

#include "plataforma.h"

// ====  GRILLA DE 16 x 16 ======================
// x es la columna (0 es la de la izquierda) e y es la fila (0 es la de arriba)
// usamos el mismo sistema que el display de la raspi asi no hay que andar convirtiendo
#define ANCHO 16
#define ALTO  16

// filas que no cambian nunca
#if PLATAFORMA == PLAT_RPI
#define FILA_OVNI      1          // en la raspi la fila 0 la dejamos para los LEDs de las vidas
#else
#define FILA_OVNI      0          // en la PC el ovni pasa por la de arriba de todo (las vidas estan en la barra)
#endif
#define FILA_NAVE      (ALTO - 1) // la nave siempre abajo de todo
#define FILA_BARRERAS  (ALTO - 4) // donde arrancan las barreras

// ===================== ALIENS =============
// Los aliens van todos juntos en un bloque y ninguno guarda su posicion.
// La sacamos de la esquina del bloque, asi
//   x = bloque_x + columna * SEP_X
//   y = bloque_y + fila * SEP_Y
#define FILAS_ALIENS  4
#define COLS_ALIENS   5
#define SEP_X         2     // cuanto se separa en x un alien del de al lado
#define SEP_Y         1     // y esto entre filas

#define MAX_DISPAROS_ALIEN  3   // nunca hay mas de 3 tiros de aliens al mismo tiempo

// ====================== REGLAS ========
#define TICK_MS          40   // lo que dura un tick, en ms
#define VIDAS_INICIALES  3
#define VIDA_BARRERA     3    // cuantos golpes banca cada celda de barrera
#define PUNTOS_NIVEL     100  // lo que te dan por pasar de nivel
#define PUNTOS_OVNI      100  // y esto por bajar al ovni
#define TICKS_OVNI       220  // cuantos ticks tarda en salir el ovni
#define PASO_OVNI        6    // el ovni avanza una celda cada 6 ticks

// ==== TIPOS ============

// los estados del programa, los maneja flujojuego.c
typedef enum {
    ESTADO_MENU,
    ESTADO_JUGANDO,
    ESTADO_PAUSA,
    ESTADO_GAME_OVER,
    ESTADO_SALIR            // si llegamos aca el main corta el bucle
} estado_t;

// Lo que quiere hacer el jugador. Cada front-end traduce lo suyo (teclado o joystick) a esto.
// Son banderas de bits, cada una en un bit distinto, por eso se pueden juntar con |
// (ACC_IZQ | ACC_DISPARO es moverse a la izq y tirar a la vez) y despues se preguntan
// con &, tipo if (accion & ACC_DISPARO) ...
typedef enum {
    ACC_NADA      = 0,
    ACC_IZQ       = 1 << 0,
    ACC_DER       = 1 << 1,
    ACC_DISPARO   = 1 << 2,
    ACC_PAUSA     = 1 << 3,
    ACC_ENTER     = 1 << 4,
    ACC_SALIR     = 1 << 5,
    ACC_MENU      = 1 << 6,  // cortar la partida y ver el puntaje, o volver al menu
    ACC_REINICIAR = 1 << 7
} accion_t;

// tipos de alien, cada uno da distintos puntos y se dibuja distinto
typedef enum {
    ALIEN_CHICO,    // 30 pts
    ALIEN_MEDIANO,  // 20 pts
    ALIEN_GRANDE    // 10 pts
} tipo_alien_t;

typedef struct {
    tipo_alien_t tipo;
    int vida;               // 0 = muerto
} alien_t;

// lo usamos para el tiro de la nave y para los de los aliens, es el mismo
typedef struct {
    int x;
    int y;
    int activo;             // 1 si esta en pantalla, 0 si no existe
} disparo_t;

// el ovni va siempre por FILA_OVNI, lo unico que cambia es la columna
typedef struct {
    int x;
    int dir;                // +1 va a la derecha, -1 a la izquierda
    int activo;
} ovni_t;

// TODO el estado del juego, junto en un solo lugar
typedef struct {
    estado_t estado;

    // jugador
    int nave_x;                         // la fila siempre es FILA_NAVE
    disparo_t disparo_nave;             // uno solo a la vez
    int vidas;
    int puntaje;
    int nivel;

    // aliens
    alien_t aliens[FILAS_ALIENS][COLS_ALIENS];
    int bloque_x;                       // donde esta el alien [0][0], osea la esquina del bloque
    int bloque_y;
    int bloque_dir;                     // +1 der, -1 izq
    int aliens_vivos;
    disparo_t disparos_alien[MAX_DISPAROS_ALIEN];

    // ovni
    ovni_t ovni;

    // barreras, la vida de cada celda de la grilla (0 = no hay nada)
    int barreras[ALTO][ANCHO];

    // relojes del juego, todos cuentan en ticks
    int ticks_por_paso;                 // cada cuantos ticks se mueve el bloque de aliens
    int contador_ticks;                 // ticks desde el ultimo paso del bloque
    int ticks_nivel;                    // lo que lleva el nivel, con esto vamos acelerando
    int contador_disparo_alien;         // ticks desde que tiro el ultimo alien
    int contador_ovni;                  // hasta que sale el ovni, o hasta su proximo paso
} juego_t;

#endif
