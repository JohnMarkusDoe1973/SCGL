#include <stdbool.h>
#include <windows.h>
#include "mouse.h"
#include "internal_mouse.h"
#include "internal_display.h"

static int mouseX;
static int mouseY;
static int mouseDelta; // Scroll wheel delta.
static int mouseDX;
static int mouseDY;
static bool mouseLMB;
static bool mouseRMB;
static bool mouseMMB;
static bool localGrab;
static bool mouseVisible = true;
static bool held[3];

int scgl_mouse_get_x(void)
{
    return mouseX;
}
int scgl_mouse_get_y(void)
{
    return mouseY;
}
void scgl_mouse_update_position(int x, int y){
    mouseDX += x - mouseX;
    mouseDY += y - mouseY;

    mouseX = x;
    mouseY = y;
}
bool scgl_mouse_is_button_down(int buttonID){
        if(buttonID==0)
        {
            return mouseLMB;
        }
        else if(buttonID==1)
        {
            return mouseMMB;
        }
        else if(buttonID==2)
        {
            return mouseRMB;
        } return false;
}
void scgl_mouse_update_status(int buttonID, bool status){
        if(buttonID==0)
        {
            mouseLMB = status;
        }
        else if(buttonID==1)
        {
            mouseMMB = status;
        }
        else if(buttonID==2)
        {
            mouseRMB = status;
        }
}

int scgl_mouse_get_dwheel(void){
    int tempDelta = mouseDelta;
    mouseDelta = 0;
    return tempDelta;
}

void scgl_mouse_set_dwheel(int delta){
    mouseDelta += delta;
}

void scgl_mouse_set_grabbed(bool grabbed){
    if(grabbed)
    {
        HWND hwnd = scgl_display_get_hwnd();
        RECT rect;
        GetClientRect(hwnd, &rect);
        MapWindowPoints(hwnd, HWND_DESKTOP, (LPPOINT)&rect, 2);
        ClipCursor(&rect);
        localGrab = true;
    } else
    {
        ClipCursor(NULL);
        localGrab = false;
    }
}
bool scgl_mouse_is_grabbed(void){
    return localGrab;
}

void scgl_mouse_toggle_visibility(void) {
    scgl_mouse_set_visible(!mouseVisible);
}

void scgl_mouse_set_visible(bool visible) {
    if(visible != mouseVisible) ShowCursor(visible);
    mouseVisible = visible;
}

bool scgl_mouse_is_visible(void) {
    return mouseVisible;
}

int scgl_mouse_get_dx(void)
{
    int tempDX = mouseDX;
    mouseDX = 0;
    return tempDX;
}
int scgl_mouse_get_dy(void)
{
    int tempDY = mouseDY;
    mouseDY = 0;
    return tempDY;
}

bool scgl_mouse_is_button_pressed(int buttonID)
{
    if (buttonID >= 0 && buttonID <= 2)
    {
        bool edge = scgl_mouse_is_button_down(buttonID) && !held[buttonID];
        held[buttonID] = scgl_mouse_is_button_down(buttonID);
        return edge;
    } else return 0;
}
