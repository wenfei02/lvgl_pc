# lv_8_2 demo
## 功能
    实现了PC 下模拟LVGL的基本鼠标输入功能和屏幕显示
    设备的实现方式是SOL对应真实设备应该用lcd/oled/其他硬件的函数。注意颜色深度在不同地方要设置一致，本工程设置为32bit
    输入设备鼠标或者其他的触发，需要调用 lv_tick_inc()函数，让定时器驱动回掉
## 目录
    lvgl文件夹下保留了src demos examples 
    build 内存放 生成的可执行文件和Cmake生成的makefile
    main同级的目录里放了 CMakeLists.txt和一个鼠标光标转换的.C文件
