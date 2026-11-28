
#ifndef GRID_H
#define GRID_H
 
#include <stdint.h>
 
int  load_world(const char *filename, uint64_t *world, int width, int height);
int  save_world(const char *filename, const uint64_t *world, int width, int height);
void clear_screen(void);
void display_world(const uint64_t *world, int width, int height, int x);
 
#endif