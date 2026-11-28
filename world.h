#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

#define MAX_MEMORY (64 * 1024)   /* 64 KiB for BOTH grids */

// Boundaries  
#define EDGE      1
#define TOROIDAL  2
#define MIRROR    3
#define ALIVE_RIM 4

int  world_words(int width, int height);
void set_cell(uint64_t *world, int width, int x, int y, int state);
int  get_cell_state(const uint64_t *world, int width, int height, int x, int y, int mode);
int  num_neighbors(const uint64_t *world, int width, int height, int x, int y, int mode);
int  get_next_state(int alive, int neighbors);
void next_generation(const uint64_t *current, uint64_t *next, int width, int height, int mode);

#endif
