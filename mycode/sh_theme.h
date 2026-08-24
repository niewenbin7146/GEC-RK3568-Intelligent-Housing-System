#ifndef _SH_THEME_H
#define _SH_THEME_H

#include "../lvgl/lvgl.h"
#include "smart_home_ui.h"

/* ── 色板（浅色为源，深色为同构派生）────────────────────────── */
typedef struct {
  lv_color_t bg;          /* 屏幕背景  浅 #F5F5F5 / 深 #17181B */
  lv_color_t card;        /* 卡片表面  浅 #FFFFFF / 深 #232529 */
  lv_color_t fg;          /* 主文字    浅 #333333 / 深 #F2F3F5 */
  lv_color_t sub;         /* 次文字    浅 #999999 / 深 #8A8F96 */
  lv_color_t border;      /* 描边分隔  浅 #EEEEEE / 深 #33363B */
  lv_color_t icon_bg;     /* 图标底板  浅 #F5F5F5 / 深 #2E3136 */
  lv_color_t accent;      /* 小米橙    浅 #FF6B00 / 深 #FF7A1F */
  lv_color_t accent_soft; /* 橙色弱底  浅 #FFF1E6 / 深 #3B2B1E */
} sh_palette_t;

extern sh_palette_t sh_pal; /* 当前色板（随主题切换） */
extern bool sh_dark;

/* ── 共享样式：各屏复用，主题切换时统一刷新 ──────────────────── */
extern lv_style_t sh_st_screen;      /* 屏幕底（--bg */
extern lv_style_t sh_st_card;        /* 白卡：圆角14 +发丝边 + 低阴影 */
extern lv_style_t sh_st_icon;        /* 40px 圆角图标底板 */
extern lv_style_t sh_st_title;       /* 16px 卡片标题 */
extern lv_style_t sh_st_sub;         /* 13px 次要文字 */
extern lv_style_t sh_st_h1;          /* 24px 页标题 */
extern lv_style_t sh_st_big;         /* 32px 大数字 */
extern lv_style_t sh_st_sec;         /* 分组小标题 */
extern lv_style_t sh_st_row;         /* 设置行（底部发丝边） */
extern lv_style_t sh_st_chip;        /* 状态胶囊 */
extern lv_style_t sh_st_btn;         /* 次级按钮 */
extern lv_style_t sh_st_btn_prime;   /* 主按钮（橙） */
extern lv_style_t sh_st_slider_ind;  /* 滑块已选轨道（橙） */
extern lv_style_t sh_st_slider_knob; /* 滑块圆钮 */
extern lv_style_t sh_st_sw_on;       /* 开关 ON 指示（橙） */
extern lv_style_t sh_st_bar_top;     /* 状态栏（白底 + 下边线） */
extern lv_style_t sh_st_bar_bottom;  /* 底部导航（白底 + 上边线） */
extern lv_style_t sh_st_tab;         /* 导航按钮 */
extern lv_style_t sh_st_tab_on;      /* 导航选中 */
extern lv_style_t sh_st_char_div;    /* 图表网格线 */
extern lv_style_t sh_st_scrollbar;   /* 滚动条 */

void sh_theme_init(void);
void sh_theme_apply(bool dark);

/* 订阅主题变化（图标系列色等直设色对象在回调里重上色） */
typedef void (*sh_theme_cb_t)(void);
void sh_theme_subscribe(sh_theme_cb_t cb);

/* —— 常用构件 ———————————————————————————————————— */
lv_obj_t* sh_card(lv_obj_t* parent); /* 卡片容器 */
lv_obj_t* sh_label(lv_obj_t* parent, const char* txt, const lv_font_t* font,
                   lv_color_t color);
lv_obj_t* sh_icon_box(lv_obj_t* parent, const char* symbol); /* 图标底板 */
lv_obj_t* sh_page(lv_obj_t* parent);                         /* 页签滚动容器 */

#endif /*_SH_THEME_H_*/