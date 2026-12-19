#include <stdbool.h>
#include "mouse.h"
#include "internal_mouse.h"

static int mouseX;
static int mouseY;
static int mouseDelta;
static bool mouseLMB;
static bool mouseRMB;
static bool mouseMMB;

int scgl_mouse_get_x(void)
{
    return mouseX;
}
int scgl_mouse_get_y(void)
{
    return mouseY;
}
void scgl_mouse_update_position(int x, int y){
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
