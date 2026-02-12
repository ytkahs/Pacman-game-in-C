#ifndef _PARAM_H
#define _PARAM_H

#define RENDER_SCALE 0.7

#define N_X_TILES 28
#define N_Y_TILES 29

#define PACMAN_SIZE 32


enum tile_type_e {
    WALL = 0,
    PAC_GOMS,
    PACMAN_START,
    GHOST_ZONE,
    GHOST_DOORS,
    GHOST1_START,
    GHOST2_START,
    GHOST3_START,
    GHOST4_START,
    PATH,
};


#endif