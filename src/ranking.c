// manejo de los mejores puntajes del juego
// guardamos el nombre y puntaje de cada jugador en un archivo de texto
// el ranking solo esta disponible en la computadora

#include "plataforma.h"

#if PLATAFORMA == PLAT_PC

#include <stdio.h>
#include <string.h>
#include "ranking.h"

#define ARCHIVO_RANKING "top10.txt"

void cargar_top10(top10_t *ranking)
{
    FILE *f;

    ranking->cantidad = 0;

    f = fopen(ARCHIVO_RANKING, "r");

    // si no se pudo abrir el archivo, dejamos el ranking vacio
    if (f == NULL)
    {
        return;
    }

    // leemos los nombres y puntajes hasta llenar el ranking o llegar al final del archivo
    while (ranking->cantidad < MAX_TOP10 &&
           fscanf(f, "%3s %d", ranking->lista[ranking->cantidad].nombre,
                  &ranking->lista[ranking->cantidad].puntaje) == 2)
    {
        ranking->cantidad++;
    }

    fclose(f);
}

// guarda los puntajes actuales en el archivo
static void guardar_top10(const top10_t *ranking)
{
    FILE *f = fopen(ARCHIVO_RANKING, "w"); // con "w" se borra lo que habia y se escribe todo de nuevo
    int i;

    // verificamos que se haya abierto correctamente
    if (f == NULL)
    {
        return; // si no se pudo abrir no guardamos nada y listo
    }

    // escribimos el nombre y puntaje de cada jugador
    for (i = 0; i < ranking->cantidad; i++)
    {
        fprintf(f, "%s %d\n", ranking->lista[i].nombre, ranking->lista[i].puntaje);
    }

    fclose(f); // cerramos el archivo
}

int es_top10(const top10_t *ranking, int puntaje)
{
    if (ranking->cantidad < MAX_TOP10)
    {
        return 1; // si hay lugar, el puntaje entra directamente
    }
    // si el ranking esta lleno, el puntaje debe superar al ultimo
    return (puntaje > ranking->lista[ranking->cantidad - 1].puntaje);
}

int agregar_top10(top10_t *ranking, const char *nombre, int puntaje)
{
    int i;
    int pos = -1; // posicion del nuevo puntaje

    // verificamos si el puntaje puede entrar en el ranking
    if (!es_top10(ranking, puntaje))
    {
        return 0;
    }
    
    // buscamos el primer puntaje menor al nuevo
    for (i = 0; i < ranking->cantidad; i++)
    {
        if (puntaje > ranking->lista[i].puntaje)
        {
            pos = i;
            break;
        }
    }

    // si no supera a ningun puntaje pero hay lugar, lo agregamos al final
    if (pos == -1 && ranking->cantidad < MAX_TOP10)
    {
        pos = ranking->cantidad;
    }

    // desplazamos los puntajes para hacer lugar al nuevo
    // si el ranking esta lleno, se pierde el ultimo puntaje
    for (i = (ranking->cantidad < MAX_TOP10 ? ranking->cantidad : MAX_TOP10 - 1); i > pos; i--)
    {
        ranking->lista[i] = ranking->lista[i - 1];
    }

    // copiamos el nombre respetando su longitud maxima
    strncpy(ranking->lista[pos].nombre, nombre, LARGO_NOMBRE - 1);
    ranking->lista[pos].nombre[LARGO_NOMBRE - 1] = '\0';    // agregamos el caracter nulo al final
    ranking->lista[pos].puntaje = puntaje;

    // aumentamos la cantidad de puntajes si todavia hay lugar
    if (ranking->cantidad < MAX_TOP10)
    {
        ranking->cantidad++;
    }

    // guardamos el ranking actualizado
    guardar_top10(ranking);
    return 1;
}

#endif
