

#include "mainscr.h"

#include <stdio.h>

#include "../lvgl/lvgl.h"
#include "2048.h"
#include "photo_album.h"

lv_obj_t* scr_2048 = NULL;
lv_obj_t* scr_album = NULL;
lv_obj_t* scr_main = NULL;
void to_2048(lv_event_t* e) {
  if (scr_2048 == NULL) {
    init_scr_2048();
  }
  lv_obj_delete(scr_main);
  scr_main = NULL;
}
void to_album(lv_event_t* e) {
  if (scr_album == NULL) init_scr_album();
  lv_obj_delete(scr_main);
  scr_main = NULL;
}
void to_main(lv_event_t* e) {
  if (scr_main == NULL) {
    init_scr_main();
  }
  if (scr_2048 != NULL) {
    lv_obj_del(scr_2048);
    scr_2048 = NULL;
  }
  if (scr_album != NULL) {
    lv_obj_del(scr_album);
    scr_album = NULL;
  }
}
void init_scr_main() {
  // 创建主界面
  scr_main = lv_obj_create(NULL);
  // 创建按钮
  lv_obj_t* btn_scr_2048 = lv_btn_create(scr_main);
  lv_obj_t* btn_scr_album = lv_btn_create(scr_main);
  // 设置按钮大小
  lv_obj_set_size(btn_scr_2048, 120, 60);
  lv_obj_set_size(btn_scr_album, 120, 60);
  // 设置按钮位置
  lv_obj_align(btn_scr_2048, LV_ALIGN_TOP_LEFT, 10, 10);
  lv_obj_align(btn_scr_album, LV_ALIGN_TOP_LEFT, 150, 10);
  // 为按钮创建标签
  lv_obj_t* lab_2048 = lv_label_create(btn_scr_2048);
  lv_obj_t* lab_album = lv_label_create(btn_scr_album);
  // 标签显示文字
  lv_label_set_text(lab_2048, "2048");
  lv_label_set_text(lab_album, "album");
  // 给按钮添加事件
  lv_obj_add_event_cb(btn_scr_2048, to_2048, LV_EVENT_CLICKED, NULL);
  lv_obj_add_event_cb(btn_scr_album, to_album, LV_EVENT_CLICKED, NULL);
  // 加载主界面
  lv_screen_load(scr_main);
}