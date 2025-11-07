// main.c
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <SDL2/SDL.h>
#include "lvgl.h"
// #include "ca.c"

#define MY_DISP_HOR_RES    480
#define MY_DISP_VER_RES    320

/* SDL 资源 */
static SDL_Window * window;
static SDL_Renderer * renderer;
static SDL_Texture * texture;
static uint32_t * sdl_buffer;

/* 鼠标状态（全局，供 read_cb 使用） */
static struct {
    int x;
    int y;
    bool left_pressed;
} g_mouse_state = {0, 0, false};

/* ------------------ DISPLAY FLUSH ------------------ */
static inline uint32_t lv_color_to_sdl(lv_color_t color)
{
    uint8_t r = (color.full >> 16) & 0xFF;
    uint8_t g = (color.full >>  8) & 0xFF;
    uint8_t b = (color.full      ) & 0xFF;
    return (0xFF << 24) | (r << 16) | (g << 8) | b; // ARGB8888
}

static void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p)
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
static void mouse_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    // 限制坐标范围，防止越界
    int x = g_mouse_state.x;
    int y = g_mouse_state.y;
    x = x < 0 ? 0 : (x >= MY_DISP_HOR_RES ? MY_DISP_HOR_RES - 1 : x);
    y = y < 0 ? 0 : (y >= MY_DISP_VER_RES ? MY_DISP_VER_RES - 1 : y);

    data->point.x = x;
    data->point.y = y;
    data->state = g_mouse_state.left_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
    printf("Reporting to LVGL: %d, %d (from g_mouse_state: %d, %d)\n", \
        x, y, g_mouse_state.x, g_mouse_state.y);
}

/* ------------------ SDL INIT ------------------ */
static void sdl_init(void)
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
    SDL_ShowCursor(SDL_DISABLE); // 使用 LVGL 自己的光标（可选）
}

/* ------------------ MAIN ------------------ */
int main(void)
{
    /* LVGL init */
    lv_init();
    sdl_init();

    /* Register display */
    static lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf[MY_DISP_HOR_RES * MY_DISP_VER_RES];
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, MY_DISP_HOR_RES * MY_DISP_VER_RES);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = MY_DISP_HOR_RES;
    disp_drv.ver_res = MY_DISP_VER_RES;
    disp_drv.flush_cb = disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    /* Register mouse input */
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = mouse_read;  // 👈 指向 main.c 中的函数
    lv_indev_t * mouse = lv_indev_drv_register(&indev_drv);

    /* Create UI */
    lv_obj_t * scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0xffffff), 0);

    lv_obj_t * label = lv_label_create(scr);
    lv_label_set_text(label, "Hello LVGL! Click the button.");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, -30);

    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 120, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 30);

    lv_obj_t * btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click me");


 
    // /* Optional: show cursor */
    extern const lv_img_dsc_t nl2;
    lv_obj_t * cursor =  lv_img_create(scr); //label
    lv_img_set_src(cursor, &nl2 ); //可以换成自己的.c文件
    lv_indev_set_cursor(mouse, cursor); // 或保存 indev 指针更准确

//     lv_obj_t * cursor = lv_label_create(scr);
// lv_label_set_text(cursor, "X");
// lv_obj_set_style_text_color(cursor, lv_color_black(), 0);
// lv_indev_set_cursor(lv_indev_get_act(), cursor);


//lv_indev_set_cursor(lv_indev_get_act(), cursor);
    /* Main loop */
    bool quit = false;
    SDL_Event event;


    Uint32 last_tick = SDL_GetTicks();

    while (!quit) {
        // Handle SDL events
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
                    // 保持按键状态（处理拖拽）
                    break;
                case SDL_WINDOWEVENT:
                    if (event.window.event == SDL_WINDOWEVENT_CLOSE)
                        quit = true;
                    break;
                default:
                    break;
            }
        }

         Uint32 current_tick = SDL_GetTicks();
         lv_tick_inc(current_tick - last_tick);
        last_tick = current_tick;
        lv_timer_handler(); // This will call mouse_read automatically
        SDL_Delay(5);
    }

    /* Cleanup */
    free(sdl_buffer);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}