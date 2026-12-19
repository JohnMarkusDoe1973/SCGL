#ifndef SCGL_MOUSE_H
#define SCGL_MOUSE_H

#include <stdbool.h>

#ifdef SCGL_BUILD_DLL
    #define SCGL_API __declspec(dllexport)
#else
    #define SCGL_API __declspec(dllimport)
#endif

SCGL_API int scgl_mouse_get_x(void);
SCGL_API int scgl_mouse_get_y(void);
SCGL_API bool scgl_mouse_is_button_down(int buttonID);
SCGL_API int scgl_mouse_get_dwheel(void);

#endif
