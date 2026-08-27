/**
 * sh_screens.h — 各屏构建函数声明
 */
#ifndef SH_SCREENS_H
#define SH_SCREENS_H

#include "lvgl.h"

enum room { LIVING, MAS_BED, SEC_BED, KICTHEN, SHOWER, BALCONY };
typedef struct {
  enum room num;
  const char* name;
  const void* img_src;
  const char* online; /* 在线设备数 */
  const char* temp;   /* 环境温度 */
  const char* humi;   /* 环境湿度 */
} sh_room_t;
/* 四个页签内容（挂在 lv_tabview 的页上） */
void sh_home_create(lv_obj_t* parent);     /* 首页：房间卡片网格 */
void sh_home_update_greeting(void);        /* 首页问候随时间刷新 */
void sh_scenes_create(lv_obj_t* parent);   /* 场景：预设卡片，一键执行 */
void sh_stats_create(lv_obj_t* parent);    /* 统计：温湿度折线 + 能耗柱状 */
void sh_settings_create(lv_obj_t* parent); /* 设置：选项列表 + 深色模式开关 */

/* 房间详情（独立屏幕，房间卡片点击进入） */
void sh_room_open(const sh_room_t* r);

#endif /* SH_SCREENS_H */
