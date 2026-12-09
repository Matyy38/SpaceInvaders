# Makefile Space Invaders 
#
#   make          compila la version de PC, para Linux
#   make raspi    compila la version de Raspberry Pi (con el display, joystick y audio)
#   make clean    borra los .o y el ejecutable
#
# El mismo codigo sirve para las dos ya que plataforma.h detecta solo si se compila en
# una PC o en la Pi, y eso decide si compila a allegro.c o raspy.c.
# Al cambiar de plataforma hay que hacer make clean.

CC := gcc
OPTIONS := -Wall -Idrivers
# -Idrivers es para que #include busque los headers en la carpeta drivers (donde tenemos los de la raspberry)

OBJS := main.o juego.o flujojuego.o jugador.o aliens.o barreras.o colision.o \
        ovni.o puntaje.o sonido.o ranking.o allegro.o raspy.o

# Librerias de cada plataforma
LIBS_PC := -lallegro -lallegro_font -lallegro_primitives -lallegro_audio -lallegro_acodec
LIBS_RPI := drivers/disdrv.o drivers/joydrv.o drivers/libAudioSDL2.o -lSDL2

# === EJECUTABLES ===============
# El primero es el que se usa cuando se escribe solo "make"
tpf: ${OBJS}
	${CC} ${OBJS} ${OPTIONS} -o tpf ${LIBS_PC}

raspi: ${OBJS}
	${CC} ${OBJS} ${OPTIONS} -o tpf ${LIBS_RPI}

# == BACK END (igual en las dos) =======
main.o: src/main.c src/const.h src/plataforma.h src/frontend.h src/juego.h src/flujojuego.h
	${CC} src/main.c -c ${OPTIONS}

juego.o: src/juego.c src/juego.h src/const.h src/plataforma.h src/jugador.h src/aliens.h \
         src/barreras.h src/puntaje.h src/ovni.h src/colision.h
	${CC} src/juego.c -c ${OPTIONS}

flujojuego.o: src/flujojuego.c src/flujojuego.h src/const.h src/plataforma.h src/juego.h
	${CC} src/flujojuego.c -c ${OPTIONS}

jugador.o: src/jugador.c src/jugador.h src/const.h src/plataforma.h
	${CC} src/jugador.c -c ${OPTIONS}

aliens.o: src/aliens.c src/aliens.h src/const.h src/plataforma.h
	${CC} src/aliens.c -c ${OPTIONS}

barreras.o: src/barreras.c src/barreras.h src/const.h src/plataforma.h
	${CC} src/barreras.c -c ${OPTIONS}

colision.o: src/colision.c src/colision.h src/const.h src/plataforma.h src/puntaje.h
	${CC} src/colision.c -c ${OPTIONS}

ovni.o: src/ovni.c src/ovni.h src/const.h src/plataforma.h
	${CC} src/ovni.c -c ${OPTIONS}

puntaje.o: src/puntaje.c src/puntaje.h src/const.h src/plataforma.h
	${CC} src/puntaje.c -c ${OPTIONS}

# ======================= FRONT-END Y SONIDO 
# allegro.c y ranking.c quedan vacios en la raspi; raspy.c queda vacio en la PC

sonido.o: src/sonido.c src/sonido.h src/const.h src/plataforma.h
	${CC} src/sonido.c -c ${OPTIONS}

ranking.o: src/ranking.c src/ranking.h src/plataforma.h
	${CC} src/ranking.c -c ${OPTIONS}

allegro.o: src/allegro.c src/frontend.h src/const.h src/plataforma.h src/ranking.h src/sonido.h
	${CC} src/allegro.c -c ${OPTIONS}

raspy.o: src/raspy.c src/frontend.h src/const.h src/plataforma.h src/sonido.h
	${CC} src/raspy.c -c ${OPTIONS}

# Para limpiar
clean:
	rm -f *.o tpf

