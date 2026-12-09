// interfaz del juego para la computadora
// se encarga de dibujar el juego, leer el teclado y mostrar el ranking
// utiliza la biblioteca allegro y no modifica directamente el estado del juego

#include "plataforma.h"

// este modulo solo se compila para la computadora
#if PLATAFORMA == PLAT_PC

#include <stdio.h>
#include <allegro5/allegro.h>            // ventana, teclado y eventos
#include <allegro5/allegro_primitives.h> // dibujo de figuras geometricas
#include <allegro5/allegro_font.h>       // dibujo de texto
#include "frontend.h"
#include "ranking.h"
#include "sonido.h"

// dimensiones de la ventana y la grilla
#define CELDA          40
#define MARGEN_SUP     56
#define ANCHO_VENTANA  (ANCHO * CELDA)
#define ALTO_VENTANA   (MARGEN_SUP + ALTO * CELDA)

// dimensiones de los dibujos y sus pixeles
#define ANCHO_SPRITE   8
#define ALTO_SPRITE    8
#define PIX            4

// margenes y separaciones de las franjas de las barreras
#define MARGEN_BARRERA      1
#define SEPARACION_FRANJAS  2

// definimos los colores que vamos a utilizar
#define BLANCO al_map_rgb(255, 255, 255)
#define NEGRO  al_map_rgb(0, 0, 0)

// dibujos de los elementos del juego

// cada letra equis representa un pixel que debemos dibujar
// guardamos un dibujo distinto para cada tipo de alien
static const char SPRITES_ALIEN[3][ALTO_SPRITE][ANCHO_SPRITE + 1] = {
    {
        "...XX...",
        "..XXXX..",
        ".XXXXXX.",
        "XX.XX.XX",
        "XXXXXXXX",
        "..X..X..",
        ".X.XX.X.",
        "X.X..X.X"
    },
    {
        "X..XX..X",
        "X.XXXX.X",
        "XXXXXXXX",
        "XX.XX.XX",
        "XXXXXXXX",
        ".XXXXXX.",
        "..X..X..",
        ".X....X."
    },
    {
        "..XXXX..",
        ".XXXXXX.",
        "XXXXXXXX",
        "XX.XX.XX",
        "XXXXXXXX",
        "..X..X..",
        ".X.XX.X.",
        "XX....XX"
    }
};

// dibujo de la nave del jugador
static const char SPRITE_NAVE[ALTO_SPRITE][ANCHO_SPRITE + 1] = {
    "...XX...",
    "...XX...",
    "..XXXX..",
    ".XXXXXX.",
    "XXXXXXXX",
    "XXXXXXXX",
    "XXXXXXXX",
    "........"
};

// dibujo de la nave nodriza
static const char SPRITE_OVNI[ALTO_SPRITE][ANCHO_SPRITE + 1] = {
    "........",
    "..XXXX..",
    ".XXXXXX.",
    "XX.XX.XX",
    "XXXXXXXX",
    "..X..X..",
    "........",
    "........"
};

// variables de la interfaz

static ALLEGRO_DISPLAY *ventana = NULL;  // ventana del juego
static ALLEGRO_EVENT_QUEUE *cola = NULL; // cola donde se guardan los eventos
static ALLEGRO_FONT *fuente = NULL;      // fuente del texto

static top10_t ranking;                // tabla de mejores puntajes
static int escribiendo_nombre = 0;     // indica si el jugador esta ingresando su nombre
static char nombre[LARGO_NOMBRE] = ""; // nombre que ingresa el jugador
static int letras = 0;                 // cantidad de letras ingresadas

static juego_t anterior; // guarda el estado anterior del juego

// funciones auxiliares para dibujar

// convierte una columna de la grilla a una posicion en pixeles
static float pixel_x(int x)
{
    return (float)(x * CELDA);
}

// convierte una fila a una posicion en pixeles, teniendo en cuenta el margen superior
static float pixel_y(int y)
{
    return (float)(MARGEN_SUP + y * CELDA);
}

