/*
@file gui_app.c 
@breif 一些调用lv产生的组件函数 ,大部分与硬件平台无关
@note 注册设备的回掉函数与硬件平台有关，如disp_flush()，实现是在sdl_register.c内
*/

#include "lvgl.h"
#include "platform_sdl.h"
#include "gui_app.h"

#define PINK_L 0xD262FC
#define PINK_D 0xBF47ED
#define PURPLE 0x410F42
#define BLUE1  0X4772FC
#define WHITE0 0XFFF7F7
#define PURPLE1 0X9B4FFF



#define COLOR_RED     0xE66767
#define COLOR_ORANGE  0xE6AB6C
#define COLOR_YELLOW  0xF2ED68
#define COLOR_GREEN   0x91F268
#define COLOR_CYAN    0x68F2C6
#define COLOR_BLUE    0x5DC5F0
#define COLOR_PURPLE  0xB22CDB


/*
@name dropdown_click_cb 
按下后的回掉函数 放在前面才行 ，static只在本文件内调用
@note 列表未展开和展开是两个对象，当需要改变展开后的样式，需要在回掉函数获取与当前对象，再修改
*/
static void dropdown_click_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    uint16_t select_indev=0;
    uint16_t select_all_cnt=0;
    char list_txt[64]={};//64可以替换，一般列表文本不宜多

    if (code == LV_EVENT_CLICKED) {
        // 用户点击了下拉列表的主按钮（即将展开或已展开）
        LV_LOG_USER("-dropdown was clicked (user wants to open menu)");
        lv_obj_t * dpllst=lv_dropdown_get_list(obj); //获取下拉列表展开状态下的对象
        
        if(dpllst != NULL) {
            lv_obj_set_style_border_color(dpllst,lv_color_black(),0);
            lv_obj_set_style_bg_color(dpllst, lv_color_hex(PINK_L), LV_PART_MAIN);//底色
            lv_obj_set_style_bg_color(dpllst, lv_color_hex(BLUE1), LV_PART_SELECTED);// 修改选中颜色
        }

        printf("\nclick\n");
               
    }

    else if (code == LV_EVENT_VALUE_CHANGED){
        printf("\nchanged\n");
        lv_dropdown_get_selected_str(obj,list_txt,64); //此处必须是主按钮对象，不是选中后的列表对象
        select_indev=lv_dropdown_get_selected(obj);
        select_all_cnt=lv_dropdown_get_option_cnt(obj);
        printf("all: %d select indev: %d,%s\n",select_all_cnt,select_indev,list_txt);    //看起来像是“下一次点击才打印”，其实是缓冲导致的视觉延迟！   

    }

}//dropdown_click_cb

static void btn_cb(lv_event_t * e){
    
    static int j=0;
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    if(code==LV_EVENT_PRESSED) {
    j=(j<6)?(++j):0;
        switch (j) {
                case 0 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_RED), 0); break; }
                case 1 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_ORANGE), 0); break; }
                case 2 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_YELLOW), 0); break; }
                case 3 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_GREEN), 0); break; }
                case 4 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_CYAN), 0); break; }
                case 5 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_BLUE), 0); break; }
                case 6 : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(COLOR_PURPLE), 0); break; }
                default : {lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(WHITE0), 0); break; }
        }

    }

}//btn_cb

     

void disp_mouse_register(void){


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

    //scr_create();
    /* Optional: show cursor */
    extern const lv_img_dsc_t nl2;
    lv_obj_t * cursor =  lv_img_create(lv_scr_act()); //label
    lv_img_set_src(cursor, &nl2 ); //可以换成自己的.c文件
    lv_indev_set_cursor(mouse, cursor); // 或保存 indev 指针更准确


}


void scr_create(void){

     /* Create UI */
    lv_obj_t * scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(PINK_D), 0); //粉色

    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_set_style_bg_color(btn,lv_color_hex(PURPLE1),0);//紫色按钮
    lv_obj_set_size(btn, 120, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 30);

    lv_obj_t * label = lv_label_create(scr);
    lv_label_set_text(label, "Hello LVGL! Dropdown list example.");
    lv_obj_align_to(label,btn, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);



    lv_obj_t * btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click me");
    lv_obj_add_event_cb(btn, btn_cb, LV_EVENT_PRESSED, NULL);//按键回调

    

}

