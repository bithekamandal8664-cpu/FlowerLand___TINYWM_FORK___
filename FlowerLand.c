/* TinyWM is written by Nick Welch <nick@incise.org> in 2005 & 2011.
 * and this is modified by Aronno <bithekamandal8664@gmail.com> in August 2026
 * This software is in the public domain
 * this software is now renamed as "FlowerLand"
 * and is provided AS IS, with NO WARRANTY. */

#include <X11/Xlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Flower.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

char terminal[64] = "xterm";
char bar[64] = "polybar";
char wallpaper[256] = "";
char FileMgr[256] = "thunar";

int first_run(void)
{
    char path[512];

    snprintf(path, sizeof(path),
             "%s/.config/FlowerLand/config", getenv("HOME"));

    if (access(path, F_OK) != 0) {
        int result = system("./intro");

        if (result != 0)
            return 1;
    }

    return 0;
}

void tile(Display *dpy, int screen, Window windows[], int window_count)
{
    int width = DisplayWidth(dpy, screen);
    int height = DisplayHeight(dpy, screen);

    for (int i = 0; i < window_count; i++) {
        if (i == 0)
            XMoveResizeWindow(dpy, windows[i], 0, 0,
                              width / 2, height);
        else
            XMoveResizeWindow(dpy, windows[i],
                              width / 2,
                              (i - 1) * height / (window_count - 1),
                              width / 2,
                              height / (window_count - 1));
    }

    XFlush(dpy);
}
void load_config(void){

    chdir(".config/FlowerLand");

    FILE *fp = fopen("config", "r");
    if (!fp) return;

    char line[256];

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "terminal=", 9) == 0)
            sscanf(line + 9, "%63s", terminal);

        else if (strncmp(line, "bar=", 4) == 0)
            sscanf(line + 4, "%63s", bar);

        else if(strncmp(line, "wallpaper=", 10) == 0)
            sscanf(line + 10, "%255s", wallpaper);
            
        else if(strncmp(line, "file-manager=", 13) == 0)
            sscanf(line + 13, " %255s", FileMgr);
    }

    fclose(fp);
}

int main(void)
{
    Display * dpy;
    Window windows[32];
    int window_count = 0;
    XWindowAttributes attr;
    XButtonEvent start;
    XEvent ev;
    
        if (first_run() !=0)
            return 1;

        load_config();

    if(!(dpy = XOpenDisplay(0x0))) return 1;
    int screen = DefaultScreen(dpy);
    
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("Q")), Mod4Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("E")), Mod1Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("Return")), Mod4Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("1")), Mod1Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabButton(dpy, 1, Mod1Mask, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeAsync, GrabModeAsync, None, None);
    XGrabButton(dpy, 3, Mod1Mask, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeAsync, GrabModeAsync, None, None);

       flower_launch(bar);
       flower_wallpaper(wallpaper);
    start.subwindow = None;
    for(;;)
    {
        XNextEvent(dpy, &ev);
 if (ev.type == MapRequest) {
    Window win = ev.xmaprequest.window;

    if (window_count < 32) {
        windows[window_count++] = win;
        XMapWindow(dpy, win);
        tile(dpy, screen, windows, window_count);
    }
        }
        if(ev.type == KeyPress && ev.xkey.keycode == XKeysymToKeycode(dpy, XStringToKeysym("E"))) {
               flower_launch(FileMgr);
        }
        if(ev.type == KeyPress && ev.xkey.keycode == XKeysymToKeycode(dpy, XStringToKeysym("1"))) {
               flower_launch(terminal);
        }
        if(ev.type == KeyPress && ev.xkey.keycode == XKeysymToKeycode(dpy, XStringToKeysym("Q"))) {
               flower_exit(dpy);
        }    
        if(ev.type == KeyPress && ev.xkey.subwindow != None)
            XRaiseWindow(dpy, ev.xkey.subwindow);
        else if(ev.type == ButtonPress && ev.xbutton.subwindow != None)
        {
            XGetWindowAttributes(dpy, ev.xbutton.subwindow, &attr);
            start = ev.xbutton;
        }
        else if(ev.type == MotionNotify && start.subwindow != None)
        {
            int xdiff = ev.xbutton.x_root - start.x_root;
            int ydiff = ev.xbutton.y_root - start.y_root;
            XMoveResizeWindow(dpy, start.subwindow,
                attr.x + (start.button==1 ? xdiff : 0),
                attr.y + (start.button==1 ? ydiff : 0),
                MAX(1, attr.width + (start.button==3 ? xdiff : 0)),
                MAX(1, attr.height + (start.button==3 ? ydiff : 0)));
        }
        else if(ev.type == ButtonRelease)
            start.subwindow = None;
    }
}