// dibuja un sprite a partir de su esquina superior izquierda
static void dibujar_sprite(const char sprite[ALTO_SPRITE][ANCHO_SPRITE + 1], float x, float y)
{
    int fila, col;

    // recorremos las filas y columnas del dibujo
    for (fila = 0; fila < ALTO_SPRITE; fila++)
    {
        for (col = 0; col < ANCHO_SPRITE; col++)
        {
            if (sprite[fila][col] == 'X')
            {
                // dibujamos un cuadrado blanco en la posicion correspondiente
                al_draw_filled_rectangle(x + col * PIX, y + fila * PIX,
                                         x + (col + 1) * PIX, y + (fila + 1) * PIX,
                                         BLANCO);
            }
        }
    }
}

// dibuja un sprite en el centro de una celda
static void dibujar_sprite_en_celda(const char sprite[ALTO_SPRITE][ANCHO_SPRITE + 1], int cx, int cy)
{
    float margen = (CELDA - ANCHO_SPRITE * PIX) / 2.0f; // calculamos el espacio a cada lado del dibujo

    dibujar_sprite(sprite, pixel_x(cx) + margen, pixel_y(cy) + margen);
}

// dibuja un texto con el tamaño indicado
static void dibujar_texto(float x, float y, float escala, const char *texto)
{
    ALLEGRO_TRANSFORM zoom; // permite cambiar la escala del dibujo

    // aplicamos la escala deseada
    al_identity_transform(&zoom);
    al_scale_transform(&zoom, escala, escala);
    al_use_transform(&zoom);
    al_draw_text(fuente, BLANCO, x / escala, y / escala, ALLEGRO_ALIGN_LEFT, texto); // ajustamos las coordenadas para mantener la posicion del texto

    al_identity_transform(&zoom); // volvemos a la escala original
    al_use_transform(&zoom);
}

// dibuja un texto centrado horizontalmente en la ventana
static void dibujar_texto_centrado(float y, float escala, const char *texto)
{
    float ancho = al_get_text_width(fuente, texto) * escala; // calculamos el ancho del texto

    dibujar_texto((ANCHO_VENTANA - ancho) / 2.0f, y, escala, texto);
}

// funciones para dibujar la partida

// muestra el puntaje, el nivel y las vidas en la parte superior
static void dibujar_barra_superior(const juego_t *juego)
{
    char texto[32];
    float ancho;

    snprintf(texto, sizeof(texto), "PUNTAJE %06d", juego->puntaje); // armamos el texto del puntaje
    dibujar_texto(12, 18, 2, texto);

    snprintf(texto, sizeof(texto), "NIVEL %d", juego->nivel);
    dibujar_texto_centrado(18, 2, texto);

    // calculamos el ancho del texto para ubicar las vidas a la derecha
    snprintf(texto, sizeof(texto), "VIDAS %d", juego->vidas);
    ancho = al_get_text_width(fuente, texto) * 2.0f;
    dibujar_texto(ANCHO_VENTANA - ancho - 12, 18, 2, texto);

    al_draw_line(0, MARGEN_SUP - 2, ANCHO_VENTANA, MARGEN_SUP - 2, BLANCO, 2); // separa la barra superior de la grilla
}

// dibuja las barreras segun la vida restante de cada celda
static void dibujar_barreras(const juego_t *juego)
{
    int x, y;
    int vida;   // cantidad de golpes que puede recibir la celda
    int franja; // indice de la franja
    float x1, y1, x2, y2;

    // calculamos la altura de cada franja teniendo en cuenta los margenes
    float alto_franja = (CELDA - 2 * MARGEN_BARRERA - (VIDA_BARRERA - 1) * SEPARACION_FRANJAS)
                        / (float)VIDA_BARRERA;

    // recorremos todas las celdas de la grilla
    for (y = 0; y < ALTO; y++)
    {
        for (x = 0; x < ANCHO; x++)
        {
            vida = juego->barreras[y][x];

            // solo dibujamos las celdas que todavia tienen vida
            if (vida > 0)
            {
                for (franja = 0; franja < VIDA_BARRERA; franja++)
                {
                    // dibujamos las franjas restantes, las primeras desaparecen con cada golpe
                    if (franja >= VIDA_BARRERA - vida)
                    {
                        // calculamos las coordenadas de la franja
                        x1 = pixel_x(x) + MARGEN_BARRERA;
                        x2 = pixel_x(x) + CELDA - MARGEN_BARRERA;
                        y1 = pixel_y(y) + MARGEN_BARRERA + franja * (alto_franja + SEPARACION_FRANJAS);
                        y2 = y1 + alto_franja;
                        al_draw_filled_rectangle(x1, y1, x2, y2, BLANCO);
                    }
                }
            }
        }
    }
}

