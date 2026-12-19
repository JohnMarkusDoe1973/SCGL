#include <stdbool.h>
#include "keyboard.h"
#include "internal_keyboard.h"

static bool keys[256];

bool scgl_keyboard_is_key_down(int key)
{
    if(key>=0 && key < 256)
    {
        return keys[key];
    } else return false;
}

void scgl_keyboard_update_key(int key, bool status)
{
    if(key>=0 && key < 256)
    {
        keys[key] = status;
    }
}
