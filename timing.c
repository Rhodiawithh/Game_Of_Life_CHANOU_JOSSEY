#ifndef _WIN32
#define _POSIX_C_SOURCE 199309L   /* needed for clock_gettime on Linux */
#endif

#include "timing.h"

#ifdef _WIN32 //for Windows because the function clock_gettime is not available on Windows
#include <windows.h>

double now_ms(void)
{
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return count.QuadPart * 1000.0 / freq.QuadPart;
}


#endif