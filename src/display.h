
#ifndef SCGL_DISPLAY_H
#define SCGL_DISPLAY_H

#include <stdbool.h>

#ifdef SCGL_BUILD_DLL
    #define SCGL_API __declspec(dllexport)
#else
    #define SCGL_API __declspec(dllimport)
#endif

SCGL_API bool scgl_display_create(int width, int height, const char *title);
SCGL_API void scgl_display_destroy(void);
SCGL_API void scgl_display_poll_events(void);
SCGL_API void scgl_display_set_title(const char *title);
SCGL_API void scgl_display_set_size(int width, int height);
SCGL_API bool scgl_display_is_close_requested(void);
SCGL_API bool scgl_display_is_fullscreen(void);
SCGL_API void scgl_display_set_fullscreen(bool status);
SCGL_API void scgl_display_toggle_fullscreen(void);
SCGL_API int scgl_display_get_width(void);
SCGL_API int scgl_display_get_height(void);
SCGL_API void scgl_display_swap_buffers(void);

SCGL_API bool scgl_display_is_active(void);
SCGL_API bool scgl_display_is_minimized(void);
SCGL_API void scgl_display_set_visible(bool visible);
SCGL_API void scgl_display_set_vsync(bool enabled);

#endif
