#include "headers/gameplay.h"
#include "headers/parametres.h"
#include "headers/MovementFunctions.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

extern int is_running;
extern const int tile_size;
extern const int gom_size;
extern int pacman_texture_count;

// Print the defeat screen and block the arrow keys 
int Defeat(SDL_Renderer *renderer, SDL_Texture * end_screen, SDL_Texture *defeat, SDL_Rect map_position, SDL_Rect victory_rect, int score){
    while(1){
        // Fetch event
        SDL_Event event;
        SDL_PollEvent(&event);

        if((event.type == SDL_QUIT) || (event.key.keysym.sym == SDLK_q)){
            printf("Score: %d\n", score);
            is_running = 0;
            return is_running;
        }

        // Clear the window: remove everything that was drawn
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, end_screen, NULL, &map_position);
        SDL_RenderCopy(renderer, defeat, NULL, &victory_rect);
        // Really show on the screen what we drew so far
        SDL_RenderPresent(renderer);
    }
}

void Gameplay(SDL_Renderer *renderer, SDL_Rect pacman_position, SDL_Texture* pacman_texture_next, SDL_Texture* pacman_texture, SDL_Texture* map_texture,SDL_Rect map_position, enum tile_type_e **map,
int score, int pacgom_restant, SDL_Texture* end_screen, SDL_Texture *victory, SDL_Texture *defeat, SDL_Rect victory_rect, SDL_Rect ghost_position1, SDL_Rect ghost_position2, SDL_Rect ghost_position3, SDL_Rect ghost_position4,
SDL_Texture *ghost_texture1, SDL_Texture *ghost_texture2, SDL_Texture *ghost_texture3, SDL_Texture *ghost_texture4){

    int pacgoms_total = pacgom_restant;

    int ghosts_vulnerable = 0;  // Ghost condition
    int time_ghosts_vulnerable = 0;
    int time = 0;
    int possibility_tobeeat[4] = {0, 0, 0, 0};

    int move_direction = 0;
    int ghost_directions[4] = {SDLK_UP, SDLK_DOWN, SDLK_LEFT, SDLK_RIGHT};
    int old_direction = 0;
    int old_ghost_directions[4] = {SDLK_UP, SDLK_DOWN, SDLK_LEFT, SDLK_RIGHT};

    int x = 0;
    int y = 0;

    SDL_Rect position_souhaitee = {
        .w = PACMAN_SIZE,
        .h = PACMAN_SIZE,
    };

    SDL_Rect position_ghost_souhaitee = {
        .w = PACMAN_SIZE,
        .h = PACMAN_SIZE,
    };

    SDL_Rect ghost_positions[4] = {ghost_position1, ghost_position2, ghost_position3, ghost_position4};
    SDL_Texture *ghost_textures[4] = {ghost_texture1, ghost_texture2, ghost_texture3, ghost_texture4};

    while(is_running){
        // Paint the winning screen and block the arrow keys
        if(pacgom_restant <= 0){

            // Fetch event
            SDL_Event event;
            SDL_PollEvent(&event);

            if((event.type == SDL_QUIT) || (event.key.keysym.sym == SDLK_q)){
                printf("%d\n", score);
                is_running = 0;
            }

            // Clear the window: remove everything that was drawn
            SDL_RenderClear(renderer);
            SDL_RenderCopy(renderer, end_screen, NULL, &map_position);
            SDL_RenderCopy(renderer, victory, NULL, &victory_rect);
            // Really show on the screen what we drew so far
            SDL_RenderPresent(renderer);

        }
        
        // Stop the game if pacman touch a ghost and print the defeat screen
        else if( (((pacman_position.y / tile_size == ghost_position1.y / tile_size) && (pacman_position.x / tile_size == ghost_position1.x / tile_size)) ||
            ((pacman_position.y / tile_size == ghost_position2.y / tile_size) && (pacman_position.x / tile_size == ghost_position2.x / tile_size)) ||
            ((pacman_position.y / tile_size == ghost_position3.y / tile_size) && (pacman_position.x / tile_size == ghost_position3.x / tile_size)) ||
            ((pacman_position.y / tile_size == ghost_position4.y / tile_size) && (pacman_position.x / tile_size == ghost_position4.x / tile_size))) && (ghosts_vulnerable == 0))
        {
                is_running = Defeat(renderer, end_screen, defeat, map_position, victory_rect, score);
        }

        // The game keep going
        else{
            // Fetch event
            SDL_Event event;
            SDL_PollEvent(&event);

            switch (event.type)
            {
                case SDL_QUIT:
                    is_running = 0;
                    break;

                case SDL_KEYDOWN:
                    // A keyboard key was pressed down
                    switch (event.key.keysym.sym)
                    {
                        // It was a `q`, quit the program by exiting this loop
                        case SDLK_q:
                            is_running = 0;
                            break;

                        // It was an arrow key, save which one
                        case SDLK_UP:
                        case SDLK_DOWN:
                        case SDLK_LEFT:
                        case SDLK_RIGHT:
                            move_direction = event.key.keysym.sym;
                            break;
                    }
                    break;
            }

            // Start of the game
            if(old_direction == 0){
                old_direction = move_direction;
            }
            // Move the pacman if he can move to the requested direction
            if(move_direction != old_direction){
                switch (move_direction)
                {
                    case SDLK_UP:
                        position_souhaitee.x = pacman_position.x;
                        position_souhaitee.y = pacman_position.y - 1;
                        if((IsWallTurn(position_souhaitee, move_direction, old_direction, map) == 1) && (IsWall(position_souhaitee, move_direction, map) == 1)){
                            old_direction = move_direction;
                        }
                        break;
                    case SDLK_DOWN:
                        position_souhaitee.x = pacman_position.x;
                        position_souhaitee.y = pacman_position.y +1;
                        if((IsWallTurn(position_souhaitee, move_direction, old_direction, map) == 1) && (IsWall(position_souhaitee, move_direction, map) == 1)){
                            old_direction = move_direction;
                        }
                        break;
                    case SDLK_LEFT:
                        position_souhaitee.x = pacman_position.x -1;
                        position_souhaitee.y = pacman_position.y;
                        if((IsWallTurn(position_souhaitee, move_direction, old_direction, map) == 1) && (IsWall(position_souhaitee, move_direction, map) == 1)){
                            old_direction = move_direction;
                        }
                        break;
                    case SDLK_RIGHT:
                        position_souhaitee.x = pacman_position.x +1;
                        position_souhaitee.y = pacman_position.y;
                        if((IsWallTurn(position_souhaitee, move_direction, old_direction, map) == 1) && (IsWall(position_souhaitee, move_direction, map) == 1)){
                            old_direction = move_direction;
                        }
                        break;
                }
            }

            // Move the pacman according to the last direction
            switch (old_direction)
            {
                case SDLK_UP:
                    position_souhaitee.x = pacman_position.x;
                    position_souhaitee.y = pacman_position.y - 1;
                    if(OutsideMap(position_souhaitee, old_direction) == 0){
                        if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-up.png");
                            pacman_position.y = position_souhaitee.y;
                        }
                    }
                    else{
                        if(position_souhaitee.y/tile_size == 0){
                            pacman_position.y = (N_Y_TILES-1)*tile_size + (tile_size-PACMAN_SIZE)/2;
                        }
                        else{
                            if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-up.png");
                            pacman_position.y = position_souhaitee.y;
                            }
                        }
                    }
                    break;
                case SDLK_DOWN:
                    position_souhaitee.x = pacman_position.x;
                    position_souhaitee.y = pacman_position.y +1;
                    if(OutsideMap(position_souhaitee, old_direction) == 0){
                        if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-down.png");
                            pacman_position.y = position_souhaitee.y;
                        }
                    }
                    else{
                        if(position_souhaitee.y/tile_size == N_Y_TILES-1){
                            pacman_position.y = 0 - (tile_size-PACMAN_SIZE)/2;
                        }
                        else{
                            if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-down.png");
                            pacman_position.y = position_souhaitee.y;
                            }
                        }
                    }
                    break;
                case SDLK_LEFT:
                    position_souhaitee.x = pacman_position.x -1;
                    position_souhaitee.y = pacman_position.y;
                    if(OutsideMap(position_souhaitee, old_direction) == 0){
                        if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-left.png");
                            pacman_position.x = position_souhaitee.x;
                        }
                    }
                    else{
                        if(position_souhaitee.x/tile_size == 0){
                            pacman_position.x = N_X_TILES*tile_size + (tile_size-PACMAN_SIZE)/2;
                        }
                        else{
                            if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-left.png");
                            pacman_position.x = position_souhaitee.x;
                            }
                        }
                    }
                    break;
                case SDLK_RIGHT:
                    position_souhaitee.x = pacman_position.x +1;
                    position_souhaitee.y = pacman_position.y;
                    if(OutsideMap(position_souhaitee, old_direction) == 0){
                        if((IsWall(position_souhaitee, old_direction, map) == 1)){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-right.png");
                            pacman_position.x = position_souhaitee.x;
                        }  
                    } 
                    else{
                        if(position_souhaitee.x/tile_size == N_X_TILES-1){
                            pacman_position.x = 0 + (tile_size-PACMAN_SIZE)/2;
                        }
                        else{
                            if(IsWall(position_souhaitee, old_direction, map) == 1){
                            pacman_texture_next = IMG_LoadTexture(renderer, "images/pacman-right.png");
                            pacman_position.x = position_souhaitee.x;
                            }
                        }
                    }
                    break;
            }
            
            // Pacman can open and close its mouth
            if(old_direction !=0){
                pacman_texture_count++;
                if(pacman_texture_count < 20){
                    pacman_texture = pacman_texture_next;
                }
                else if(pacman_texture_count < 40){
                    pacman_texture = IMG_LoadTexture(renderer, "images/pacman-full.png");
                }
                else{
                    pacman_texture = pacman_texture_next;
                    pacman_texture_count = 0;
                }
            }

            // Choose the direction for each ghost
            if(old_direction != 0){ // If pacman start moving
                for(int k=0;k<4;k++){
                    ghost_directions[k] = Choose_direction_ghost(old_ghost_directions[k]);

                    switch (ghost_directions[k]){
                        case SDLK_UP:
                            position_ghost_souhaitee.x = ghost_positions[k].x;
                            position_ghost_souhaitee.y = ghost_positions[k].y - 1;
                            if(OutsideMap(position_ghost_souhaitee, old_ghost_directions[k]) == 0){
                                if ((IsWallTurnGhost(position_ghost_souhaitee, ghost_directions[k], old_ghost_directions[k], map) == 1) && (IsWallGhost(position_ghost_souhaitee, ghost_directions[k], map) == 1))
                                {
                                    old_ghost_directions[k] = ghost_directions[k];
                                    ghost_positions[k].y = position_ghost_souhaitee.y;
                                    ghost_textures[k] = GhostTexture(k, old_ghost_directions[k], renderer);
                                }
                            }
                            else{
                                if(position_ghost_souhaitee.y/tile_size == 0){
                                    ghost_positions[k].y = (N_Y_TILES-1)*tile_size + (tile_size-PACMAN_SIZE)/2;
                                }
                                else{
                                    if(IsWallGhost(position_ghost_souhaitee, old_ghost_directions[k], map) == 1){
                                    ghost_textures[k]= GhostTexture(k, old_ghost_directions[k], renderer);
                                    ghost_positions[k].y = position_ghost_souhaitee.y;
                                    }
                                }
                            }
                            break;
                        case SDLK_DOWN:
                            position_ghost_souhaitee.x = ghost_positions[k].x;
                            position_ghost_souhaitee.y = ghost_positions[k].y + 1;
                            if(OutsideMap(position_ghost_souhaitee, old_ghost_directions[k]) == 0){
                                if ((IsWallTurnGhost(position_ghost_souhaitee, ghost_directions[k], old_ghost_directions[k], map) == 1) && (IsWallGhost(position_ghost_souhaitee, ghost_directions[k], map) == 1))
                                {
                                    old_ghost_directions[k] = ghost_directions[k];
                                    ghost_positions[k].y = position_ghost_souhaitee.y;
                                    ghost_textures[k] = GhostTexture(k, old_ghost_directions[k], renderer);
                                }
                            }
                            else{
                                if(position_ghost_souhaitee.y/tile_size == 0){
                                    ghost_positions[k].y = (N_Y_TILES-1)*tile_size + (tile_size-PACMAN_SIZE)/2;
                                }
                                else{
                                    if(IsWallGhost(position_ghost_souhaitee, old_ghost_directions[k], map) == 1){
                                    ghost_textures[k]= GhostTexture(k, old_ghost_directions[k], renderer);
                                    ghost_positions[k].y = position_ghost_souhaitee.y;
                                    }
                                }
                            }
                            break;
                        case SDLK_LEFT:
                            position_ghost_souhaitee.x = ghost_positions[k].x - 1;
                            position_ghost_souhaitee.y = ghost_positions[k].y;
                            if(OutsideMap(position_ghost_souhaitee, old_ghost_directions[k]) == 0){
                                if ((IsWallTurnGhost(position_ghost_souhaitee, ghost_directions[k], old_ghost_directions[k], map) == 1) && (IsWallGhost(position_ghost_souhaitee, ghost_directions[k], map) == 1))
                                {
                                    old_ghost_directions[k] = ghost_directions[k];
                                    ghost_positions[k].x = position_ghost_souhaitee.x;
                                    ghost_textures[k] = GhostTexture(k, old_ghost_directions[k], renderer);
                                }
                            }
                            else{
                                if(position_ghost_souhaitee.x/tile_size == 0){
                                    ghost_positions[k].x = (N_X_TILES-1)*tile_size + (tile_size-PACMAN_SIZE)/2;
                                }
                                else{
                                    if(IsWallGhost(position_ghost_souhaitee, old_ghost_directions[k], map) == 1){
                                    ghost_textures[k]= GhostTexture(k, old_ghost_directions[k], renderer);
                                    ghost_positions[k].x = position_ghost_souhaitee.x;
                                    }
                                }
                            }
                            break;
                        case SDLK_RIGHT:
                            position_ghost_souhaitee.x = ghost_positions[k].x + 1;
                            position_ghost_souhaitee.y = ghost_positions[k].y;
                            if(OutsideMap(position_ghost_souhaitee, old_ghost_directions[k]) == 0){
                                if ((IsWallTurnGhost(position_ghost_souhaitee, ghost_directions[k], old_ghost_directions[k], map) == 1) && (IsWallGhost(position_ghost_souhaitee, ghost_directions[k], map) == 1))
                                {
                                    old_ghost_directions[k] = ghost_directions[k];
                                    ghost_positions[k].x = position_ghost_souhaitee.x;
                                    ghost_textures[k] = GhostTexture(k, old_ghost_directions[k], renderer);
                                }
                            }
                            else{
                                if(position_ghost_souhaitee.x/tile_size == 0){
                                    ghost_positions[k].x = (N_X_TILES-1)*tile_size + (tile_size-PACMAN_SIZE)/2;
                                }
                                else{
                                    if(IsWallGhost(position_ghost_souhaitee, old_ghost_directions[k], map) == 1){
                                    ghost_textures[k]= GhostTexture(k, old_ghost_directions[k], renderer);
                                    ghost_positions[k].x = position_ghost_souhaitee.x;
                                    }
                                }
                            }
                            break;
                    }
                }

                // Update positions and textures
                ghost_position1 = ghost_positions[0];
                ghost_position2 = ghost_positions[1];
                ghost_position3 = ghost_positions[2];
                ghost_position4 = ghost_positions[3];

                if(ghosts_vulnerable == 0){
                    ghost_texture1 = ghost_textures[0];
                    ghost_texture2 = ghost_textures[1];
                    ghost_texture3 = ghost_textures[2];
                    ghost_texture4 = ghost_textures[3];
                }
            }

            // Transform pacgoms to path and update the score
            x = (pacman_position.x + pacman_position.w/2)/tile_size;
            y = (pacman_position.y + pacman_position.h/2)/tile_size;

            if(map[y][x] == PAC_GOMS){
                pacgom_restant -= 1;
                score += 10;
                map[y][x] = PATH;
                printf("Score: %d\n", score);
                // Now, the paint brush `renderer` will paint on the layer `map_texture`
                SDL_SetRenderTarget(renderer, map_texture);
                
                // Change the tile in a Path on the map
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                SDL_Rect path = {
                    .x = x*tile_size + (tile_size-gom_size)/2,
                    .y = y*tile_size + (tile_size-gom_size)/2,
                    .w = gom_size,
                    .h = gom_size,
                };
                SDL_RenderFillRect(renderer, &path);
                SDL_SetRenderTarget(renderer, NULL);
            }

            // Possibility to eat the ghosts during a little bit of times

            // If a certain amout of pacgom is eaten, ghosts become vulnerable
            if((pacgom_restant == (pacgoms_total/4)) || (pacgom_restant == (pacgoms_total/2)) || (pacgom_restant == 3*(pacgoms_total/4))){
                ghosts_vulnerable = 1;
                time_ghosts_vulnerable = SDL_GetTicks();
            }

            if((SDL_GetTicks() - time_ghosts_vulnerable > 15e3) && (SDL_GetTicks() > 16e3)){
                ghosts_vulnerable = 0;
                possibility_tobeeat[0] = 1;
                possibility_tobeeat[1] = 1;
                possibility_tobeeat[2] = 1;
                possibility_tobeeat[3] = 1;
            }

            //
            if(ghosts_vulnerable == 1){
                for(int k=0;k<4;k++){
                    //if pacman is on the same tile as the ghost and the ghost can also be eat
                    if(((pacman_position.y / tile_size == ghost_positions[k].y / tile_size) && (pacman_position.x / tile_size == ghost_positions[k].x / tile_size)) && (possibility_tobeeat[k] == 1)){
                        score += 200;
                        ghost_positions[k].x = (N_X_TILES/2) * tile_size + (tile_size - PACMAN_SIZE) / 2;
                        ghost_positions[k].y = (N_Y_TILES/2) * tile_size + (tile_size - PACMAN_SIZE) / 2;
                        possibility_tobeeat[k] = 0;
                        printf("Score: %d\n", score);
                    }
                    //if pacman is on the same tile as the ghost and the ghost canNOT be ea
                    else if(((pacman_position.y / tile_size == ghost_positions[k].y / tile_size) && (pacman_position.x / tile_size == ghost_positions[k].x / tile_size)) && (possibility_tobeeat[k] == 0)){
                        is_running = Defeat(renderer, end_screen, defeat, map_position, victory_rect, score);
                    }
                }
                
                // Ghosts Texture change if they are vulnerable
                time = SDL_GetTicks() - time_ghosts_vulnerable;
                if((time >= 10000 && time <= 10250) || (time >= 10500 && time <= 10750) || (time >= 11000 && time <= 11250) || (time >= 11500 && time <= 11750) || (time >= 12000 && time <= 12250) || (time >= 12500 && time <= 12750)
                    || (time >= 13000 && time <= 13250) || (time >= 13500 && time <= 13750) ||(time >= 14000 && time <= 14250) || (time >= 14500 && time <= 14750)){
                    ghost_texture1 = IMG_LoadTexture(renderer, "images/ghost-white-dizzy.png");
                    ghost_texture2 = IMG_LoadTexture(renderer, "images/ghost-white-dizzy.png");
                    ghost_texture3 = IMG_LoadTexture(renderer, "images/ghost-white-dizzy.png");
                    ghost_texture4 = IMG_LoadTexture(renderer, "images/ghost-white-dizzy.png");
                }
                else{
                    ghost_texture1 = IMG_LoadTexture(renderer, "images/ghost-blue-dizzy.png");
                    ghost_texture2 = IMG_LoadTexture(renderer, "images/ghost-blue-dizzy.png");
                    ghost_texture3 = IMG_LoadTexture(renderer, "images/ghost-blue-dizzy.png");
                    ghost_texture4 = IMG_LoadTexture(renderer, "images/ghost-blue-dizzy.png");
                }

                if(possibility_tobeeat[0] == 0){
                    ghost_texture1 = ghost_textures[0];
                }
                if(possibility_tobeeat[1] == 0){
                    ghost_texture2 = ghost_textures[1];
                }
                if(possibility_tobeeat[2] == 0){
                    ghost_texture3 = ghost_textures[2];
                }
                if(possibility_tobeeat[3] == 0){
                    ghost_texture4 = ghost_textures[3];
                }
            }
            //////////////////////

            // Clear the window: remove everything that was drawn
            SDL_RenderClear(renderer);
            // Draw the map texture in the window
            SDL_RenderCopy(renderer, map_texture, NULL, &map_position);
            // Draw the pacman texture on top of what was previously drawn
            SDL_RenderCopy(renderer, pacman_texture, NULL, &pacman_position);
            SDL_RenderCopy(renderer, ghost_texture1, NULL, &ghost_position1);
            SDL_RenderCopy(renderer, ghost_texture2, NULL, &ghost_position2);
            SDL_RenderCopy(renderer, ghost_texture3, NULL, &ghost_position3);
            SDL_RenderCopy(renderer, ghost_texture4, NULL, &ghost_position4);
            // Really show on the screen what we drew so far
            SDL_RenderPresent(renderer);

            // Wait 2 ms (reduce a bit processor usage and regulates speed of Pac-Man)
            SDL_Delay(2);
        }
    }
}
