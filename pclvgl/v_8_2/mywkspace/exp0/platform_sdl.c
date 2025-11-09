/*
@file sdl_register.c
@breif 硬件平台相关的设备函数，如显示设备刷新dsip_flush可以根据具体设备优化写法，一行用char更新或者dma啥的
@note 这里提供了lv部件的回掉函数，如鼠标检测mouse_read，或者触摸屏幕检测等
*/
#include <SDL2/SDL.h>
#include "lvgl.h"
#include "platform_sdl.h"

/* SDL 资源 */
static SDL_Window * window;
static SDL_Renderer * renderer;
static SDL_Texture * texture;
static uint32_t * sdl_buffer;

mouse g_mouse_state= {0, 0, false};

/* 鼠标状态（全局，供 read_cb 使用） */

/* ------------------ DISPLAY FLUSH ------------------ */
  uint32_t lv_color_to_sdl(lv_color_t color)
{
    uint8_t r = (color.full >> 16) & 0xFF;
    uint8_t g = (color.full >>  8) & 0xFF;
    uint8_t b = (color.full      ) & 0xFF;
    return (0xFF << 24) | (r << 16) | (g << 8) | b; // ARGB8888
}

 void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p)
{
    int32_t w = area->x2 - area->x1 + 1;
    int32_t h = area->y2 - area->y1 + 1;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            uint32_t c32 = lv_color_to_sdl(color_p[y * w + x]);
            sdl_buffer[(area->y1 + y) * MY_DISP_HOR_RES + (area->x1 + x)] = c32;
        }
    }

    SDL_UpdateTexture(texture, NULL, sdl_buffer, MY_DISP_HOR_RES * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    lv_disp_flush_ready(disp_drv);
}

/* ------------------ MOUSE INPUT ------------------ */
 void mouse_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    // 限制坐标范围，防止越界
    int x = g_mouse_state.x;
    int y = g_mouse_state.y;
    x = x < 0 ? 0 : (x >= MY_DISP_HOR_RES ? MY_DISP_HOR_RES - 1 : x);
    y = y < 0 ? 0 : (y >= MY_DISP_VER_RES ? MY_DISP_VER_RES - 1 : y);

    data->point.x = x;
    data->point.y = y;
    data->state = g_mouse_state.left_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
    //printf("Reporting to LVGL: %d, %d (from g_mouse_state: %d, %d)\n", \
        x, y, g_mouse_state.x, g_mouse_state.y);
}

/* ------------------ SDL INIT ------------------ */
 void sdl_init(h_sdll * sdl_handler)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        exit(1);
    }

    window = SDL_CreateWindow("LVGL SDL Demo",
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              MY_DISP_HOR_RES, MY_DISP_VER_RES,
                              SDL_WINDOW_SHOWN );
    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        exit(1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    texture = SDL_CreateTexture(renderer,
                                SDL_PIXELFORMAT_ARGB8888,
                                SDL_TEXTUREACCESS_STATIC,
                                MY_DISP_HOR_RES, MY_DISP_VER_RES);
    sdl_buffer = malloc(MY_DISP_HOR_RES * MY_DISP_VER_RES * sizeof(uint32_t));
    SDL_ShowCursor(SDL_ENABLE); // 使用 LVGL 自己的光标（可选） SDL_DISABLE

    //存储初始化时候关键部件的指针结构体，方便后续释放
    sdl_handler->window=window;
    sdl_handler->sdl_buffer=sdl_buffer;
    sdl_handler->texture=texture;
    sdl_handler->renderer=renderer;

}

int clean_sdl(h_sdll * sdl_handler){

    if(NULL==sdl_handler) {

        return -1;
        printf("NULL input pointer\r\n");

    }

    free(sdl_handler->sdl_buffer); //此处的函数释放或者消除要和init创建的资源一一对应
    SDL_DestroyTexture(sdl_handler->texture);
    SDL_DestroyRenderer(sdl_handler->renderer);
    SDL_DestroyWindow(sdl_handler->window);
    SDL_Quit();


}


void sdl_event_handler(sdl_quit_state * qflag)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    g_mouse_state.left_pressed = true;
                    g_mouse_state.x = event.button.x;
                    g_mouse_state.y = event.button.y;
                }
                break;
            case SDL_MOUSEBUTTONUP:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    g_mouse_state.left_pressed = false;
                    g_mouse_state.x = event.button.x;
                    g_mouse_state.y = event.button.y;
                }
                break;
            case SDL_MOUSEMOTION:
                g_mouse_state.x = event.motion.x;
                g_mouse_state.y = event.motion.y;
                break;
            case SDL_WINDOWEVENT:
                if (event.window.event == SDL_WINDOWEVENT_CLOSE) {
                    // 通知主循环退出（可通过全局变量或回调）
                    // extern volatile bool g_platform_quit;
                    // g_platform_quit = true;
                    *qflag = true;
                }
                break;
            default:
                break;
        }
    }
}
