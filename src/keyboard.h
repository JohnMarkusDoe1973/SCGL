#ifndef SCGL_KEYBOARD_H
#define SCGL_KEYBOARD_H

#include <stdbool.h>
#include "keys.h"

#ifdef SCGL_BUILD_DLL
    #define SCGL_API __declspec(dllexport)
#else
    #define SCGL_API __declspec(dllimport)
#endif

SCGL_API bool scgl_keyboard_is_key_down(int key);
SCGL_API bool scgl_keyboard_is_key_pressed(int key);

#endif
