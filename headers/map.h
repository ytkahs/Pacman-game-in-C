#ifndef _MAP_H
#define _MAP_H

#define RENDER_SCALE 0.7


#define PACMAN_SIZE 32

#include "parametres.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

enum tile_type_e **InitMap(int argc, char *argv[]);
SDL_Texture* CreateTextureMap(SDL_Renderer * renderer);
int PaintMap(SDL_Renderer *renderer, enum tile_type_e **map);

#endif