// dibuja los aliens que siguen vivos
static void dibujar_aliens(const juego_t *juego)
{
    int fila, col;
    tipo_alien_t tipo;

    // recorremos la matriz de aliens
    for (fila = 0; fila < FILAS_ALIENS; fila++)
    {
        for (col = 0; col < COLS_ALIENS; col++)
        {
            if (juego->aliens[fila][col].vida > 0)
            {
                // obtenemos el tipo de alien para elegir su dibujo
                tipo = juego->aliens[fila][col].tipo;
                dibujar_sprite_en_celda(SPRITES_ALIEN[tipo],
                                        juego->bloque_x + col * SEP_X,
                                        juego->bloque_y + fila * SEP_Y);
            }
        }
    }
}

// dibuja un disparo como un rectangulo en el centro de su celda
static void dibujar_disparo(const disparo_t *disparo)
{
    // calculamos las coordenadas del centro de la celda
    float cx = pixel_x(disparo->x) + CELDA / 2.0f;
    float cy = pixel_y(disparo->y) + CELDA / 2.0f;

    al_draw_filled_rectangle(cx - 3, cy - 12, cx + 3, cy + 12, BLANCO);
}

// dibuja todos los elementos de la partida
static void dibujar_partida(const juego_t *juego)
{
    int i;

    dibujar_barra_superior(juego);
    dibujar_barreras(juego);
    dibujar_aliens(juego);

    // dibujamos la nave nodriza si esta activa
    if (juego->ovni.activo)
    {
        dibujar_sprite_en_celda(SPRITE_OVNI, juego->ovni.x, FILA_OVNI);
    }

    // dibujamos el disparo del jugador si esta activo
    if (juego->disparo_nave.activo)
    {
        dibujar_disparo(&juego->disparo_nave);
    }

    // recorremos los disparos de los aliens y dibujamos los activos
    for (i = 0; i < MAX_DISPAROS_ALIEN; i++)
    {
        if (juego->disparos_alien[i].activo)
        {
            dibujar_disparo(&juego->disparos_alien[i]);
        }
    }

    // dibujamos la nave del jugador
    dibujar_sprite_en_celda(SPRITE_NAVE, juego->nave_x, FILA_NAVE);

    al_draw_line(0, ALTO_VENTANA - 2, ANCHO_VENTANA, ALTO_VENTANA - 2, BLANCO, 2); // linea inferior de la grilla
}

// funciones para dibujar el menu, la pausa y el fin de partida

// muestra el titulo y los controles del juego
static void dibujar_menu(void)
{
    char texto[32];

    dibujar_texto_centrado(220, 5, "SPACE INVADERS");
    dibujar_texto_centrado(340, 2, "ENTER JUGAR - ESC SALIR");
    dibujar_texto_centrado(380, 2, "A/D O FLECHAS - ESPACIO DISPARA");
    dibujar_texto_centrado(410, 2, "P PAUSA - R REINICIA - ESC FIN");

    if (ranking.cantidad > 0) // mostramos el mejor puntaje si hay alguno guardado
    {
        snprintf(texto, sizeof(texto), "RECORD: %s %d", ranking.lista[0].nombre, ranking.lista[0].puntaje);
        dibujar_texto_centrado(480, 2, texto);
    }
}

// muestra la pantalla de pausa y sus opciones
static void dibujar_pausa(void)
{
    dibujar_texto_centrado(280, 5, "PAUSA");
    dibujar_texto_centrado(360, 2, "P PARA CONTINUAR");
    dibujar_texto_centrado(400, 2, "R REINICIA - ESC FIN");
}

