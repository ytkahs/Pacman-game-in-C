#include "headers/MovementFunctions.h"
#include "headers/parametres.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


extern const int tile_size;
extern int ghost_doors_count;

// Check if pacman is outside the map
int OutsideMap(SDL_Rect position, int direction){
    int pos_X = (position.x + position.w/2) / tile_size;
    int pos_Y = (position.y + position.h/2) / tile_size;
     switch(direction){
        case SDLK_UP:
            pos_X = (position.x + position.w/2) / tile_size;
            pos_Y = (position.y + (position.h - tile_size)/2) / tile_size; // Centre haut de la case
            break;
        case SDLK_DOWN:
            pos_X = (position.x + position.w/2) / tile_size;
            pos_Y = (position.y + (position.h + tile_size)/2) / tile_size; // Centre bas de la case
            break;
        case SDLK_RIGHT:
            pos_X = (position.x + (position.w + tile_size)/2) / tile_size; // Centre droit de la case
            pos_Y = (position.y + position.h/2) / tile_size;
            break;
        case SDLK_LEFT:
            pos_X = (position.x + (position.w - tile_size)/2) / tile_size; // Centre gauche de la case
            pos_Y = (position.y + position.h/2) / tile_size;
            break;
    }
    if ((pos_X < 0) || (pos_X >= N_X_TILES) || (pos_Y < 0 )|| (pos_Y >= N_Y_TILES)){
        return 1;
    }
    return 0;
}

// Check if pacman is in a Wall at a turn
int IsWallTurn(SDL_Rect position, int direction, int old_direction, enum tile_type_e **map){
    int posX1;
    int posY1;
    int posX2;
    int posY2;
    if(OutsideMap(position, old_direction) == 0){
        switch(old_direction){
            case SDLK_UP:
            case SDLK_DOWN:
                switch (direction){
                    case SDLK_LEFT:
                        posX1 = ((position.x + position.w/2) - tile_size/2) / tile_size; //Coin haut gauche
                        posY1 = ((position.y + position.h/2) - tile_size/2 +1 ) / tile_size;

                        posX2 = ((position.x + position.w/2) - tile_size/2) / tile_size; //Coin bas gauche
                        posY2 = ((position.y + position.h/2) + tile_size/2 -1 ) / tile_size;
                        if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && ((map[posY1][posX1] != GHOST_DOORS) && (map[posY2][posX2] != GHOST_DOORS))){
                            return 1;
                        }
                        break;
                    case SDLK_RIGHT:
                        posX1 = ((position.x + position.w/2) + tile_size/2) / tile_size; // Coin haut droit
                        posY1 = ((position.y + position.h/2) - tile_size/2 +1 ) / tile_size;

                        posX2 = ((position.x + position.w/2) + tile_size/2) / tile_size; //Coin bas droit
                        posY2 = ((position.y + position.h/2) + tile_size/2 -1 ) / tile_size;
                        if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && ((map[posY1][posX1] != GHOST_DOORS) && (map[posY2][posX2] != GHOST_DOORS))){
                            return 1;
                        }
                        break;
                    default:
                        return 1;
                        break;
                }
                break; 
            case SDLK_RIGHT:
            case SDLK_LEFT:
                switch (direction){
                    case SDLK_UP:
                        posX1 = ((position.x + position.w/2) - tile_size/2 +1 ) / tile_size; //Coin haut gauche
                        posY1 = ((position.y + position.h/2) - tile_size/2) / tile_size;

                        posX2 = ((position.x + position.w/2) + tile_size/2 -1 ) / tile_size; // Coin haut droit
                        posY2 = ((position.y + position.h/2) - tile_size/2) / tile_size;
                        if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && ((map[posY1][posX1] != GHOST_DOORS) && (map[posY2][posX2] != GHOST_DOORS))){
                            return 1;
                        }
                        break;
                    case SDLK_DOWN:
                        posX1 = ((position.x + position.w/2) - tile_size/2 +1 ) / tile_size; //Coin bas gauche
                        posY1 = ((position.y + position.h/2) + tile_size/2) / tile_size;

                        posX2 = ((position.x + position.w/2) + tile_size/2 -1 ) / tile_size; //Coin bas droit
                        posY2 = ((position.y + position.h/2) + tile_size/2) / tile_size;
                        if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && ((map[posY1][posX1] != GHOST_DOORS) && (map[posY2][posX2] != GHOST_DOORS))){
                            return 1;
                        }
                        break;
                    default:
                        return 1;
                        break;
                }
                break;
        }
    }
    return 0;
}

