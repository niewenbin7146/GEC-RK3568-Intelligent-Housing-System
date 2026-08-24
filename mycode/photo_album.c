#include "photo_album.h"

#include <stdio.h>

#include "../lvgl/lvgl.h"
#include "mainscr.h"
// // 获取图像数组
// char* image_aar[12] = {0};
// void get_image_aar() {
//   for (int i = 0; i < 12; i++) {
//     image_aar[i] = (char*)malloc(50);
//     int val = (i == 0) ? 0 : (1 << i);
//     sprintf(image_aar[i], "A:../pic/%d.bmp", val);
//   }
// }
void switch_photo(lv_event_t* e) {
  // 获取传入的数据
  lv_obj_t* image = lv_event_get_user_data(e);
  // 获取当前事件发生的对象
  lv_obj_t* btn = lv_event_get_target(e);
  // 获取事件发生对象的子对象
  lv_obj_t* lab = lv_obj_get_child(btn, 0);
  // 获取事件发生对象的父对象
  //   lv_obj_t* image = lv_obj_get_parent(btn);
  // 获取标签对象的文本
  char* text = lv_label_get_text(lab);
  // 获取图片控件当前的图片源
  const char* image_src = lv_image_get_src(image);
  // 获取图片名字
  int name = 0;
  sscanf(image_src, "A:../pic/%d.bmp", &name);
  static char pathname[50];
  if (strcmp(text, "next") == 0) {
    name = (name == 0) ? 2 : (name * 2);
    if (name > (1 << 11)) name = 0;
    sprintf(pathname, "A:../pic/%d.bmp", name);
    // 切换图片
    lv_image_set_src(image, pathname);
  } else if (strcmp(text, "prev") == 0) {
    name = (name == 0) ? (1 << 11) : (name / 2);
    if (name == 1) name = 0;
    sprintf(pathname, "A:../pic/%d.bmp", name);
    lv_image_set_src(image, pathname);
  } else
    ;
}
void init_scr_album() {
  // 创建窗口
  scr_album = lv_obj_create(NULL);
  // 设置窗口大小
  lv_obj_set_size(scr_album, lv_pct(100), lv_pct(100));
  // 添加图片控件
  lv_obj_t* image = lv_image_create(scr_album);
  // 设置图片控件的大小
  lv_obj_set_size(image, lv_pct(100), lv_pct(100));
  // 设置默认图片
  lv_image_set_src(image, "A:../pic/0.bmp");
  // 添加按钮
  lv_obj_t* btn1 = lv_btn_create(scr_album);
  lv_obj_t* btn2 = lv_btn_create(scr_album);
  // 设置按钮大小
  lv_obj_set_size(btn1, 150, 75);
  lv_obj_set_size(btn2, 150, 75);
  // 设置按钮位置
  lv_obj_set_align(btn1, LV_ALIGN_BOTTOM_LEFT);
  lv_obj_set_align(btn2, LV_ALIGN_BOTTOM_RIGHT);
  // 为按钮添加标签
  lv_obj_t* lab1 = lv_label_create(btn1);
  lv_obj_t* lab2 = lv_label_create(btn2);
  // 为标签添加文本
  lv_label_set_text(lab1, "prev");
  lv_label_set_text(lab2, "next");
  // 为按钮添加事件
  lv_obj_add_event_cb(btn1, switch_photo, LV_EVENT_CLICKED, image);
  lv_obj_add_event_cb(btn2, switch_photo, LV_EVENT_CLICKED, image);
  lv_screen_load(scr_album);
  lv_obj_set_style_pad_all(scr_album, 0, 0);
  // 创建返回按钮
  lv_obj_t* btn_return = lv_btn_create(scr_album);
  // 设置返回按钮大小
  lv_obj_set_size(btn_return, 120, 60);
  // 设置按钮位置
  lv_obj_set_align(btn_return, LV_ALIGN_TOP_RIGHT);
  // 为返回按钮添加事件
  lv_obj_add_event_cb(btn_return, to_main, LV_EVENT_CLICKED, NULL);
  // 为按钮创建标签
  lv_obj_t* lab = lv_label_create(btn_return);
  // 标签显示文字
  lv_label_set_text(lab, "return");
}