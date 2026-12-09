/* colision.c= todos los choques del juego
 * Logica: cada cosa ocupa una sola celda, entonces dos cosas chocan si estan en la misma
 * celda (mismo x y mismo y)
 */

#include "colision.h"
#include "puntaje.h"

// si el tiro cae en una barrera le saca una vida a esa celda y el tiro desaparece.
// la usan los dos bandos. Devuelve 1 si el tiro se gasto contra la barrera
static int impacto_barrera(juego_t *juego, disparo_t *d)
{
    if (d->x >= 0 && d->x < ANCHO && d->y >= 0 && d->y < ALTO &&
        juego->barreras[d->y][d->x] > 0)
    {
        juego->barreras[d->y][d->x]--;
        d->activo = 0;
        return 1;
    }
    return 0;
}
// si el tiro de la nave choca con algo, lo destruye y desaparece
void colision_disparo_nave(juego_t *juego)
{
    disparo_t *d = &juego->disparo_nave; // atajo para no escribir juego->disparo_nave a cada rato
    int f, c, i;                         // iteradores

    // si no hay tiro o se lo comio una barrera no hay nada mas que ver
    if (!d->activo || impacto_barrera(juego, d))
    {
        return;
    }

    // a ver si le pego a algun alien. La celda de cada alien vivo la sacamos del bloque
    for (f = 0; f < FILAS_ALIENS; f++) //for anudado para recorrer la grilla de aliens
    {
        for (c = 0; c < COLS_ALIENS; c++)
        {
            if (juego->aliens[f][c].vida > 0 &&
                d->x == juego->bloque_x + c * SEP_X &&
                d->y == juego->bloque_y + f * SEP_Y) //si alien esta vivo y el tiro esta en la misma celda que el alien
            {
                juego->aliens[f][c].vida--; //baja la vida del alien
                d->activo = 0; // un tiro rompe una sola cosa
                if (juego->aliens[f][c].vida == 0)
                {
                    juego->aliens_vivos--;
                    puntaje_sumar(juego, puntaje_por_alien(juego->aliens[f][c].tipo)); //si el alien muere, se suma con la fun puntaje_sumar
                }
                return;
            }
        }
    }

    // el ovni, esto solo puede pasar en la fila de arriba
    if (juego->ovni.activo && d->y == FILA_OVNI && d->x == juego->ovni.x)
    {
        juego->ovni.activo = 0;
        juego->contador_ovni = 0; // vuelve a salir en TICKS_OVNI ticks
        d->activo = 0;
        puntaje_sumar(juego, PUNTOS_OVNI);
        return;
    }

    // si choca con un tiro alien se anulan los dos, como pasa en el space invaders original
    for (i = 0; i < MAX_DISPAROS_ALIEN; i++)
    {
        if (juego->disparos_alien[i].activo &&
            juego->disparos_alien[i].x == d->x &&
            juego->disparos_alien[i].y == d->y)
        {
            juego->disparos_alien[i].activo = 0;
            d->activo = 0;
            return;
        }
    }
}
// si un tiro alien choca con la nave, le saca una vida y desaparece
void colisiones_disparos_alien(juego_t *juego)
{
    int i;
    disparo_t *d;

    for (i = 0; i < MAX_DISPAROS_ALIEN; i++) //la macro MAX_DISPAROS_ALIEN define la cantidad de disparos que puede haber en pantalla al mismo tiempo
    {
        d = &juego->disparos_alien[i];

        // si este tiro no existe o pego en una barrera, pasamos al que sigue
        if (!d->activo || impacto_barrera(juego, d))
        {
            continue;
        }

        // llego a la fila de la nave justo en su columna, perdimos una vida
        if (d->y == FILA_NAVE && d->x == juego->nave_x)
        {
            d->activo = 0;
            if (juego->vidas > 0)
            {
                juego->vidas--;
            }
        }
    }
}

// si un alien llega a la fila de la nave se termina la partida, y si pisa una barrera la destruye
void colision_bloque(juego_t *juego)
{
    int f, c; // iteradores
    int x, y; // la celda de cada alien

    for (f = 0; f < FILAS_ALIENS; f++)
    {
        for (c = 0; c < COLS_ALIENS; c++)
        {
            if (juego->aliens[f][c].vida > 0) //los aliens tienen que estar vivos para que puedan chocar con la nave o con las barreras
            {
                x = juego->bloque_x + c * SEP_X;
                y = juego->bloque_y + f * SEP_Y;

                // si un alien llega a la fila de la nave gano la invasion y se termino la partida
                if (y >= FILA_NAVE)
                {
                    juego->vidas = 0;
                }

                // el alien aplasta la barrera que pisa, no importa cuanta vida le quedaba
                if (x >= 0 && x < ANCHO && y >= 0 && y < ALTO)
                {
                    juego->barreras[y][x] = 0;
                }
            }
        }
    }
}
