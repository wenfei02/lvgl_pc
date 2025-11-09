#ifndef DEV_REG_H
#define DEV_REG_H
#include "lvgl.h"
#include <SDL2/SDL.h>

#define MY_DISP_HOR_RES    480
#define MY_DISP_VER_RES    320


typedef bool sdl_quit_state;
typedef  struct {
    int x;
    int y;
    bool left_pressed;
}  mouse ;
//= {0, 0, false}; g_mouse_state


typedef struct sdl_source{
 SDL_Window * window;
 SDL_Renderer * renderer;
 SDL_Texture * texture;
 uint32_t * sdl_buffer;

} h_sdll;



uint32_t lv_color_to_sdl(lv_color_t color);
void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p);
void mouse_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
void sdl_init(h_sdll * sdl_handler);
int clean_sdl(h_sdll * sdl_handler);
void sdl_event_handler(sdl_quit_state * qflag);
#endif