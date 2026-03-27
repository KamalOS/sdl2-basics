SRC ?= src/1_movie_outro.c

all:
	gcc $(SRC) -Ic:\Dev\SDL2\include -Lc:\Dev\SDL2\lib \
	-std=c99 -Wall -Wextra -Wpedantic -Wno-switch \
	-lmingw32 -lSDL2main -lSDL2 \
	-o a.exe

clean:
	del *.o a.exe
