#include <stdbool.h>
#include <stdint.h>
#include "keyboard.h"
#include "internal_keyboard.h"

#define KEY_DOWN    0x01
#define KEY_PRESSED 0x02

static uint8_t keys[256];

bool scgl_keyboard_is_key_down(int key)
{
    if (key >= 0 && key < 256)
    {
        return (keys[key] & KEY_DOWN) != 0;
    }
    return false;
}

bool scgl_keyboard_is_key_pressed(int key)
{
    if (key >= 0 && key < 256)
    {
        bool pressed = (keys[key] & KEY_PRESSED) != 0;
        keys[key] &= ~KEY_PRESSED;
        return pressed;
    }
    return false;
}

bool scgl_keyboard_is_key_down(int key)
{
    return key >= 0 && key < 256 && (keys[key] & KEY_DOWN);
}
