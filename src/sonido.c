#include "plataforma.h"
#include "sonido.h"

#include <stdio.h>

#define CARPETA_SONIDOS "sonidos/"

// Los efectos que tenemos. Tienen que estar en el mismo orden que "archivos"!!
typedef enum {
    EF_DISPARO,
    EF_IMPACTO,   // muere un alien o el ovni
    EF_EXPLOSION, // perdimos una vida
    EF_PASO1,     // pasos del bloque, van alternando
    EF_PASO2,
    EF_OVNI,      // suena mientras cruza el ovni
    CANT_EFECTOS
} efecto_t;

static const char *archivos[CANT_EFECTOS] = {
    "disparo.wav", "impacto.wav", "explosion.wav", "paso1.wav", "paso2.wav", "ovni.wav"
};

static int paso_actual = 0; // cual de los dos pasos toca (0 o 1)

#if PLATAFORMA == PLAT_PC
// ====== PC (ALLEGRO) ======

#include <allegro5/allegro_audio.h>  // para reproducir
#include <allegro5/allegro_acodec.h> // para abrir los .wav

#define SONIDOS_SIMULTANEOS 8 // cuantos sonidos pueden sonar juntos

// un ALLEGRO_SAMPLE es un sonido ya cargado en memoria. Si no se pudo cargar queda en NULL y no suena
static ALLEGRO_SAMPLE *efectos[CANT_EFECTOS];
static ALLEGRO_SAMPLE_ID id_ovni; // el "ticket" del sonido del ovni, lo necesitamos para cortarlo
static int ovni_sonando = 0;

// prende el audio, devuelve 1 si anduvo
static int audio_iniciar(void)
{
    return al_install_audio() &&             // prende el audio de Allegro
           al_init_acodec_addon() &&         // para poder abrir .wav
           al_reserve_samples(SONIDOS_SIMULTANEOS);
}

// carga un efecto, devuelve 1 si pudo
static int cargar(efecto_t efecto, const char *ruta)
{
    efectos[efecto] = al_load_sample(ruta);
    return efectos[efecto] != NULL;
}

