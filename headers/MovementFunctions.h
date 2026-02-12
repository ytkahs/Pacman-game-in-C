#ifndef _MOVFUN_H
#define _MOVFUN_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "parametres.h"

#define RENDER_SCALE 0.7

#define PACMAN_SIZE 32

int OutsideMap(SDL_Rect position, int direction);
int IsWallTurn(SDL_Rect position, int direction, int old_direction, enum tile_type_e **map);
int IsWall(SDL_Rect position, int direction, enum tile_type_e **map);
int IsWallTurnGhost(SDL_Rect position, int direction, int old_direction, enum tile_type_e **map);
int IsWallGhost(SDL_Rect position, int direction, enum tile_type_e **map);
int Choose_direction_ghost(int old_ghost_directions);
SDL_Texture *GhostTexture(int k, int direction, SDL_Renderer *renderer);

#endif