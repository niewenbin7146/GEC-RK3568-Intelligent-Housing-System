/**
 * smart_home_ui.c — 组装入口
 * 主屏幕 = 状态栏（44px）+ lv_tabview（底部导航，4 个页签）。
 * 页签按钮改为「图标 + 文字」两行布局；选中态由共享样式染成小米橙。
 */
#include "smart_home_ui.h"

#include <stdio.h>
#include <time.h>

#include "sh_screens.h"
#include "sh_theme.h"
#define SH_STATUSBAR_H 44
#define SH_TABBAR_H 64

static lv_obj_t* main_scr = NULL;
static lv_obj_t* s_clock = NULL; /* 状态栏时间 */
static lv_obj_t* s_date = NULL;  /* 状态栏日期 */

static const char* weekdays[] = {"周日", "周一", "周二", "周三",
                                 "周四", "周五", "周六"};

/* 每秒刷新：时间 + 日期 + 首页问候 */
static void clock_timer_cb(lv_timer_t* t) {
  LV_UNUSED(t);
  time_t now = time(NULL);
  struct tm* tm = localtime(&now);
  if (s_clock != NULL) {
    lv_label_set_text_fmt(s_clock, "%02d:%02d", tm->tm_hour, tm->tm_min);
  }
  if (s_date != NULL) {
    lv_label_set_text_fmt(s_date, "%d月%d日 %s", tm->tm_mon + 1, tm->tm_mday,
                          weekdays[tm->tm_wday]);
  }
  sh_home_update_greeting();
}

lv_obj_t* smart_home_get_main_screen(void) { return main_scr; }
void smart_home_set_dark(bool dark) { sh_theme_apply(dark); }
bool smart_home_is_dark(void) { return sh_dark; }

// void chcked(lv_event_t*e)
// {
//   lv_obj_t*btn=lv_event_get_target(e);
//   lv_obj_t*image=lv_obj_get_child(btn,0);
//   if(lv_obj_has_state(btn, LV_STATE_CHECKED))
//   {
//     lv_image_set_src(A:../pic/)
//   }
// }

static void sh_theme_switch(lv_event_t* e) {
  lv_obj_t* btn = lv_event_get_target(e);
  lv_obj_t* image = lv_obj_get_child(btn, 0);
  if (!smart_home_is_dark())
    lv_image_set_src(image, SH_ICON_SUN);
  else
    lv_image_set_src(image, SH_ICON_MOON);
  sh_theme_apply(!smart_home_is_dark());
}

