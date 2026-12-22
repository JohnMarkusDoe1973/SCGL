#include <windows.h>
#include "timer.h"

static double timeOffset = 0.0;

double scgl_timer_get_time(void)
{
    LARGE_INTEGER ticks;
    LARGE_INTEGER frequency;
    if (!QueryPerformanceCounter(&ticks)) return -1;
    if (!QueryPerformanceFrequency(&frequency)) return -1;
    return (double)ticks.QuadPart/frequency.QuadPart - timeOffset;
}

void scgl_timer_reset(void)
{
    timeOffset += scgl_timer_get_time();
}

void scgl_timer_sleep(unsigned int ms)
{
    Sleep(IntToDWord(ms));
}
