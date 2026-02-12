#include "headers/graphism.h"
#include "headers/parametres.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

extern int ret;
extern const int tile_size;
extern const int gom_size;
extern const int window_width;
extern const int window_height;

extern SDL_Rect map_position;

extern SDL_Rect pacman_position;

// SDL initialisation with video support
SDL_Window *CreateWindow(){
    ret = SDL_Init(SDL_INIT_VIDEO);
    if (ret != 0)
    {
        fprintf(stderr, "Could not init SDL: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Create the window
    SDL_Window *screen = SDL_CreateWindow(
        "Pacman",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        window_width*RENDER_SCALE, window_height*RENDER_SCALE,
        0
    );
    if (!screen)
    {
        fprintf(stderr, "Could not create SDL screen: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    return screen;
}

SDL_Renderer* PaintBrush(SDL_Window *screen){
    // Create the renderer, can be seen as a paint brush
    SDL_Renderer *renderer = SDL_CreateRenderer(screen, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer)
    {
        fprintf(stderr, "Could not create SDL renderer: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    // Will apply a scale of RENDER_SCALE to all coordinates and dimensions handled by renderer
    ret = SDL_RenderSetScale(renderer, RENDER_SCALE, RENDER_SCALE);
    if (ret < 0)
    {
        fprintf(stderr, "Could not scale SDL renderer: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    return renderer;
}

SDL_Texture* CreateTexture(SDL_Renderer *renderer){
    // Load the image as a texture
    SDL_Texture* pacman_texture = IMG_LoadTexture(renderer, "images/pacman-full.png");
    if ((!pacman_texture))
    {
        fprintf(stderr, "Could not load image: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    return pacman_texture;
}

SDL_Texture* CreateTextureNext(SDL_Renderer *renderer){
    // Load the image as a texture
    SDL_Texture* pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-left.png");
    if (!pacman_texture_next)
    {
        fprintf(stderr, "Could not load image: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    return pacman_texture_next;
}

SDL_Rect Victory_Rect(){
    // Create the position for the victory picture
    SDL_Rect victory_rect = { 
        .x = N_X_TILES*tile_size/2 - 600,
        .y = N_Y_TILES*tile_size/2 - 500,
        .w = 1200,
        .h = 1000,
    };
    return victory_rect;
}