// Check if pacman will be in a Wall
int IsWall(SDL_Rect position, int direction, enum tile_type_e **map){
    int posX;
    int posY;
    switch(direction){
        case SDLK_UP:
            posX = (position.x + position.w/2) / tile_size;
            posY = ((position.y + position.h/2) - tile_size/2) / tile_size;
            if((OutsideMap(position, direction) == 0) && ((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_DOORS))){
                return 1;
            }
            break;
        case SDLK_DOWN:
            posX = (position.x + position.w/2) / tile_size;
            posY = ((position.y + position.h/2) + tile_size/2) / tile_size;
            if((OutsideMap(position, direction) == 0) && ((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_DOORS))){
                return 1;
            }
            break;
        case SDLK_LEFT:
            posX = ((position.x + position.w/2) - tile_size/2) / tile_size;
            posY = (position.y + position.h/2) / tile_size;
            if((OutsideMap(position, direction) == 0) && ((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_DOORS))){
                return 1;
            }
            break;
        case SDLK_RIGHT:
            posX = ((position.x + position.w/2) + tile_size/2) / tile_size;
            posY = (position.y + position.h/2) / tile_size;
            if((OutsideMap(position, direction) == 0) && ((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_DOORS))){
                return 1;
            }
            break;
    }
    return 0;
}

// Check if the ghost is in a Wall at a turn
int IsWallTurnGhost(SDL_Rect position, int direction, int old_direction, enum tile_type_e **map){
    int posX1;
    int posY1;
    int posX2;
    int posY2;
    switch(old_direction){
        case SDLK_UP:
        case SDLK_DOWN:
            switch (direction){
                case SDLK_LEFT:
                    posX1 = ((position.x + position.w/2) - tile_size/2) / tile_size; //Coin haut gauche
                    posY1 = ((position.y + position.h/2) - tile_size/2 +1 ) / tile_size;

                    posX2 = ((position.x + position.w/2) - tile_size/2) / tile_size; //Coin bas gauche
                    posY2 = ((position.y + position.h/2) + tile_size/2 -1 ) / tile_size;
                    if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && (map[posY1][posX1] != GHOST_ZONE) && (map[posY2][posX2] != GHOST_ZONE)){
                        return 1;
                    }
                    break;
                case SDLK_RIGHT:
                    posX1 = ((position.x + position.w/2) + tile_size/2) / tile_size; // Coin haut droit
                    posY1 = ((position.y + position.h/2) - tile_size/2 +1 ) / tile_size;

                    posX2 = ((position.x + position.w/2) + tile_size/2) / tile_size; //Coin bas droit
                    posY2 = ((position.y + position.h/2) + tile_size/2 -1 ) / tile_size;
                    if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && (map[posY1][posX1] != GHOST_ZONE) && (map[posY2][posX2] != GHOST_ZONE)){
                        return 1;
                    }
                    break;
                default:
                    return 1;
                    break;
            }
            break; 
        case SDLK_RIGHT:
        case SDLK_LEFT:
            switch (direction){
                case SDLK_UP:
                    posX1 = ((position.x + position.w/2) - tile_size/2 +1 ) / tile_size; //Coin haut gauche
                    posY1 = ((position.y + position.h/2) - tile_size/2) / tile_size;

                    posX2 = ((position.x + position.w/2) + tile_size/2 -1 ) / tile_size; // Coin haut droit
                    posY2 = ((position.y + position.h/2) - tile_size/2) / tile_size;
                    if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && (map[posY1][posX1] != GHOST_ZONE) && (map[posY2][posX2] != GHOST_ZONE)){
                        return 1;
                    }
                    break;
                case SDLK_DOWN:
                    posX1 = ((position.x + position.w/2) - tile_size/2 +1 ) / tile_size; //Coin bas gauche
                    posY1 = ((position.y + position.h/2) + tile_size/2) / tile_size;

                    posX2 = ((position.x + position.w/2) + tile_size/2 -1 ) / tile_size; //Coin bas droit
                    posY2 = ((position.y + position.h/2) + tile_size/2) / tile_size;
                    if(((map[posY1][posX1] != WALL) && (map[posY2][posX2] != WALL)) && (map[posY1][posX1] != GHOST_ZONE) && (map[posY2][posX2] != GHOST_ZONE)){
                        return 1;
                    }
                    break;
                default:
                    return 1;
                    break;
            }
            break;
    }
    return 0;
}

// Check if the ghost will be in a Wall
int IsWallGhost(SDL_Rect position, int direction, enum tile_type_e **map){
    int posX;
    int posY;
    switch(direction){
        case SDLK_UP:
            posX = (position.x + position.w/2) / tile_size;
            posY = ((position.y + position.h/2) - tile_size/2) / tile_size;
            if((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_ZONE)){
                return 1;
            }
            break;
        case SDLK_DOWN:
            posX = (position.x + position.w/2) / tile_size;
            posY = ((position.y + position.h/2) + tile_size/2) / tile_size;
            if((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_ZONE)){
                return 1;
            }
            break;
        case SDLK_LEFT:
            posX = ((position.x + position.w/2) - tile_size/2) / tile_size;
            posY = (position.y + position.h/2) / tile_size;
            if((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_ZONE)){
                return 1;
            }
            break;
        case SDLK_RIGHT:
            posX = ((position.x + position.w/2) + tile_size/2) / tile_size;
            posY = (position.y + position.h/2) / tile_size;
            if((map[posY][posX] != WALL) && (map[posY][posX] != GHOST_ZONE)){
                return 1;
            }
            break;
    }
    return 0;
}

