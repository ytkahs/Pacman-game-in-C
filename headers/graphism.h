#ifndef _GRAPHISM_H
#define _GRAPHISM_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define RENDER_SCALE 0.7

#define PACMAN_SIZE 32

SDL_Window *CreateWindow();
SDL_Renderer* PaintBrush(SDL_Window *screen);
SDL_Texture* CreateTexture(SDL_Renderer * renderer);
SDL_Texture* CreateTextureNext(SDL_Renderer *renderer);
SDL_Rect Victory_Rect();

#endif