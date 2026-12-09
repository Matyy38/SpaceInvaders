# Space Invaders

Trabajo práctico final: un *shoot 'em up* de invasores escrito en C, que corre en **dos plataformas con el mismo código**:

- **PC (Linux)**: ventana gráfica con [Allegro 5](https://liballeg.org/), teclado, sonido y tabla de récords.
- **Raspberry Pi**: display de LEDs de 16×16 y joystick (drivers de la cátedra), con sonido por SDL2.

La plataforma se elige sola al compilar: `plataforma.h` detecta si se está compilando en Linux sobre ARM (Raspberry) o en cualquier otra cosa (PC), y según eso se compila `allegro.c` o `raspy.c`. El back-end y el `main.c` no tienen ni un `#if` de plataforma.

<p align="center">
  <img src="imagenes/menu.png" alt="Menú principal de la versión PC" width="420">
</p>

## Features

**Jugabilidad**

- Grilla lógica de 16×16 celdas, la misma en las dos plataformas (en la Raspberry cada celda es un LED).
- Bloque de 20 aliens (4 filas × 5 columnas) de tres tipos: los de arriba valen 30 puntos, los del medio 20 y los de abajo 10.
- El bloque se mueve de costado, baja una fila al tocar el borde y **acelera** con el tiempo del nivel, con los aliens que vas matando y con el nivel.
- Solo dispara el alien vivo más bajo de cada columna, sorteado al azar. Hasta 3 disparos enemigos a la vez, y la frecuencia sube con el nivel.
- **Ovni** que cruza la fila de arriba cada tanto, desde un borde al azar (100 puntos).
- 4 **barreras** destructibles: cada celda aguanta 3 golpes de cualquiera de los dos bandos, y los aliens las aplastan al pasar por encima.
- Tu disparo y uno enemigo se anulan si chocan.
- Pasar de nivel da **+1 vida y 100 puntos**. Se arranca con 3 vidas.
- La partida termina al quedarte sin vidas o si un alien llega a la fila de la nave.

**Flujo del programa**

- Máquina de estados: menú → jugando ⇄ pausa → fin de partida → menú.
- Pausa, reinicio rápido y abandono de partida desde cualquier pantalla de juego.

**Versión PC (Allegro)**

- Ventana de 640×696 px con sprites pixel-art de 8×8, barra superior con puntaje, nivel y vidas.
- Las barreras se dibujan en franjas que van desapareciendo con cada golpe.
- **Top 10** de puntajes guardado en `top10.txt`: al entrar en el ranking escribís tus iniciales (3 letras).
- Controles: `A`/`D` o flechas para moverse, `Espacio` dispara, `P` pausa, `R` reinicia, `Enter` confirma, `Esc` termina la partida / sale.

**Versión Raspberry Pi**

- Cada elemento del juego prende un LED. La fila de arriba muestra las vidas.
- Menús con íconos propios (fuente de 3×5 hecha a mano): jugar, reiniciar, salir.
- El puntaje y las vidas se muestran como números en el display.
- Joystick con zona muerta. El botón dispara; mantenerlo 2 segundos (o tirar el joystick para abajo) pausa.
- Sólo se redibujan los LEDs que cambian, para que el display no parpadee.

**Sonido (las dos plataformas)**

- Efectos de disparo, impacto, explosión, los dos "pasos" alternados del bloque y el ovni (los `.wav` de `sonidos/`).
- Si falta un archivo o no hay audio, el juego sigue funcionando en silencio.

## Instalación en Linux

Las dependencias de Allegro (Debian, Ubuntu, Mint y derivados):

```bash
sudo apt update
sudo apt install build-essential liballegro5-dev liballegro-audio5-dev liballegro-acodec5-dev
```

Los addons de fuente y primitivas ya vienen dentro de `liballegro5-dev`.

Después, desde la raíz del repo:

```bash
make          # compila la versión de PC
./tpf         # hay que correrlo desde la raíz, ahí están sonidos/ y top10.txt
```

### Raspberry Pi

En la Raspberry no hace falta Allegro, pero sí SDL2 y los drivers de la cátedra, que **no están en el repositorio**: hay que copiar `disdrv.h`, `disdrv.o`, `joydrv.h`, `joydrv.o`, `audio.h` y `libAudioSDL2.o` a la carpeta `drivers/`.

```bash
sudo apt install build-essential libsdl2-dev
make clean    # siempre al cambiar de plataforma
make raspi
./tpf
```

## Estructura del proyecto

| Archivo | Qué hace |
|---|---|
| `src/main.c` | Bucle principal: dibujar, leer la acción, actualizar el estado y esperar un tick (40 ms). Es igual para las dos plataformas. |
| `src/const.h` | Constantes del juego (grilla, reglas, tiempos) y los tipos compartidos, entre ellos `juego_t`, que guarda todo el estado. |
| `src/plataforma.h` | Detecta en tiempo de compilación si es PC o Raspberry (o se fuerza con `-DPLATAFORMA=...`). |
| `src/frontend.h` | El "contrato" de la interfaz: las 5 funciones que cada plataforma tiene que implementar. |
| `src/flujojuego.c/.h` | Máquina de estados del programa (menú, jugando, pausa, fin, salir). |
| `src/juego.c/.h` | Corazón del back-end: arma partidas y niveles y, en cada tick, actualiza los módulos en el orden correcto. |
| `src/jugador.c/.h` | Movimiento de la nave y su disparo. |
| `src/aliens.c/.h` | Formación, movimiento y aceleración del bloque de aliens, y quién dispara. |
| `src/barreras.c/.h` | Arma las 4 barreras al empezar cada nivel. |
| `src/colision.c/.h` | Todos los choques: tiros contra aliens, ovni, barreras, nave y otros tiros; aliens que llegan abajo. |
| `src/ovni.c/.h` | Aparición y recorrido del ovni. |
| `src/puntaje.c/.h` | Puntos por tipo de alien y suma de puntaje. |
| `src/ranking.c/.h` | Top 10: carga, guarda e inserta récords en `top10.txt` (solo PC). |
| `src/sonido.c/.h` | Efectos de sonido. Compara el estado con el del tick anterior para saber qué sonar; usa Allegro en la PC y la biblioteca de audio de la cátedra en la Raspberry. |
| `src/allegro.c` | Interfaz de PC: ventana, teclado, sprites, menús y pantalla de récords. |
| `src/raspy.c` | Interfaz de Raspberry Pi: display de LEDs 16×16, joystick y menús con íconos. |
| `sonidos/` | Los efectos de sonido en `.wav`. |
| `imagenes/` | Capturas que usa este README. |
| `top10.txt` | Tabla de récords (`NOM puntaje`, uno por línea). |
| `drivers/` | Drivers de la cátedra para la Raspberry (no se suben al repo). |
| `Makefile` | `make` compila para PC, `make raspi` para Raspberry, `make clean` limpia. |

## Capturas

Versión PC (Allegro).

<p align="center">
  <img src="imagenes/partida.png" alt="Comienzo de una partida, con el bloque de aliens y las cuatro barreras" width="45%">
  <img src="imagenes/ovni.png" alt="Partida avanzada con el ovni cruzando arriba y las barreras dañadas" width="45%">
</p>
<p align="center">
  <em>Izquierda: arranque del nivel. Derecha: el ovni cruzando y las barreras ya golpeadas.</em>
</p>

<p align="center">
  <img src="imagenes/top10.png" alt="Pantalla de fin de partida con la tabla Top 10" width="45%">
</p>
<p align="center">
  <em>Fin de partida con el Top 10.</em>
</p>

## Autores

- Matías Bélico
- Gigliola Costantini Sforza
- Martin Sakurai
- Santino Güercio
