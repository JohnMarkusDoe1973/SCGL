#ifndef SCGL_INTERNAL_MOUSE_H
#define SCGL_INTERNAL_MOUSE_H

#include <stdbool.h>

void scgl_mouse_update_position(int x, int y);
void scgl_mouse_update_status(int buttonID, bool status);
void scgl_mouse_set_dwheel(int delta);

#endif

