/**
 * smart_home_ui.c — 组装入口
 * 主屏幕 = 状态栏（44px）+ lv_tabview（底部导航，4 个页签）。
 * 页签按钮改为「图标 + 文字」两行布局；选中态由共享样式染成小米橙。
 */
#include "smart_home_ui.h"

#include "sh_screens.h"
#include "sh_theme.h"

#define SH_STATUSBAR_H 44
#define SH_TABBAR_H 64

static lv_obj_t* main_scr = NULL;

lv_obj_t* smart_home_get_main_screen(void) { return main_scr; }
void smart_home_set_dark(bool dark) { sh_theme_apply(dark); }
bool smart_home_is_dark(void) { return sh_dark; }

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

  lv_obj_t* clock = sh_label(left, "09:41", SH_FONT_16, sh_pal.fg);
  sh_label(left, "5月23日 周五", SH_FONT_14, sh_pal.sub);

  /* 右：天气 + WiFi */
  lv_obj_t* right = lv_obj_create(bar);
  lv_obj_remove_style_all(right);
  lv_obj_set_size(right, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(right, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(right, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(right, 14, 0);
  lv_obj_remove_flag(right, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* weather = lv_label_create(right);
  lv_label_set_text(weather, "26°C 晴");
  lv_obj_add_style(weather, &sh_st_chip, 0);
  sh_label(right, LV_SYMBOL_WIFI, SH_FONT_16, sh_pal.sub);
  return bar;
}

/* —— 底部导航按钮：两行「图标 / 文字」，选中染橙 ————————————————*/
static void style_tab_bar(lv_obj_t* tv) {
  lv_obj_t* bar = lv_tabview_get_tab_bar(tv);
  lv_obj_add_style(bar, &sh_st_bar_bottom, 0);
  lv_obj_set_style_pad_all(bar, 0, 0);

  uint32_t n = lv_obj_get_child_count(bar);
  for (uint32_t i = 0; i < n; i++) {
    lv_obj_t* btn = lv_obj_get_child(bar, i);
    lv_obj_set_width(btn, lv_pct(100 / n));
    lv_obj_set_height(btn, lv_pct(100));
    lv_obj_add_style(btn, &sh_st_tab, 0);
    lv_obj_add_style(btn, &sh_st_tab_on, LV_STATE_CHECKED);

    uint32_t cn = lv_obj_get_child_count(btn);
    for (uint32_t j = 0; j < cn; j++) {
      lv_obj_t* label = lv_obj_get_child(btn, j);
      lv_obj_set_width(label, lv_pct(100));
      lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    }
  }
}

/* —— 全局入口 —————————————————————————————————————————— */
void smart_home_ui_init(void) {
  sh_theme_init();

  main_scr = lv_obj_create(NULL);
  lv_obj_add_style(main_scr, &sh_st_screen, 0);
  lv_obj_remove_flag(main_scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_flex_flow(main_scr, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(main_scr, 0, 0);
  make_status_bar(main_scr);

  /* 底部导航 tabview：四个页签 */
  lv_obj_t* tv = lv_tabview_create(main_scr, LV_DIR_BOTTOM, SH_TABBAR_H);
  lv_obj_set_width(tv, lv_pct(100));
  lv_obj_set_flex_grow(tv, 1);
  lv_obj_set_style_bg_opa(tv, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(tv, 0, 0);

  lv_obj_t* t_home = lv_tabview_add_tab(tv, LV_SYMBOL_HOME "\n首页");
  lv_obj_t* t_scenes = lv_tabview_add_tab(tv, LV_SYMBOL_HOME "\n场景");
  lv_obj_t* t_stats = lv_tabview_add_tab(tv, LV_SYMBOL_HOME "\n统计");
  lv_obj_t* t_settings = lv_tabview_add_tab(tv, LV_SYMBOL_HOME "\n设置");

  lv_obj_add_style(t_home, &sh_st_screen, 0);
  lv_obj_add_style(t_scenes, &sh_st_screen, 0);
  lv_obj_add_style(t_stats, &sh_st_screen, 0);
  lv_obj_add_style(t_settings, &sh_st_screen, 0);

  sh_home_create(t_home);
  sh_scenes_create(t_scenes);
  sh_stats_create(t_stats);
  sh_settings_create(t_settings);

  style_tab_bar(tv);
  lv_tabview_set_act(tv, 0, LV_ANIM_OFF);

  lv_screen_load(main_scr);
}