/*
@name create_dropdown
@brief 创建下拉列表
*/
void create_dropdown(void){
    
    lv_coord_t dp_w;
    lv_font_t dp_font;
     /* 根据屏幕宽度选择字体和列表宽度 */ 
 
    if (lv_disp_get_hor_res(NULL) <= 320)  
    { 
        dp_font = lv_font_montserrat_14; //lv_conf.h 配置
        dp_w = 90; 
    } 
    else if (lv_disp_get_hor_res(NULL) <= 480)  
    { 
        dp_font = lv_font_montserrat_18; 
        dp_w = 120; 
    } 
    else  
    { 
        dp_font = lv_font_montserrat_22; 
        dp_w = 150; 
    }

    lv_obj_t *scr=lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(WHITE0), 0); //屏幕背景

    lv_obj_t *dplst = lv_dropdown_create(scr);
    lv_dropdown_set_options(dplst,"LJ\nGG\nFei\nDog");
    lv_dropdown_set_text(dplst,"C2H2 list ");
    lv_dropdown_set_selected_highlight(dplst,true);//创建列表

    //列表2
    lv_obj_t *dplst2 = lv_dropdown_create(scr);
    lv_dropdown_set_options(dplst2,"UCAS\nSHU\nFZU\nHITSZ");
    lv_dropdown_set_text(dplst2,"School");
    lv_dropdown_set_selected_highlight(dplst2,true);//创建列表
    //列表2

    static lv_style_t style_dplst;
    lv_style_init(&style_dplst);
    lv_style_set_bg_color(&style_dplst,lv_color_hex(PINK_D));
    lv_style_set_bg_opa(&style_dplst, LV_OPA_30);  
    lv_style_set_border_color(&style_dplst, lv_color_black());

    lv_obj_add_style(dplst,&style_dplst,LV_PART_MAIN);//列表主按钮样式
    lv_obj_add_style(dplst2,&style_dplst,LV_PART_MAIN);//列表2主按钮样式

   
    lv_obj_align(dplst,LV_ALIGN_TOP_LEFT,0,0);
    lv_obj_set_width(dplst,dp_w);

    lv_obj_align(dplst2,LV_ALIGN_TOP_RIGHT,0,0);
    lv_obj_set_width(dplst2,dp_w);


    lv_obj_add_event_cb(dplst, dropdown_click_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(dplst, dropdown_click_cb, LV_EVENT_VALUE_CHANGED, NULL);//不能位或！不同触发要注册两次
}


void create_tabview_demo(void){
     //---------------------------------建立2个 tab 页面容器 ---------------------------------
    lv_obj_t * tv = lv_tabview_create(lv_scr_act(), LV_DIR_BOTTOM, 30);//LV_DIR_LEFT LV_DIR_TOP

   
    // 2. 添加第一个标签页（房间1）
    lv_obj_t * tab1 = lv_tabview_add_tab(tv, "Home");     // 返回 Home 页面容器
    lv_obj_t * btn1 = lv_btn_create(tab1);                // 往 Home 里加按钮

    // 3. 添加第二个标签页（房间2）
    lv_obj_t * tab2 = lv_tabview_add_tab(tv, "Settings"); // 返回 Settings 页面容器
     //---------------------------------建立2个 tab 页面容器 ---------------------------------

    lv_obj_t * label2 = lv_label_create(tab2);            // 往 Settings 里加文本
    lv_label_set_text(label2,"col 1,row 1\"text \"");
    lv_obj_t *dplst = lv_dropdown_create(tab2);
    lv_dropdown_set_options(dplst,"1\n2\n3\n4");
    lv_dropdown_set_text(dplst,"tab2 list ");
    lv_obj_t * label3 = lv_label_create(tab2);            // 往 Settings 里加文本
    lv_label_set_text(label3,"\"col 3,row 1 text\"");

     //---------------------------------grid 分布子组件 ---------------------------------
    //setp 1 创建grid
    // 列： 3 列  LV_GRID_FR(1)表示占1份宽 LV_GRID_FR(2)表示占2份宽 末尾标记-LV_GRID_TEMPLATE_LAST
    static lv_coord_t col_dsc[] = {LV_GRID_FR(2), LV_GRID_FR(2), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    // 行：2 行，第一行内容自适应，第二行高 50 像素
    static lv_coord_t row_dsc[] = {LV_GRID_CONTENT, 50, LV_GRID_TEMPLATE_LAST};

    //step2 tab2 容器设为网格布局
    lv_obj_set_grid_dsc_array(tab2, col_dsc, row_dsc);

    //step3 将子部件移入网格单元
    // lv_obj_set_grid_cell(
    // obj,                     // 要放置的控件
    // x_align,                 // 水平对齐方式（如 LV_GRID_ALIGN_START）
    // col,                     // 起始列（从 0 开始）
    // col_span,                // 横跨多少列
    // y_align,                 // 纵向对齐方式（如 LV_GRID_ALIGN_CENTER）
    // row,                     // 起始行（从 0 开始）
    // row_span                 // 横跨多少行
    // );
    lv_obj_set_grid_cell(label2,LV_GRID_ALIGN_START,0,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_grid_cell(dplst,LV_GRID_ALIGN_SPACE_BETWEEN,1,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_grid_cell(label3,LV_GRID_ALIGN_END,2,1,LV_GRID_ALIGN_CENTER,0,1);

    //
    static lv_coord_t col_dsc1[] = {LV_GRID_FR(30), LV_GRID_FR(10), LV_GRID_TEMPLATE_LAST};
    // 行：2 行，第一行内容50份，第二行高 自适应
    static lv_coord_t row_dsc1[] = {LV_GRID_FR(50), LV_GRID_FR(10), LV_GRID_TEMPLATE_LAST};
    lv_obj_set_grid_dsc_array(tab1, col_dsc1, row_dsc1);
    lv_obj_set_grid_cell(btn1,LV_GRID_ALIGN_STRETCH,0,1,LV_GRID_ALIGN_STRETCH,0,1);//拉伸设置


     //---------------------------------grid 分布子组件 ---------------------------------


}