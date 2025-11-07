cmake_minimum_required(VERSION 3.16)
project(LV_DEMO8_2 C)

set(CMAKE_C_STANDARD 11)

# 查找 SDL2
find_package(SDL2 REQUIRED)

# 包含目录
include_directories(
    .
    ${CMAKE_CURRENT_SOURCE_DIR}   # 包含 lv_conf.h 所在目录
    ${CMAKE_CURRENT_SOURCE_DIR}/lvgl
    lvgl
    lvgl/src
    main
)

# 收集所有 LVGL 源文件
file(GLOB_RECURSE LVGL_SOURCES lvgl/src/*.c)

# 可执行文件
add_executable(LV_DEMO8_2
    main.c
    ca.c
    nl2.c
     ${LVGL_SOURCES}
)

# 链接 SDL2
target_link_libraries(LV_DEMO8_2 SDL2::SDL2)
