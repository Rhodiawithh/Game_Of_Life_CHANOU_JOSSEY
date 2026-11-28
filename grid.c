#include <stdio.h>
#include "grid.h"
#include "world.h"



//Draw the grid 
void display_world(const uint64_t *world, int width, int height, int x)
{
    printf("\033[H");   // put cursor at the top-left 
    printf("Generation %d\n", x);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) 
        {
            if (get_cell_state(world, width, height, x, y, EDGE))
            {
                 putchar('*');
            }
             
            else
            {
                    putchar('.');
            }
        }
        putchar('\n');
    }
    fflush(stdout);
}

//Clear the buffer
void clear_screen(void)
{
    printf("\033[2J");
}


// Load a pattern from our text file ('*' = alive, '.' = dead) and return1 (success) or 0 (error)
int load_world(const char *filename, uint64_t *world, int width, int height)
{
    int x = 0;
    int y = 0;
    int c;

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf(" cannot open %s\n", filename);
        return 0;
    }

 
    while ((c = fgetc(f)) != EOF) {
        if (c == '*') {
            if (x < width && y < height)   //ignore cells outside the grid 
                set_cell(world, width, x, y, 1);
            x++;
        } 
        else if (c == '.') 
        {
            x++;
        } 
        else if (c == '\n') 
        {
            y++;
            x = 0;
        }
    }

    fclose(f);
    return 1;
}

//Save the grid in a text file
int save_world(const char *filename, const uint64_t *world, int width, int height)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) 
    {
        printf(" cannot write %s\n", filename);
        return 0;
    }

    for (int y = 0; y < height; y++) 
    {
        for (int x = 0; x < width; x++) 
        {
            if (get_cell_state(world, width, height, x, y, EDGE))
            {
                fputc('*', f);
            }
                
            else
            {
                fputc('.', f);
            }
                
        }
        fputc('\n', f);
    }

    fclose(f);
    return 1;
}