/* —— 顶部状态栏：时间 / 日期 · 天气 / WiFi —————————————————————— */
static lv_obj_t* make_status_bar(lv_obj_t* parent) {
  lv_obj_t* bar = lv_obj_create(parent);
  lv_obj_add_style(bar, &sh_st_bar_top, 0);
  lv_obj_set_size(bar, lv_pct(100), SH_STATUSBAR_H);
  lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
  /* 左：时间 + 日期 */
  lv_obj_t* left = lv_obj_create(bar);
  lv_obj_remove_style_all(left);
  lv_obj_set_size(left, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(left, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(left, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(left, 10, 0);
  lv_obj_remove_flag(left, LV_OBJ_FLAG_SCROLLABLE);

  s_clock = sh_label(left, "00:00", &sh_st_title);
  s_date = sh_label(left, "1月1日 周一", &sh_st_sub);

  /* 右：天气 + WiFi */
  lv_obj_t* right = lv_obj_create(bar);
  lv_obj_remove_style_all(right);
  lv_obj_set_size(right, 200, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(right, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(right, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(right, 14, 0);
  lv_obj_remove_flag(right, LV_OBJ_FLAG_SCROLLABLE);

  /* 天气芯片 */
  lv_obj_t* weather = lv_label_create(right);
  lv_label_set_text(weather, "26°C 晴");
  lv_obj_set_style_text_font(weather, SH_FONT_14, 0);
  lv_obj_add_style(weather, &sh_st_chip_v2, 0);
  lv_obj_t* wifi = lv_img_create(right);
  lv_image_set_src(wifi, SH_ICON_WIFI);
  lv_obj_set_size(wifi, 24, 24);

  lv_obj_t* theme_btn = lv_button_create(right);
  lv_obj_remove_style_all(theme_btn);
  lv_obj_set_size(theme_btn, 40, 40);
  lv_obj_set_style_bg_color(theme_btn, lv_color_hex(0x000000),
                            LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_bg_opa(theme_btn, LV_OPA_20,
                          LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_radius(theme_btn, LV_RADIUS_CIRCLE, 0);
  lv_obj_add_event_cb(theme_btn, sh_theme_switch, LV_EVENT_CLICKED, NULL);

  lv_obj_t* moon = lv_img_create(theme_btn);
  lv_obj_center(moon);
  lv_image_set_src(moon, SH_ICON_MOON);
  lv_obj_set_size(moon, 24, 24);

  return bar;
}

/* —— 底部导航按钮：两行「图标 / 文字」，选中染橙 ————————————————*/
static void style_tab_bar(lv_obj_t* tv) {
  lv_obj_t* bar = lv_tabview_get_tab_bar(tv);
  lv_obj_add_style(bar, &sh_st_bar_bottom, 0);
  lv_obj_set_style_pad_all(bar, 0, 0);

  const void* icons[] = {&sh_img_home, &sh_img_spark, &sh_img_chart,
                         &sh_img_gear};
  const char* texts[] = {"首页", "场景", "统计", "设置"};

  uint32_t n = lv_obj_get_child_count(bar);
  for (uint32_t i = 0; i < n; i++) {
    lv_obj_t* btn = lv_obj_get_child(bar, i);
    lv_obj_remove_style_all(btn);
    lv_obj_set_width(btn, lv_pct(100 / n));
    lv_obj_set_height(btn, lv_pct(100));
    lv_obj_add_style(btn, &sh_st_tab, 0);
    lv_obj_add_style(btn, &sh_st_tab_on, LV_STATE_CHECKED);

    uint32_t cn = lv_obj_get_child_count(btn);
    lv_obj_t* old_label = lv_obj_get_child(btn, 0);
    if (old_label) lv_obj_del(old_label);
    lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(btn, 2, 0);

    lv_obj_t* icon = lv_image_create(btn);
    lv_image_set_src(icon, icons[i]);
    // lv_event_add(btn, checked, LV_EVENT_CLICKED, NULL);

    lv_obj_t* label = lv_label_create(btn);
    lv_obj_set_width(label, lv_pct(100));
    lv_label_set_text(label, texts[i]);
    lv_obj_set_style_text_font(label, SH_FONT_16, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
  }
}

lv_font_t* lv_font_misans_regular_14;
lv_font_t* lv_font_misans_regular_16;
lv_font_t* lv_font_misans_regular_24;
lv_font_t* lv_font_misans_regular_32;

/* —— 全局入口 —————————————————————————————————————————— */
void smart_home_ui_init(void) {
  lv_font_misans_regular_14 = lv_freetype_font_create(
      "../TTF/SIMKAI.TTF", LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 14,
      LV_FREETYPE_FONT_STYLE_NORMAL);
  if (lv_font_misans_regular_14 == NULL) {
    LV_LOG_ERROR("Failed to load font size 14!");
  }
  lv_font_misans_regular_16 = lv_freetype_font_create(
      "../TTF/SIMKAI.TTF", LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 16,
      LV_FREETYPE_FONT_STYLE_NORMAL);
  if (lv_font_misans_regular_16 == NULL) {
    LV_LOG_ERROR("Failed to load font size 16!");
  }
  lv_font_misans_regular_24 = lv_freetype_font_create(
      "../TTF/SIMKAI.TTF", LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 24,
      LV_FREETYPE_FONT_STYLE_NORMAL);
  if (lv_font_misans_regular_24 == NULL) {
    LV_LOG_ERROR("Failed to load font size 24!");
  }
  lv_font_misans_regular_32 = lv_freetype_font_create(
      "../TTF/SIMKAI.TTF", LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 32,
      LV_FREETYPE_FONT_STYLE_NORMAL);
  if (lv_font_misans_regular_32 == NULL) {
    LV_LOG_ERROR("Failed to load font size 32!");
  }
  sh_theme_init();
  main_scr = lv_obj_create(NULL);
  lv_obj_add_style(main_scr, &sh_st_screen, 0);
  lv_obj_remove_flag(main_scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_flex_flow(main_scr, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(main_scr, 0, 0);
  make_status_bar(main_scr);

  /* 底部导航 tabview：四个页签 */
  // lv_obj_t* tv = lv_tabview_create(main_scr, LV_DIR_BOTTOM, SH_TABBAR_H);
  lv_obj_t* tv = lv_tabview_create(main_scr);
  lv_tabview_set_tab_bar_position(tv, LV_DIR_BOTTOM);
  lv_tabview_set_tab_bar_size(tv, SH_TABBAR_H);
  lv_obj_set_width(tv, lv_pct(100));
  lv_obj_set_flex_grow(tv, 1);
  lv_obj_set_style_bg_opa(tv, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(tv, 0, 0);

  lv_obj_t* t_home = lv_tabview_add_tab(tv, NULL);
  lv_obj_t* t_scenes = lv_tabview_add_tab(tv, NULL);
  lv_obj_t* t_stats = lv_tabview_add_tab(tv, NULL);
  lv_obj_t* t_settings = lv_tabview_add_tab(tv, NULL);

  lv_obj_add_style(t_home, &sh_st_screen, 0);
  lv_obj_add_style(t_scenes, &sh_st_screen, 0);
  lv_obj_add_style(t_stats, &sh_st_screen, 0);
  lv_obj_add_style(t_settings, &sh_st_screen, 0);

  sh_home_create(t_home);
  sh_scenes_create(t_scenes);
  sh_stats_create(t_stats);
  sh_settings_create(t_settings);

  style_tab_bar(tv);

  lv_tabview_set_active(tv, 0, LV_ANIM_OFF);
  lv_screen_load(main_scr);

  clock_timer_cb(NULL);                        /* 立即刷新一次 */
  lv_timer_create(clock_timer_cb, 1000, NULL); /* 之后每秒刷新 */
}