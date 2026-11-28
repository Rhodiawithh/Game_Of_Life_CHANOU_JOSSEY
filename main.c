#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world.h"
#include "grid.h"
#include "timing.h"

// The grid wudth and heigh
#define MAX_DISPLAY_W 100
#define MAX_DISPLAY_H 50

// Convert the --boundary word into a mode.
int parse_boundary(const char *s)
{
    if (strcmp(s, "edge") == 0) 
    {
        return EDGE;
    }  
    if (strcmp(s, "torus") == 0)  
    {
        return TOROIDAL;
    }  
    if (strcmp(s, "mirror") == 0)
    {
        return MIRROR;
    }   
    if (strcmp(s, "rim") == 0)   
    {
       return ALIVE_RIM;
    }   
    return -1;
}

void print_usage(void)
{
    printf("Usage: ./lifegame --width W --height H --gens N " "--boundary edge|torus|mirror|rim --in file.txt " "--out result.txt --target-hz HZ\n");
}

int main(int argc, char *argv[])
{
    // Default values 
    int width = 40;
    int height = 20;
    int gens = 100;
    int mode = EDGE;
    int hz = 60;
    char *in = NULL;
    char *out = "result.txt";

    // Step 7 read the command line options
    for (int i = 1; i < argc; i++) {
        if (i + 1 >= argc) {             // every option has a value 
            print_usage();
            return 1;
        }
        if (strcmp(argv[i], "--width") == 0)     
        {
            width = atoi(argv[i + 1]);
        }
        else if (strcmp(argv[i], "--height") == 0)   
        {
            height = atoi(argv[i + 1]);
        }
        else if (strcmp(argv[i], "--gens") == 0)      
        {
            gens = atoi(argv[i + 1]);
        }
        else if (strcmp(argv[i], "--target-hz") == 0) 
        {
            hz = atoi(argv[i + 1]);
        }
        else if (strcmp(argv[i], "--boundary") == 0)  
        {
            mode = parse_boundary(argv[i + 1]);
        }
        else if (strcmp(argv[i], "--in") == 0)        
        {
            in = argv[i + 1];
        }
        else if (strcmp(argv[i], "--out") == 0)       
        {
            out = argv[i + 1];
        }
        else {
            printf("Unknown option: %s\n", argv[i]);
            print_usage();
            return 1;
        }
        i++;                             
    }

    // Check the values 
    if (width <= 0 || height <= 0 || gens < 0 || hz <= 0 || mode == -1) 
    {
        printf("Error: invalid argument.\n");
        print_usage();
        return 1;
    }

    //Step 2 memory two grids in 64 KB 
    if (width > 4096 || height > 4096 || 2 * world_words(width, height) * 8 > MAX_MEMORY) 
    {
        printf("World exceed 64 KiB\n");
        return 1;
    }

    int words = world_words(width, height);
    uint64_t *current = calloc(words, sizeof(uint64_t));
    uint64_t *next = calloc(words, sizeof(uint64_t));
    if (current == NULL || next == NULL) 
    {
        printf("Failed to allocate memory\n");
        free(current);
        free(next);
        return 1;
    }

    // Step 6 initial pattern from file
    if (in != NULL) 
    {
        if (load_world(in, current, width, height) == 0) {
            free(current);
            free(next);
            return 1;
        }
    } else if (width >= 3 && height >= 3) 
    {
        set_cell(current, width, width / 2 - 1, height / 2, 1);
        set_cell(current, width, width / 2, height / 2, 1);
        set_cell(current, width, width / 2 + 1, height / 2, 1);
    }

    //Display the grid 
    int show = (width <= MAX_DISPLAY_W && height <= MAX_DISPLAY_H);
    double period = 1000.0 / hz;   //budget in ms 

    //timing statistics 
    double total = 0.0;
    double worst = 0.0;
    int missed = 0;

    if (show) 
    {
        clear_screen();
        display_world(current, width, height, 0);
    }

    for (int g = 1; g <= gens; g++)
     {
        double start = now_ms();
        next_generation(current, next, width, height, mode);
        double t = now_ms() - start;     

        total = total + t;
        if (t > worst)
        {
            worst = t;
        }
        
        if (t > period)
        {
            missed++;

        }
        
        // Swap the two grids 
        uint64_t *temp = current;
        current = next;
        next = temp;

        if (show)
        {
            display_world(current, width, height, g);
        }

        // Wait for the rest of the frame to respect target rate
while (now_ms() - start < period) 
{
    // do nothing 
}
    }

    //Step 6 save the final grid 
    save_world(out, current, width, height);

    // Step 5 report 
    if (gens > 0) {
        double average = total / gens;
        printf("\n=== Timing (%dx%d, %d generations) ===\n", width, height, gens);
        printf("Target       : %d Hz (%.3f ms per frame)\n", hz, period);
        printf("Average time : %f ms\n", average);
        printf("Worst time   : %f ms\n", worst);
        printf("Jitter       : %f ms\n", worst - average);
        printf("Missed frames: %d\n", missed);
    }
    printf("Final grid saved to %s\n", out);

    free(current);
    free(next);
    return 0;
}