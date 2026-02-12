CC = gcc

CFLAGS = -Wall -Werror -Wextra -std=c99 $(shell pkg-config --cflags sdl2) $(shell pkg-config --cflags SDL2_image)
LDFLAGS = $(shell pkg-config --libs sdl2) $(shell pkg-config --libs SDL2_image)

SRC = $(wildcard *.c) #Tous les fichiers .c
OBJ = $(SRC:.c=.o)

TARGET = pacman

.PHONY: all clean pacman #Ignore les fichiers all clean et pacman s'il existe

all: $(TARGET)

$(TARGET): $(OBJ) 
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJ) $(TARGET)