// dibuja la tabla de mejores puntajes
static void dibujar_tabla_top10(float y)
{
    char texto[32];
    int i;

    dibujar_texto_centrado(y, 2, "TOP 10");

    // mostramos un mensaje si el ranking esta vacio
    if (ranking.cantidad == 0)
    {
        dibujar_texto_centrado(y + 35, 2, "TODAVIA NO HAY RECORDS");
        return;
    }

    // recorremos los puntajes guardados
    for (i = 0; i < ranking.cantidad; i++)
    {
        // armamos el texto de cada registro para mantener las columnas alineadas
        snprintf(texto, sizeof(texto), "%2d. %-3s %6d", i + 1, ranking.lista[i].nombre, ranking.lista[i].puntaje);
        dibujar_texto_centrado(y + 35 + i * 28, 2, texto);
    }
}

// muestra el puntaje final, el ranking y las opciones disponibles
static void dibujar_fin(const juego_t *juego)
{
    char texto[32];
    int i;

    dibujar_texto_centrado(50, 4, "FIN DE PARTIDA");

    snprintf(texto, sizeof(texto), "PUNTAJE %06d", juego->puntaje);
    dibujar_texto_centrado(110, 2, texto);

    // si el puntaje entra en el ranking y se esta ingresando el nombre
    if (escribiendo_nombre)
    {
        dibujar_texto_centrado(160, 2, "NUEVO RECORD! ESCRIBI TU NOMBRE");

        // mostramos las letras ingresadas y un guion bajo por cada letra faltante
        for (i = 0; i < LARGO_NOMBRE - 1; i++)
        {
            if (i < letras)
            {
                texto[i * 2] = nombre[i];
            }
            else
            {
                texto[i * 2] = '_';
            }
            texto[i * 2 + 1] = ' '; // separamos las letras con espacios
        }
        texto[(LARGO_NOMBRE - 1) * 2 - 1] = '\0'; // reemplazamos el ultimo espacio por el caracter nulo
        dibujar_texto_centrado(200, 4, texto);

        dibujar_texto_centrado(250, 2, "ENTER GUARDA - BORRAR CORRIGE");
        dibujar_texto_centrado(275, 2, "ESC VUELVE AL MENU SIN GUARDAR");
    }
    else
    {
        // mostramos las opciones cuando no se esta ingresando un nombre
        dibujar_texto_centrado(650, 2, "R REINICIA - ENTER O ESC MENU");
    }

    dibujar_tabla_top10(320);
}

// Funcion qye arma la imagen a mostrar entera según el estado y por tick. Todavia no se ve: se muestra con al_flip_display
static void dibujar_escena(const juego_t *juego)
{
    al_clear_to_color(NEGRO); // borramos el tick anterior

    switch (juego->estado)
    {
        case ESTADO_MENU: 
            dibujar_menu();
            break;
        case ESTADO_JUGANDO:
            dibujar_partida(juego);
            break;
        case ESTADO_PAUSA:
            dibujar_pausa();
            break;
        case ESTADO_GAME_OVER:
            dibujar_fin(juego);
            break;
        default: // si no hay nada que dibujar, salimos del switch-case.
            break;
    }
}

// ============ TOP 10 =====

// Funcion que se llama una sola vez, cuando termina la partida. Si el puntaje entra al top 10 le pedimos el nombre (3 letras).
static void empezar_fin_de_partida(int puntaje)
{
    letras = 0;
    nombre[0] = '\0'; // iniciamos con el string vacio

    if (puntaje > 0 && es_top10(&ranking, puntaje)) // si entra al top 10, levantamos la flag escribiendo_nombre y las teclas ya no son acciones en el menu, sino que sirven para escribir 
    {
        escribiendo_nombre = 1;
    }
    else
    {
        escribiendo_nombre = 0;
    }
}

