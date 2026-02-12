#ifndef _GAMEPLAY_H
#define _GAMEPLAY_H

#include "parametres.h"

#define RENDER_SCALE 0.7

#define PACMAN_SIZE 32

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

void Gameplay(SDL_Renderer *renderer, SDL_Rect pacman_position, SDL_Texture* pacman_texture_next, SDL_Texture* pacman_texture, SDL_Texture* map_texture,SDL_Rect map_position, enum tile_type_e **map,
int score, int pacgom_restant, SDL_Texture* end_screen, SDL_Texture *victory, SDL_Texture *defeat, SDL_Rect victory_rect, SDL_Rect ghost_position1, SDL_Rect ghost_position2, SDL_Rect ghost_position3, SDL_Rect ghost_position4,
SDL_Texture *ghost_texture1, SDL_Texture *ghost_texture2, SDL_Texture *ghost_texture3, SDL_Texture *ghost_texture4);

#endif