// Retur the reverse of the current direction
int DirectionReverse(int ghost_direction){
    int ghost_direction_reverse = 0;
    switch(ghost_direction){
        case SDLK_UP:
            ghost_direction_reverse = SDLK_DOWN;
            break;
        case SDLK_DOWN:
            ghost_direction_reverse = SDLK_UP;
            break;
        case SDLK_RIGHT:
            ghost_direction_reverse = SDLK_LEFT;
            break;
        case SDLK_LEFT:
            ghost_direction_reverse = SDLK_RIGHT;
            break;
    }

    return ghost_direction_reverse;
}

// Choose a direction for the ghosts
int Choose_direction_ghost(int old_direction){
    int ghost_direction_reverse = DirectionReverse(old_direction);
    int a = rand() % 3;
    switch (ghost_direction_reverse){
    case SDLK_UP:
        switch (a)
        {
        case 0:
            return SDLK_DOWN;
        case 1:
            return SDLK_LEFT;
        case 2:
            return SDLK_RIGHT;
        }
        break;
    case SDLK_DOWN:
        switch (a)
        {
        case 0:
            return SDLK_UP;
        case 1:
            return SDLK_LEFT;
        case 2:
            return SDLK_RIGHT;
        }
        break;
    case SDLK_RIGHT:
        switch (a)
        {
        case 0:
            return SDLK_UP;
        case 1:
            return SDLK_DOWN;
        case 2:
            return SDLK_LEFT;
        }
        break;
    case SDLK_LEFT:
        switch (a)
        {
        case 0:
            return SDLK_UP;
        case 1:
            return SDLK_DOWN;
        case 2:
            return SDLK_RIGHT;
        }
        break;
    }
    return EXIT_FAILURE;
}

// Return the textures for each ghost
SDL_Texture *GhostTexture(int k, int direction, SDL_Renderer *renderer){
    switch(k){
        case 0:
            switch(direction){
                case SDLK_UP:
                    return IMG_LoadTexture(renderer, "images/ghost-blue-up.png");
                    break;
                case SDLK_DOWN:
                    return IMG_LoadTexture(renderer, "images/ghost-blue-down.png");
                    break;
                case SDLK_RIGHT:
                    return IMG_LoadTexture(renderer, "images/ghost-blue-right.png");
                    break;
                case SDLK_LEFT:
                    return IMG_LoadTexture(renderer, "images/ghost-blue-left.png");
                    break;
            }
            break;
        case 1:
            switch(direction){
                case SDLK_UP:
                    return IMG_LoadTexture(renderer, "images/ghost-orange-up.png");
                    break;
                case SDLK_DOWN:
                    return IMG_LoadTexture(renderer, "images/ghost-orange-down.png");
                    break;
                case SDLK_RIGHT:
                    return IMG_LoadTexture(renderer, "images/ghost-orange-right.png");
                    break;
                case SDLK_LEFT:
                    return IMG_LoadTexture(renderer, "images/ghost-orange-left.png");
                    break;
            }
            break;
        case 2:
            switch(direction){
                case SDLK_UP:
                    return IMG_LoadTexture(renderer, "images/ghost-pink-up.png");
                    break;
                case SDLK_DOWN:
                    return IMG_LoadTexture(renderer, "images/ghost-pink-down.png");
                    break;
                case SDLK_RIGHT:
                    return IMG_LoadTexture(renderer, "images/ghost-pink-right.png");
                    break;
                case SDLK_LEFT:
                    return IMG_LoadTexture(renderer, "images/ghost-pink-left.png");
                    break;
            }
            break;
        case 3:
            switch(direction){
                case SDLK_UP:
                    return IMG_LoadTexture(renderer, "images/ghost-red-up.png");
                    break;
                case SDLK_DOWN:
                    return IMG_LoadTexture(renderer, "images/ghost-red-down.png");
                    break;
                case SDLK_RIGHT:
                    return IMG_LoadTexture(renderer, "images/ghost-red-right.png");
                    break;
                case SDLK_LEFT:
                    return IMG_LoadTexture(renderer, "images/ghost-red-left.png");
                    break;
            }
            break;
        case 4:
            switch(direction){
                case SDLK_UP:
                    return IMG_LoadTexture(renderer, "images/ghost-eyes-up.png");
                    break;
                case SDLK_DOWN:
                    return IMG_LoadTexture(renderer, "images/ghost-eyes-down.png");
                    break;
                case SDLK_RIGHT:
                    return IMG_LoadTexture(renderer, "images/ghost-eyes-right.png");
                    break;
                case SDLK_LEFT:
                    return IMG_LoadTexture(renderer, "images/ghost-eyes-left.png");
                    break;
            }
            break;
        case 5:
            return IMG_LoadTexture(renderer, "images/ghost-white-dizzy.png");
            break;
    }
    return IMG_LoadTexture(renderer, "images/ghost-blue-dizzy.png");
}