// Funcion que maneja una tecla mientras el jugador escribe su nombre. Devuelve la acción para el juego.
static int tecla_nombre(int tecla, int puntaje)
{
    if (tecla >= ALLEGRO_KEY_A && tecla <= ALLEGRO_KEY_Z) // si el usuario escribio una letra
    {
        
        if (letras < LARGO_NOMBRE - 1) // si todavia queda espacio para escribir letras (si la cantidad de letras escritas es menor a 3)
        {
            nombre[letras] = 'A' + (tecla - ALLEGRO_KEY_A); //obtenemos la letra que escribio el usuario
            letras++; //aumentamos el indice para colocar el terminador.
            nombre[letras] = '\0';
        }
    }
    else if (tecla == ALLEGRO_KEY_BACKSPACE) // si el usuario borra la ultima letra
    {
        if (letras > 0) // si hay alguna letra parta borrar...
        {
            letras--; // disminuye el indice
            nombre[letras] = '\0'; // coloca en su lugar el terminador
        }
    }
    else if (tecla == ALLEGRO_KEY_ENTER) // Si el usuario termino de escribir su nombre (si apreto enter)
    {
        if (letras > 0) // si por lo menos escribio una letra
        {
            agregar_top10(&ranking, nombre, puntaje); // agregamos el record al top 10 (lo guarda en top10.txt)
            escribiendo_nombre = 0; // ahora las teclas del teclado dejan de escribir caracteres y vuelven a ser comandos en el juego
        }
    }
    else if (tecla == ALLEGRO_KEY_ESCAPE) // Si el usuario presiona ESC, no guarda nada y vuelve al menú sin guardar el record
    {
        escribiendo_nombre = 0;
        return ACC_MENU; 
    }

    return ACC_NADA; // devolvemos ACC_NADA ya que escribir no mueve nada dentro del juego
}

//Funciones del frontend.h, como estamos en allegro, su codigo fuente es para PC.

//Funcion que prepara todos los elementos que vamos a utilizar de Allegro. Devuelve 0 si estuvo todo bien y 1 si algo fallo
int frontend_init(void)
{
    if (!al_init()) // arranca Allegro
    {
        return 1;
    }
    if (!al_install_keyboard()) //inicializamos el teclado
    {
        return 1;
    }
    if (!al_init_primitives_addon()) // addon para rectángulos y líneas
    {
        return 1;
    }
    al_init_font_addon(); // addon para texto

    ventana = al_create_display(ANCHO_VENTANA, ALTO_VENTANA); // creamos la ventana en donde se va a correr el juego (640x696)
    if (ventana == NULL) // al ser un puntero, chequeamos que no sea NULL
    {
        return 1;
    }
    al_set_window_title(ventana, "Space Invaders");

    fuente = al_create_builtin_font(); // utilizamos la letra (font) que ya viene con Allegro, 
    cola = al_create_event_queue(); // cola de eventos que se van sumando a medida que ocurren eventos en el juego
    if (fuente == NULL || cola == NULL)
    {
        frontend_close(); // liberamos los recursos que se llegaron a crear
        return 1;
    }

    // la cola recibe los eventos de la que ocurren en la ventana y los del teclado
    al_register_event_source(cola, al_get_display_event_source(ventana));
    al_register_event_source(cola, al_get_keyboard_event_source());

    sonido_iniciar();      
    cargar_top10(&ranking);

    return 0;
}

// Funcion que libera todos los recursos creados por frontend_init
void frontend_close(void)
{
    sonido_cerrar();

    // todo lo que se crea con al_create se libera con su al_destroy_
    // si es distinto de NULL, quiere decir que es un recurso que en algun momento se creo
    //una vez destruido lo volvemos a NULL
    if (cola != NULL)
    {
        al_destroy_event_queue(cola);
        cola = NULL;
    }
    if (fuente != NULL)
    {
        al_destroy_font(fuente);
        fuente = NULL;
    }
    if (ventana != NULL)
    {
        al_destroy_display(ventana);
        ventana = NULL;
    }
}

