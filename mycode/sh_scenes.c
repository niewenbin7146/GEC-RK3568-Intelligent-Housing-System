/**
 * sh_scenes.c — 场景模式页：预设场景卡片网格（3x2）
 * 「执行」按钮（或点按卡片）切换场景启用状态，顶部胶囊同步在线统计。
 */
#include <stdio.h>

#include "sh_screens.h"
#include "sh_theme.h"

typedef struct {
  const char* name;
  const char* desc;
  const void* img_src;
  bool enabled;
} sh_scene_t;

static sh_scene_t scenes[] = {
    {"回家模式", "门锁开启 · 灯光渐亮 · 空调 26°C", SH_ICON_HOME, true},
    {"离家模式", "关闭全屋灯光 · 安防布防 · 空调节能", SH_ICON_LEAVE, true},
    {"睡眠模式", "关闭主灯 · 夜灯 10% · 空调睡眠曲线", SH_ICON_MOON, true},
    {"影院模式", "灯光 20% · 窗帘关闭 · 投影开启", SH_ICON_FILM, false},
    {"起床唤醒", "窗帘缓开 · 灯光渐亮 · 播报天气", SH_ICON_SUNRISE, false},
    {"阅读模式", "书桌灯 80% · 色温 4000K", SH_ICON_BOOK, false},
};
#define SH_SCENE_N (sizeof(scenes) / sizeof(scenes[0]))

static lv_obj_t* hint_label = NULL;    /* 顶部「X 个场景 · Y 个已启用」 */
static lv_obj_t* s_status[SH_SCENE_N]; /* 各卡片启用状态文字 */

static void update_hint(void) {
  int en = 0;
  for (int i = 0; i < (int)SH_SCENE_N; i++) {
    if (scenes[i].enabled) en++;
  }
  if (hint_label) {
    lv_label_set_text_fmt(hint_label, "%d 个场景 · %d 个已启用",
                          (int)SH_SCENE_N, en);
  }
}

static void exec_cb(lv_event_t* e) {
  sh_scene_t* sc = lv_event_get_user_data(e);
  sc->enabled = !sc->enabled;
  int idx = (int)(sc - scenes);
  if (idx >= 0 && idx < (int)SH_SCENE_N && s_status[idx]) {
    lv_label_set_text(s_status[idx], sc->enabled ? "已启用" : "未启用");
  }
  update_hint();
}

static lv_obj_t* scene_card(lv_obj_t* grid, sh_scene_t* sc, uint32_t col,
                            uint32_t row, uint32_t idx) {
  lv_obj_t* card = sh_card(grid);
  lv_obj_set_grid_cell(card, LV_GRID_ALIGN_STRETCH, col, 1,
                       LV_GRID_ALIGN_STRETCH, row, 1);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(card, 18, 0);
  lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE); /* 一键执行入口 */
  lv_obj_add_event_cb(card, exec_cb, LV_EVENT_CLICKED, sc);

  /* 顶行：图标底板 + 名称 */
  lv_obj_t* top = lv_obj_create(card);
  lv_obj_remove_style_all(top);
  lv_obj_set_size(top, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(top, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(top, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(top, 12, 0);
  lv_obj_remove_flag(top, LV_OBJ_FLAG_SCROLLABLE);

  sh_icon_box(top, sc->img_src);
  sh_label(top, sc->name, &sh_st_title);

  /* 描述：两行截断 */
  lv_obj_t* desc = sh_label(card, sc->desc, &sh_st_sub);
  lv_obj_set_width(desc, LV_PCT(100));
  lv_label_set_long_mode(desc, LV_LABEL_LONG_DOT);
  lv_obj_set_style_margin_top(desc, 10, 0);

  /* 底行：状态 + 执行按钮 */
  lv_obj_t* foot = lv_obj_create(card);
  lv_obj_remove_style_all(foot);
  lv_obj_set_size(foot, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_grow(foot, 1);
  lv_obj_set_flex_flow(foot, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(foot, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_END,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(foot, LV_OBJ_FLAG_SCROLLABLE);

  s_status[idx] = sh_label(foot, sc->enabled ? "已启用" : "未启用", &sh_st_sub);

  lv_obj_t* run = lv_button_create(foot);
  lv_obj_add_style(run, &sh_st_btn, 0);
  lv_obj_t* run_txt = lv_label_create(run);
  lv_label_set_text(run_txt, "执行");
  lv_obj_set_style_text_font(run_txt, SH_FONT_14, 0);
  lv_obj_center(run_txt);
  lv_obj_add_event_cb(run, exec_cb, LV_EVENT_CLICKED, sc);
  return card;
}

void sh_scenes_create(lv_obj_t* parent) {
  lv_obj_t* page = sh_page(parent);

  lv_obj_t* head = lv_obj_create(page);
  lv_obj_remove_style_all(head);
  lv_obj_set_size(head, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(head, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(head, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_END,
                        LV_FLEX_ALIGN_END);
  lv_obj_remove_flag(head, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* tcol = lv_obj_create(head);
  lv_obj_remove_style_all(tcol);
  lv_obj_set_size(tcol, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(tcol, LV_FLEX_FLOW_COLUMN);
  lv_obj_remove_flag(tcol, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t* h1 = sh_label(tcol, "场景模式", &sh_st_h1);
  lv_obj_add_style(h1, &sh_st_h1, 0);
  lv_obj_t* sub = sh_label(tcol, "点按卡片或执行按钮，启停预设", &sh_st_sub);
  lv_obj_set_style_margin_top(sub, 6, 0);

  hint_label = sh_label(head, "6 个场景 · 3 个已启用", &sh_st_sec);
  lv_obj_add_style(hint_label, &sh_st_chip, 0);

  static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};
  static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};
  lv_obj_t* grid = lv_obj_create(page);
  lv_obj_remove_style_all(grid);
  lv_obj_set_size(grid, LV_PCT(100), LV_PCT(100));
  lv_obj_set_flex_grow(grid, 1);
  lv_obj_set_layout(grid, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
  lv_obj_set_style_pad_gap(grid, 14, 0);
  lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

  for (uint32_t i = 0; i < SH_SCENE_N; i++) {
    scene_card(grid, &scenes[i], i % 3, i / 3, i);
  }
  update_hint();
}