// hace sonar un efecto una vez (si se llego a cargar)
static void reproducir(efecto_t efecto)
{
    if (efectos[efecto] != NULL)
    {
        // volumen, balance (0 es centrado), velocidad, una sola vez y sin ticket
        al_play_sample(efectos[efecto], 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
}

// El ovni suena en loop mientras esta en pantalla y se calla cuando no
static void sonido_ovni(int tiene_que_sonar)
{
    if (tiene_que_sonar && !ovni_sonando && efectos[EF_OVNI] != NULL)
    {
        // en loop, y el ticket queda en id_ovni asi despues lo podemos frenar
        if (al_play_sample(efectos[EF_OVNI], 0.6, 0.0, 1.0, ALLEGRO_PLAYMODE_LOOP, &id_ovni))
        {
            ovni_sonando = 1;
        }
    }
    else if (!tiene_que_sonar && ovni_sonando)
    {
        al_stop_sample(&id_ovni);
        ovni_sonando = 0;
    }
}

// corta lo que este sonando y libera los efectos
static void audio_cerrar(void)
{
    sonido_ovni(0);
    for (int i = 0; i < CANT_EFECTOS; i++)
    {
        if (efectos[i] != NULL)
        {
            al_destroy_sample(efectos[i]);
            efectos[i] = NULL;
        }
    }
}

#else
// ================== RASPBERRY, LA BIBLIOTECA DE LA CATEDRA (SDL2) ==========

#include "audio.h"

// La biblioteca abre el audio a 48000 Hz, estereo, 16 bits, y no convierte nada.
// Un .wav con otro formato sonaria acelerado o con ruido, por eso lo chequeamos
#define FRECUENCIA      48000
#define CANALES         2
#define VOLUMEN         (SDL_MIX_MAXVOLUME * 3 / 4) // va de 0 a 128, dejamos margen porque los efectos se suman
#define VOLUMEN_OVNI    (SDL_MIX_MAXVOLUME / 2)
// La biblioteca no sabe frenar un sonido en loop. Entonces mientras esta el ovni
// relanzamos ovni.wav (dura 0,5 s) cada 6 ticks, y cuando se va se calla solo
#define TICKS_SONIDO_OVNI 12

static Audio *efectos[CANT_EFECTOS]; // NULL si no cargo, ese efecto no suena
static int audio_listo = 0;
static int ticks_ovni = 0; // ticks desde que lanzamos el ultimo sonido del ovni

static int audio_iniciar(void)
{
    initAudio();
    if (playerStatus() != READY)
    {
        endAudio(); // la biblioteca pide que la llamemos aunque initAudio haya fallado
        return 0;
    }
    audio_listo = 1;
    return 1;
}

static int cargar(efecto_t efecto, const char *ruta)
{
    Audio *audio = createAudio(ruta, 0, VOLUMEN); // 0 = suena una vez, sin loop
    if (audio != NULL && (audio->audio.freq != FRECUENCIA || audio->audio.channels != CANALES ||
                          audio->audio.format != AUDIO_S16LSB))
    {
        fprintf(stderr, "%s tiene que ser .wav de 48000 Hz, estereo y 16 bits.\n", ruta);
        freeAudio(audio);
        audio = NULL;
    }
    efectos[efecto] = audio;
    return audio != NULL;
}

static void reproducir_con_volumen(efecto_t efecto, int volumen)
{
    if (audio_listo && efectos[efecto] != NULL)
    {
        // usa el efecto que ya esta en memoria (no vuelve a leer el archivo)
        // y se mezcla con lo que ya este sonando
        playSoundFromMemory(efectos[efecto], volumen);
    }
}

static void reproducir(efecto_t efecto)
{
    reproducir_con_volumen(efecto, VOLUMEN);
}

static void sonido_ovni(int tiene_que_sonar)
{
    if (!tiene_que_sonar)
    {
        ticks_ovni = 0; // asi la proxima vez que aparezca suena de una
        return;
    }
    if (ticks_ovni == 0)
    {
        reproducir_con_volumen(EF_OVNI, VOLUMEN_OVNI);
    }
    ticks_ovni = (ticks_ovni + 1) % TICKS_SONIDO_OVNI;
}

static void audio_cerrar(void)
{
    // primero cerramos el audio, asi nada sigue sonando con los efectos que estamos por liberar
    if (audio_listo)
    {
        endAudio();
        audio_listo = 0;
    }
    for (int i = 0; i < CANT_EFECTOS; i++)
    {
        if (efectos[i] != NULL)
        {
            freeAudio(efectos[i]);
            efectos[i] = NULL;
        }
    }
}

#endif
// ======== COMUN A LAS DOS ==============

void sonido_iniciar(void)
{
    char ruta[128];

    if (!audio_iniciar())
    {
        fprintf(stderr, "No se pudo iniciar el sonido, el juego va a estar en silencio.\n");
        return;
    }
    for (int i = 0; i < CANT_EFECTOS; i++)
    {
        snprintf(ruta, sizeof(ruta), "%s%s", CARPETA_SONIDOS, archivos[i]); // queda tipo "sonidos/disparo.wav"
        if (!cargar((efecto_t)i, ruta))
        {
            fprintf(stderr, "No se pudo cargar %s, ese sonido no va a sonar.\n", ruta);
        }
    }
}

void sonido_cerrar(void)
{
    audio_cerrar();
}

void sonido_actualizar(const juego_t *juego, const juego_t *anterior)
{
    int se_jugo_un_tick; // 1 si entre el tick anterior y este la partida avanzo normal
    int paso_de_nivel;   // 1 si recien pasamos de nivel

    // En cada tick de partida el motor le suma 1 a ticks_nivel. Comparamos solo en ese caso,
    // asi no suenan cosas raras al arrancar, al reiniciar o al volver del menu
    se_jugo_un_tick = (anterior->estado == ESTADO_JUGANDO &&
                       juego->nivel == anterior->nivel &&
                       juego->ticks_nivel == anterior->ticks_nivel + 1);
    paso_de_nivel = (anterior->estado == ESTADO_JUGANDO && juego->nivel == anterior->nivel + 1);

    if (se_jugo_un_tick)
    {
        if (!anterior->disparo_nave.activo && juego->disparo_nave.activo) // la nave disparo
        {
            reproducir(EF_DISPARO);
        }

        if (juego->aliens_vivos < anterior->aliens_vivos) // cayo un alien
        {
            reproducir(EF_IMPACTO);
        }

        // el ovni desaparecio adentro de la pantalla y no por un costado, osea le pegamos
        if (anterior->ovni.activo && !juego->ovni.activo &&
            juego->ovni.x >= 0 && juego->ovni.x < ANCHO)
        {
            reproducir(EF_IMPACTO);
        }

        if (juego->vidas < anterior->vidas) // nos dieron
        {
            reproducir(EF_EXPLOSION);
        }

        // si el bloque se movio es que dio un paso
        if (juego->bloque_x != anterior->bloque_x || juego->bloque_y != anterior->bloque_y)
        {
            reproducir(paso_actual == 0 ? EF_PASO1 : EF_PASO2);
            paso_actual = 1 - paso_actual; // va alternando entre 0 y 1
        }
    }

    if (paso_de_nivel)
    {
        reproducir(EF_IMPACTO); // el ultimo alien del nivel tmb tiene que sonar
    }

    // el ovni suena mientras esta en pantalla y se calla si se va, si le pegamos o si salimos de la partida
    sonido_ovni(juego->estado == ESTADO_JUGANDO && juego->ovni.activo);
}