// Funcion que traduce una tecla presionada a la acción que le corresponde
static int tecla_a_accion(int tecla)
{
    switch (tecla)
    {
        case ALLEGRO_KEY_LEFT: // como las flechas y las teclas AD hacen lo mismo (mueven a la nave horizontalemtne, ya sea hacia la derecha o hacia la izquierda), en ambos casos devuelven lo mismo
        case ALLEGRO_KEY_A:
            return ACC_IZQ;
        case ALLEGRO_KEY_RIGHT:
        case ALLEGRO_KEY_D:
            return ACC_DER;
        case ALLEGRO_KEY_SPACE: // la barra espaciadora es un disparo
            return ACC_DISPARO;
        case ALLEGRO_KEY_P: // la P pone en pausa el juego
            return ACC_PAUSA;
        case ALLEGRO_KEY_ENTER: // enter es confirmacion
            return ACC_ENTER;
        case ALLEGRO_KEY_ESCAPE: // ESC sirve para volver al menu
            return ACC_MENU;
        case ALLEGRO_KEY_R: // R reinicia
            return ACC_REINICIAR;
        default:
            return ACC_NADA; // si no ocurrio nada de lo anterior, entonces el jugador no hizo nada en el juego
    }
}

//Funcion que lee el teclado y devuelve lo que quiere hacer el jugador en ese tick
accion_t frontend_leer_accion(const juego_t *juego)
{
    ALLEGRO_EVENT evento;
    ALLEGRO_KEYBOARD_STATE teclado; // una foto de qué teclas están apretadas en este momento
    int acciones = ACC_NADA;        // acá juntamos con | las acciones de este tick

    // los eventos desde el tick anterior. Sirven para las teclas de un toque (pausa, enter, escape) y para no perdernos un toque muy cortito. El while vacía la cola, va sacando todo slos que se juntaron desde el tick anterior
    while (al_get_next_event(cola, &evento))
    {
        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) // tocaron la X de la ventana
        {
            acciones |= ACC_SALIR;
        }
        else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) // Si se aprieta una tecla
        {
            if (escribiendo_nombre) // Si se esta escribiendo un nombre
            {
                acciones |= tecla_nombre(evento.keyboard.keycode, juego->puntaje);  //la tecla escribe un nombre
            }
            else // si no se esta escribiendo un nombre
            {
                acciones |= tecla_a_accion(evento.keyboard.keycode); // la tecla puede realizar una accion dentro del juego
            }
        }
    }

    if (escribiendo_nombre) // mientras escribe, las teclas son letras y no movimientos
    {
        return (accion_t)acciones;
    }

    //  las teclas que quedan apretadas, para mover la nave al presionar la tecla y disparar de corrido
    al_get_keyboard_state(&teclado);
    if (al_key_down(&teclado, ALLEGRO_KEY_LEFT) || al_key_down(&teclado, ALLEGRO_KEY_A)) // si se mantiene presionado la flecha izquierda o la A 
    {
        acciones |= ACC_IZQ; // la accion es moverse hacia la izquierda
    }
    if (al_key_down(&teclado, ALLEGRO_KEY_RIGHT) || al_key_down(&teclado, ALLEGRO_KEY_D)) // si se mantiene presionado la flecha derecha o la D
    {
        acciones |= ACC_DER; // la accion es moverse hacia la derecha
    }
    if (al_key_down(&teclado, ALLEGRO_KEY_SPACE)) // si la accion es mantener presionado la tecla espacio
    {
        acciones |= ACC_DISPARO; // la accion es el disparo
    }

    return (accion_t)acciones; // devuelve las acciones a realizar
}

// Funcion que muestra el juego
void frontend_dibujar(const juego_t *juego)
{
    // Si la partida se termino recien (antes no estabamos en el estado fin y ahora si)...
    if (juego->estado == ESTADO_GAME_OVER && anterior.estado != ESTADO_GAME_OVER)
    {
        empezar_fin_de_partida(juego->puntaje); // le pasamos el puntaje para ver si alcanzo el top 10
    }

    sonido_actualizar(juego, &anterior); // compara el tick actual con el anterior, en caso de detectarse un cambio actualiza los sonidos que tengan que sonar
    dibujar_escena(juego); // actualiza la escena 
    al_flip_display(); // muestra todo lo dibujado junto

    anterior = *juego; // copia para comparar en el tick que viene
}


//Funcion que espera ms milisegundos (en nuestro caso, lo que dura un TICK)
void frontend_esperar(int ms)
{
    al_rest(ms / 1000.0); // al_rest espera en segundos, no en ms, por eso divido por 1000
}

#endif
