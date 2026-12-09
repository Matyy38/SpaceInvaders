// estructuras y funciones para manejar los mejores puntajes del juego
// el ranking solo se utiliza en la computadora

#ifndef RANKING_H
#define RANKING_H

#define MAX_TOP10 10
#define LARGO_NOMBRE 4 // tres caracteres para el nombre y uno para el caracter nulo

// estructura que guarda el nombre y puntaje de un jugador
typedef struct {
    char nombre[LARGO_NOMBRE];
    int puntaje;
} registro_top10_t;

// estructura que guarda los puntajes ordenados de mayor a menor
typedef struct {
    registro_top10_t lista[MAX_TOP10];
    int cantidad;  // cantidad de puntajes guardados
} top10_t;

// carga los puntajes guardados en el archivo
void cargar_top10(top10_t *ranking);

// verifica si un puntaje puede entrar en el ranking
int es_top10(const top10_t *ranking, int puntaje);

// agrega un nuevo puntaje al ranking
int agregar_top10(top10_t *ranking, const char *nombre, int puntaje);

#endif
