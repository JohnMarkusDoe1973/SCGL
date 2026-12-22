#ifndef SCGL_TIMER_H
#define SCGL_TIMER_H

#include <stdbool.h>

#ifdef SCGL_BUILD_DLL
    #define SCGL_API __declspec(dllexport)
#else
    #define SCGL_API __declspec(dllimport)
#endif

SCGL_API double scgl_timer_get_time(void);
SCGL_API void scgl_timer_reset(void);
SCGL_API void scgl_timer_sleep(unsigned int ms); // milliseconds

#endif
