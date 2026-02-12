#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "headers/map.h"
#include "headers/parametres.h"

extern int ret;
extern int is_running;
extern const int tile_size;
extern const int gom_size;
extern const int window_width;
extern const int window_height;
extern int pacman_texture_count;

extern SDL_Rect map_position;
extern SDL_Rect pacman_position;
extern SDL_Rect ghost_position1;
extern SDL_Rect ghost_position2;
extern SDL_Rect ghost_position3;
extern SDL_Rect ghost_position4;

/* The map. Not using WALL, PATH, ... to make it shorter */
enum tile_type_e **InitMap(int argc, char *argv[]){
    enum tile_type_e **map = (enum tile_type_e **)calloc(N_X_TILES, sizeof(enum tile_type_e *));
    for (int i = 0; i < N_Y_TILES; i++) {
        map[i] = (enum tile_type_e *)calloc(N_Y_TILES, sizeof(enum tile_type_e));
    }

    enum tile_type_e default_map[N_Y_TILES][N_X_TILES] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 3, 3, 3, 3, 3, 3, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 4, 9, 5, 6, 7, 8, 9, 4, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 3, 3, 3, 3, 3, 3, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    };

    // Import a map from the arguments
    if(argc == 2){
        FILE *file = fopen(argv[argc-1], "r");

        //If the fil cant be open, stop the program
        if(file == NULL){
            printf("Erreur : Impossible d'ouvrir le fichier %s\n", argv[argc]);
            exit(EXIT_FAILURE);
        }

        // Read the file and build the map
        else{
            for(int y = 0; y < N_Y_TILES; y++){ 
                for(int x = 0; x < N_X_TILES; x++){
                    map[y][x] = WALL;
                }
            }
            char line[1024];
            int nb_lines = 0;
            int nb_ghost = 0;

            while((fgets(line, sizeof(line), file) != NULL) && (nb_lines < N_Y_TILES)){
                for(int i=0;(i < N_X_TILES) && (line[i] != '\n') && (line[i] != '\r'); i++){
                    switch(line[i]){
                        case 'W':
                            map[nb_lines][i+1] = WALL;
                            break;
                        case ' ':
                            map[nb_lines][i+1] = PAC_GOMS;
                            break;
                        case 'S':
                            map[nb_lines][i+1] = PACMAN_START;
                            break;
                        case 'G':
                            switch(nb_ghost){
                                case 0:
                                    map[nb_lines][i+1] = GHOST1_START;
                                    nb_ghost++;
                                    break;
                                case 1:
                                    map[nb_lines][i+1] = GHOST2_START;
                                    nb_ghost++;
                                    break;
                                case 2:
                                    map[nb_lines][i+1] = GHOST3_START;
                                    nb_ghost++;
                                    break;
                                case 3:
                                    map[nb_lines][i+1] = GHOST4_START;
                                    nb_ghost++;
                                    break;
                                default:
                                    printf("Erreur : Trop de fantomes dans le fichier donnee\n");
                                    exit(EXIT_FAILURE);
                                    break;
                            }
                            break;
                        case 'Z':
                            map[nb_lines][i+1] = GHOST_ZONE;
                            break;
                        case 'D':
                            map[nb_lines][i+1] = GHOST_DOORS;
                            break;
                        default:
                            map[nb_lines][i+1] = WALL;
                            break;
                    }
                }
                nb_lines++;

            }

        }
        fclose(file);
    }
    else if(argc > 2){
        printf("Erreur : Trop d'arguments\n");
        exit(EXIT_FAILURE);
    }

    // If there is no argument then use a default map
    else{
        for(int y = 0; y < N_Y_TILES; y++){ 
            for(int x = 0; x < N_X_TILES; x++){
                map[y][x] = default_map[y][x];
            }
        }
    }
    return map;
}

SDL_Texture* CreateTextureMap(SDL_Renderer *renderer){
    // Create a texture for the map, can be seen as a layer
    SDL_Texture* map_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        window_width,
        window_height
    );

    // Now, the paint brush `renderer` will paint on the layer `map_texture`
    SDL_SetRenderTarget(renderer, map_texture);

    // Select color of the paint brush (R, G, B, alpha)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    // Paint the the whole target of the paint brush (`map_texture` now)
    SDL_RenderClear(renderer);
    return map_texture;
}

int PaintMap(SDL_Renderer *renderer, enum tile_type_e **map){
    int pacgom_restant = 0;
    // Now, let's paint the maze walls in blue and the pac-gommes:
    for (int y = 0; y < N_Y_TILES; y++)
    {
        for (int x = 0; x < N_X_TILES; x++)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            switch(map[y][x]){
                case WALL:
                    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                    SDL_Rect rectangle = {
                        .x = x*tile_size,
                        .y = y*tile_size,
                        .w = tile_size,
                        .h = tile_size,
                    };
                    SDL_RenderFillRect(renderer, &rectangle);
                break;

                case GHOST_DOORS:
                    SDL_SetRenderDrawColor(renderer, 211, 211, 211, 255);

                    SDL_Rect door = {
                        .x = x*tile_size + (tile_size - 10)/2,
                        .y = y*tile_size,
                        .w = 10,
                        .h = tile_size,
                    };
                    SDL_RenderFillRect(renderer, &door);
                    break;

                case PACMAN_START:
                    // While we are at it, save what is the initial position of Pac-Man
                    pacman_position.x = x*tile_size + (tile_size-PACMAN_SIZE)/2;
                    pacman_position.y = y*tile_size + (tile_size-PACMAN_SIZE)/2;

                    /* Don't forget to change the map tile type to consider it as a
                     * path (can be done probably in a better way, for instance
                     * with a bit fields) */
                    map[y][x] = PATH;
                    break;

                case GHOST1_START:
                    ghost_position1.x = x * tile_size + (tile_size - PACMAN_SIZE) / 2;
                    ghost_position1.y = y * tile_size + (tile_size - PACMAN_SIZE) / 2;

                    map[y][x] = PATH;
                    break;

                case GHOST2_START:
                    ghost_position2.x = x * tile_size + (tile_size - PACMAN_SIZE) / 2;
                    ghost_position2.y = y * tile_size + (tile_size - PACMAN_SIZE) / 2;

                    map[y][x] = PATH;
                    break;

                case GHOST3_START:
                    ghost_position3.x = x * tile_size + (tile_size - PACMAN_SIZE) / 2;
                    ghost_position3.y = y * tile_size + (tile_size - PACMAN_SIZE) / 2;

                    map[y][x] = PATH;
                    break;

                case GHOST4_START:
                    ghost_position4.x = x * tile_size + (tile_size - PACMAN_SIZE) / 2;
                    ghost_position4.y = y * tile_size + (tile_size - PACMAN_SIZE) / 2;

                    map[y][x] = PATH;
                    break;

                case PAC_GOMS:
                    pacgom_restant += 1;
                    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
                    SDL_Rect pacgom = {
                        .x = x*tile_size + (tile_size-gom_size)/2,
                        .y = y*tile_size + (tile_size-gom_size)/2,
                        .w = gom_size,
                        .h = gom_size,
                    };
                    SDL_RenderFillRect(renderer, &pacgom);
                    break;
                default:
                    break;
            }
        }
    }
    return pacgom_restant;
}