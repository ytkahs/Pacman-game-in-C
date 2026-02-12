#include "headers/parametres.h"
#include "headers/map.h"
#include "headers/graphism.h"
#include "headers/gameplay.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


int ret;
int is_running = 1;
const int tile_size = PACMAN_SIZE+8;
const int gom_size = 7;
const int window_width = N_X_TILES*tile_size;
const int window_height = N_Y_TILES*tile_size;
int pacman_texture_count = 0;
int score = 0;


SDL_Rect map_position = {
    .x = 0,
    .y = 0,
    .w = window_width,
    .h = window_height,
};

SDL_Rect pacman_position = {
    .w = PACMAN_SIZE,
    .h = PACMAN_SIZE,
};

SDL_Rect ghost_position1 = {
        .w = PACMAN_SIZE,
        .h = PACMAN_SIZE,
    };

SDL_Rect ghost_position2 = {
    .w = PACMAN_SIZE,
    .h = PACMAN_SIZE,
};

SDL_Rect ghost_position3 = {
    .w = PACMAN_SIZE,
    .h = PACMAN_SIZE,
};

SDL_Rect ghost_position4 = {
    .w = PACMAN_SIZE,
    .h = PACMAN_SIZE,
};

int main(int argc, char *argv[]){
    // Initialisation of the windows and of the map
    SDL_Window *screen = CreateWindow(); // Create the windows
    SDL_Renderer* renderer = PaintBrush(screen);
    enum tile_type_e **map = InitMap(argc, argv);

    // Create all the texture needed
    SDL_Texture* map_texture = CreateTextureMap(renderer);
    SDL_Texture* pacman_texture = CreateTexture(renderer);
    SDL_Texture* pacman_texture_next = CreateTextureNext(renderer);
    SDL_Texture *ghost_texture1 = IMG_LoadTexture(renderer, "images/ghost-blue-left.png");
    SDL_Texture *ghost_texture2 = IMG_LoadTexture(renderer, "images/ghost-orange-left.png");
    SDL_Texture *ghost_texture3 = IMG_LoadTexture(renderer, "images/ghost-pink-left.png");
    SDL_Texture *ghost_texture4 = IMG_LoadTexture(renderer, "images/ghost-red-left.png");

    int pacgom_restant = PaintMap(renderer, map); //Paint the map and count the pacgoms

    // Draw back to window's renderer (ie the paint brush draws on the window now):
    SDL_SetRenderTarget(renderer, NULL);

    // Create some textures for the end of the game
    SDL_Texture* victory = IMG_LoadTexture(renderer, "images/victory_lol.png");
    SDL_Texture* defeat = IMG_LoadTexture(renderer, "images/defeat_lol.png");
    SDL_Texture* end_screen = IMG_LoadTexture(renderer, "images/end_screen.png");

    SDL_Rect victory_rect = Victory_Rect();

    // Start of the game
    Gameplay(renderer, pacman_position, pacman_texture_next, pacman_texture, map_texture,map_position, map,
score, pacgom_restant, end_screen, victory, defeat, victory_rect, ghost_position1, ghost_position2, ghost_position3, ghost_position4,
ghost_texture1, ghost_texture2, ghost_texture3, ghost_texture4);

    // Destroy all created resources
    for (int i = 0; i < N_Y_TILES; i++) {
        free(map[i]);
    }
    free(map);
    SDL_DestroyTexture(pacman_texture);
    SDL_DestroyTexture(pacman_texture_next);
    SDL_DestroyTexture(ghost_texture1);
    SDL_DestroyTexture(ghost_texture2);
    SDL_DestroyTexture(ghost_texture3);
    SDL_DestroyTexture(ghost_texture4);
    SDL_DestroyTexture(map_texture);
    SDL_DestroyTexture(victory);
    SDL_DestroyTexture(defeat);
    SDL_DestroyTexture(end_screen);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(screen);

    SDL_Quit();

    return EXIT_SUCCESS;
}
