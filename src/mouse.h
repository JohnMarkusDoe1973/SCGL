#ifndef SCGL_MOUSE_H
#define SCGL_MOUSE_H

#include <stdbool.h>

#ifdef SCGL_BUILD_DLL
    #define SCGL_API __declspec(dllexport)
#else
    #define SCGL_API __declspec(dllimport)
#endif

#define SCGL_MOUSE_LEFT   0
#define SCGL_MOUSE_MIDDLE 1
#define SCGL_MOUSE_RIGHT  2

SCGL_API int scgl_mouse_get_x(void);
SCGL_API int scgl_mouse_get_y(void);
SCGL_API bool scgl_mouse_is_button_down(int buttonID);
SCGL_API int scgl_mouse_get_dwheel(void);
SCGL_API void scgl_mouse_set_grabbed(bool grabbed);
SCGL_API bool scgl_mouse_is_grabbed(void);
SCGL_API void scgl_mouse_toggle_visibility(void);
SCGL_API void scgl_mouse_set_visible(bool visible);
SCGL_API bool scgl_mouse_is_visible(void);
SCGL_API int scgl_mouse_get_dx(void);
SCGL_API int scgl_mouse_get_dy(void);
SCGL_API bool scgl_mouse_is_button_pressed(int buttonID);


#endif
