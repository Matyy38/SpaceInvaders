/*
 * Se elige al compilar, con el preprocesador. No hay que tocar ningun archivo ni pasarle
 * nada al programa cuando corre, que en la Raspberry arranca solo y sin terminal.
 * Como sale PLATAFORMA:
 *   primero, si compilamos con  -DPLATAFORMA=PLAT_xxx  se usa esa (para probar viene joya)
 *   y si no se detecta sola. Linux en un ARM es la Raspberry, cualquier otra cosa es la PC
 */
//utilizamos el preprocesador para definir la plataforma en la que estamos compilando, para poder usar las funciones de cada una de ellas
#ifndef PLATAFORMA_H
#define PLATAFORMA_H

// tienen que ser numeros distintos xq el #if compara numeros
#define PLAT_PC        1
#define PLAT_RPI       2

#ifndef PLATAFORMA
    #if defined(__linux__) && (defined(__arm__) || defined(__aarch64__)) // si es linux y es arm o aarch64, es la raspberry
        #define PLATAFORMA PLAT_RPI
    #else
        #define PLATAFORMA PLAT_PC //cualquier otra cosa es la pc
    #endif
#endif

#if PLATAFORMA != PLAT_PC && PLATAFORMA != PLAT_RPI //si llega a que no es ninguna de las dos plataformas, tira error
    #error Plataforma no valida
#endif

#endif
