#include "world.h"

/* Number of uint64_t needed to store width*height bits */
int world_words(int width, int height)
{
    int cells = width * height;
    return (cells + 63) / 64;
}

/* Set one bit to 1 (alive) or 0 (dead) */
void set_cell(uint64_t *world, int width, int x, int y, int state)
{
    int index = y * width + x;
    int word = index / 64;
    int bit = index % 64;

    if (state == 1)
        world[word] = world[word] | (1ULL << bit);
    else
        world[word] = world[word] & ~(1ULL << bit);
}

/* Read one cell, handling the 4 boundary modes */
int get_cell_state(const uint64_t *world, int width, int height, int x, int y, int mode)
{
    int outside = (x < 0 || x >= width || y < 0 || y >= height);

    if (outside) {
        if (mode == EDGE)
            return 0;
        if (mode == ALIVE_RIM)
            return 1;
        if (mode == TOROIDAL) {          /* wrap around like Pac-Man */
            x = (x + width) % width;
            y = (y + height) % height;
        }
        if (mode == MIRROR) {            /* reflect back onto the border cell */
            if (x < 0) x = 0;
            if (x >= width) x = width - 1;
            if (y < 0) y = 0;
            if (y >= height) y = height - 1;
        }
    }

    int index = y * width + x;
    int word = index / 64;
    int bit = index % 64;
    return (world[word] >> bit) & 1;
}

/* Count the 8 neighbours */
int num_neighbors(const uint64_t *world, int width, int height, int x, int y, int mode)
{
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0)
                continue;
            count = count + get_cell_state(world, width, height, x + dx, y + dy, mode);
        }
    }
    return count;
}

/* Conway's rules */
int get_next_state(int alive, int neighbors)
{
    if (alive == 1 && (neighbors == 2 || neighbors == 3))
        return 1;          /* survival */
    if (alive == 0 && neighbors == 3)
        return 1;          /* birth */
    return 0;              /* death */
}

/* Compute the whole next grid into a second buffer ("shadow world") */
void next_generation(const uint64_t *current, uint64_t *next, int width, int height, int mode)
{
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int alive = get_cell_state(current, width, height, x, y, mode);
            int n = num_neighbors(current, width, height, x, y, mode);
            set_cell(next, width, x, y, get_next_state(alive, n));
        }
    }
}