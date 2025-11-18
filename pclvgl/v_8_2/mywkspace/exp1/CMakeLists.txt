cmake_minimum_required(VERSION 3.16)
project(exp1 C)

set(CMAKE_C_STANDARD 11)

# 查找 SDL2
find_package(SDL2 REQUIRED)

# 包含目录
include_directories(
    .
    ${CMAKE_CURRENT_SOURCE_DIR}   # 包含 lv_conf.h 所在目录
    ${CMAKE_CURRENT_SOURCE_DIR}/lvgl
    lvgl/src
    
)

# 收集所有 LVGL 源文件
file(GLOB_RECURSE LVGL_SOURCES lvgl/src/*.c)

# 可执行文件
add_executable(exp1
    main.c
    nl2.c
    platform_sdl.c
    gui_app.c
     ${LVGL_SOURCES}
)

# 链接 SDL2
target_link_libraries(exp1 SDL2::SDL2)
