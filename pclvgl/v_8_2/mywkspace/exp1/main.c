// @file main.c
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include "lvgl.h"
#include <SDL2/SDL.h>

#include "platform_sdl.h"//外设注册
#include "gui_app.h"
extern  mouse g_mouse_state;
/* ------------------ MAIN ------------------ */
int main(void)
{
    /* LVGL init */
    lv_init();

    h_sdll h;
    sdl_init(&h);

    disp_mouse_register();

    //create_dropdown();
    create_tabview_demo();
    /* Main loop */
    //bool quit = false;
    sdl_quit_state qflag = false;//SDL判断退出条件



    Uint32 last_tick = SDL_GetTicks();//调用硬件平台

    while (!qflag) {
        // Handle SDL events
        sdl_event_handler( &qflag);

        Uint32 current_tick = SDL_GetTicks();
        lv_tick_inc(current_tick - last_tick);
        last_tick = current_tick;
        lv_timer_handler(); // This will call mouse_read automatically
        SDL_Delay(5);
    }

    /* Cleanup */
    clean_sdl(&h);

    return 0;
}