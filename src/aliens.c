/*
 * aliens.c
 * El bloque de aliens. Aca armamos la formacion, la movemos, la vamos acelerando
 * y elegimos que alien dispara.
 * Los choques NO van aca, matar aliens es cosa de colision.c
 */

#include <stdlib.h>
#include "aliens.h"
#define V_INICIAL 16

void aliens_init(juego_t *juego)
{
    int fila, col;     // para recorrer la matriz de aliens
    tipo_alien_t tipo; // que tipo de alien va en cada fila
    int ancho_bloque = (COLS_ALIENS - 1) * SEP_X + 1; // columnas que ocupa el bloque, (5-1)*2+1 = 9

    for (fila = 0; fila < FILAS_ALIENS; fila++)
    {
        // arriba los chicos, abajo los grandes y los medianos en el medio
        if (fila == 0)
        {
            tipo = ALIEN_CHICO;   // estos valen 30
        }
        else if (fila == FILAS_ALIENS - 1)
        {
            tipo = ALIEN_GRANDE;  // los de 10 pts
        }
        else
        {
            tipo = ALIEN_MEDIANO; // 20 pts
        }

        for (col = 0; col < COLS_ALIENS; col++)
        {
            juego->aliens[fila][col].tipo = tipo;
            juego->aliens[fila][col].vida = 1; // se mueren de un tiro
        }
    }

    juego->bloque_x = (ANCHO - ancho_bloque) / 2; // centrado, (16-9)/2 = 3
    juego->bloque_y = FILA_OVNI + 1;              // justo abajo de la fila del ovni
    juego->bloque_dir = 1;                        // arranca para la derecha
    juego->aliens_vivos = FILAS_ALIENS * COLS_ALIENS;
    juego->ticks_por_paso = V_INICIAL; // al principio se mueve cada 16 ticks, despues acelera

    // reseteamos los relojes asi cada nivel arranca de cero
    // y no arrastra nada de la cuenta del anterior
    juego->contador_ticks = 0;
    juego->contador_disparo_alien = 0;
}

// El borde lo marcan los aliens que siguen vivos, los huecos no cuentan
static void mover_bloque(juego_t *juego)
{
    int f, c;           // iteradores
    int x;              // columna donde quedaria cada alien si se mueve
    int toca_borde = 0; // flag, pasa a 1 si algun alien se va de la pantalla

    // vemos donde quedaria cada alien vivo si el bloque avanzara
    for (f = 0; f < FILAS_ALIENS; f++)
    {
        for (c = 0; c < COLS_ALIENS; c++)
        {
            if (juego->aliens[f][c].vida > 0)
            {
                x = juego->bloque_x + c * SEP_X + juego->bloque_dir;
                if (x < 0 || x >= ANCHO)
                {
                    toca_borde = 1;
                }
            }
        }
    }

    if (toca_borde) // toco el borde, bajamos una fila y pegamos la vuelta
    {
        juego->bloque_y++;
        juego->bloque_dir = -juego->bloque_dir;
    }
    else // si no, sigue de costado
    {
        juego->bloque_x += juego->bloque_dir;
    }
}

// Solo dispara el alien vivo mas de abajo de cada columna.
// Sorteamos una de esas columnas y el tiro sale justo abajo del alien
static void crear_disparo(juego_t *juego)
{
    int columnas[COLS_ALIENS]; // columna de cada candidato a disparar
    int filas[COLS_ALIENS];    // y su fila
    int cantidad = 0;          // cuantos candidatos hay
    int libre = -1;            // lugar libre en disparos_alien[], -1 si esta todo ocupado
    int i, f, c, elegido, y;

    // Como mucho hay 3 tiros de aliens a la vez. Recorremos los 3 lugares
    // y nos quedamos con el primero que este libre
    for (i = 0; i < MAX_DISPAROS_ALIEN; i++)
    {
        if (juego->disparos_alien[i].activo == 0 && libre == -1)
        {
            libre = i;
        }
    }

    // si no hay lugar es xq ya hay 3 tiros en pantalla
    // en este tick no dispara nadie y nos vamos
    if (libre == -1)
    {
        return;
    }

    // Hay lugar, asi que buscamos quien puede tirar.
    // Guardamos las posiciones de los candidatos en dos arrays (cantidad hace de indice)
    // y despues con eso sorteamos uno
    for (c = 0; c < COLS_ALIENS; c++)
    {
        for (f = FILAS_ALIENS - 1; f >= 0; f--) // la columna de abajo para arriba
        {
            if (juego->aliens[f][c].vida > 0) // el primero vivo que aparece es el de mas abajo
            {
                y = juego->bloque_y + f * SEP_Y + 1;
                if (y < ALTO) // si el alien ya esta abajo de todo el tiro no tiene donde salir
                {
                    columnas[cantidad] = c;
                    filas[cantidad] = f;
                    cantidad++;
                }
                break; // ya tenemos al de abajo, vamos a la otra columna
            }
        }
    }
    if (cantidad == 0) // no quedo nadie que pueda tirar
    {
        return;
    }

    elegido = rand() % cantidad; // el sorteo

    // le ponemos x e y al tiro nuevo y lo activamos
    juego->disparos_alien[libre].x = juego->bloque_x + columnas[elegido] * SEP_X;
    juego->disparos_alien[libre].y = juego->bloque_y + filas[elegido] * SEP_Y + 1; // el +1 es para que salga de la celda de abajo y no de adentro del alien
    juego->disparos_alien[libre].activo = 1;
}

void aliens_actualizar(juego_t *juego)
{
    int i;
    int velocidad;         // OJO el nombre engaña, es la espera entre pasos. Mas grande = mas lento
    int intervalo_disparo; // cada cuantos ticks tira un alien

    // Se van acelerando con el tiempo que lleva el nivel, con los que vamos matando y con el nivel.
    // Como las divisiones son enteras la velocidad cambia de a saltos
    velocidad = V_INICIAL - juego->ticks_nivel / 500
                  - (FILAS_ALIENS * COLS_ALIENS - juego->aliens_vivos) / 20
                  - (juego->nivel - 1) / 4;
    if (velocidad < 1) // tope, una vez por tick y no mas rapido
    {
        velocidad = 1;
    }
    juego->ticks_por_paso = velocidad;

    // cada ticks_por_paso ticks movemos el bloque y el contador vuelve a 0
    if (juego->aliens_vivos > 0)
    {
        juego->contador_ticks++;
        if (juego->contador_ticks >= juego->ticks_por_paso)
        {
            mover_bloque(juego);
            juego->contador_ticks = 0;
        }
    }

    // los tiros que ya estaban bajan una fila, si se salen de la pantalla chau
    for (i = 0; i < MAX_DISPAROS_ALIEN; i++)
    {
        if (juego->disparos_alien[i].activo)
        {
            juego->disparos_alien[i].y++;
            if (juego->disparos_alien[i].y >= ALTO)
            {
                juego->disparos_alien[i].activo = 0;
            }
        }
    }

    // el intervalo baja 2 ticks por nivel hasta un minimo de 8
    intervalo_disparo = 18 - (juego->nivel - 1) * 2;
    if (intervalo_disparo < 8)
    {
        intervalo_disparo = 8;
    }

    // cuando se cumple disparamos y volvemos a contar
    juego->contador_disparo_alien++;
    if (juego->contador_disparo_alien >= intervalo_disparo)
    {
        crear_disparo(juego);
        juego->contador_disparo_alien = 0;
    }
}
