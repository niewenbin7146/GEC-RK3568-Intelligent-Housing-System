/**
 * sh_home.c — 首页：问候区 + 环境胶囊 +房间卡片网格（3x2）
 */
#include "sh_screens.h"
#include "sh_theme.h"
#include <time.h>

/* 问候随当前时间变化：时段文案 */
static lv_obj_t* greet_label = NULL;

static const char* greeting_for(int hour) {
  if (hour < 6) return "夜深了";
  if (hour < 11) return "早上好";
  if (hour < 14) return "中午好";
  if (hour < 18) return "下午好";
  return "晚上好";
}

void sh_home_update_greeting(void) {
  if (greet_label == NULL) return;
  time_t now = time(NULL);
  struct tm* t = localtime(&now);
  lv_label_set_text(greet_label, greeting_for(t->tm_hour));
}

static const sh_room_t rooms[] = {
    {LIVING, "客厅", SH_ICON_SOFA, "4台在线", "26.5°C", "湿度 58%"},
    {MAS_BED, "主卧", SH_ICON_BED, "3台在线", "25.0°C", "湿度 55%"},
    {SEC_BED, "次卧", SH_ICON_BED, "2台在线", "24.5°C", "湿度 54%"},
    {KICTHEN, "厨房", SH_ICON_POT, "2台在线", "27.0°C", "湿度 62%"},
    {SHOWER, "浴室", SH_ICON_BATH, "1台在线", "28.0°C", "湿度 70%"},
    {BALCONY, "阳台", SH_ICON_PLANT, "1台在线", "26.0°C", "湿度 50%"}};
/* —— 房间卡片 ———————————————————————————————————————————— */
static void room_click_cb(lv_event_t* e) {
  const sh_room_t* r = lv_event_get_user_data(e);
  sh_room_open(r); /* 演示：所有房间共用同一详情布局 */
}

static lv_obj_t* room_card(lv_obj_t* grid, const sh_room_t* r, uint32_t col,
                           uint32_t row) {
  lv_obj_t* card = sh_card(grid);
  lv_obj_set_grid_cell(card, LV_GRID_ALIGN_STRETCH, col, 1,
                       LV_GRID_ALIGN_STRETCH, row, 1);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(card, 18, 0);
  lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(card, room_click_cb, LV_EVENT_CLICKED, (void*)r);

  /* 顶行：图标底板 + 右侧温湿度 */
  lv_obj_t* top = lv_obj_create(card);
  lv_obj_remove_style_all(top);
  lv_obj_set_size(top, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(top, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(top, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_START);
  lv_obj_remove_flag(top, LV_OBJ_FLAG_SCROLLABLE);

  sh_icon_box(top, r->img_src);

  lv_obj_t* env = lv_obj_create(top);
  lv_obj_remove_style_all(env);
  lv_obj_set_size(env, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(env, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(env, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END,
                        LV_FLEX_ALIGN_END);
  lv_obj_remove_flag(env, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t* t = sh_label(env, r->temp, &sh_st_title);
  lv_obj_t* h = sh_label(env, r->humi, &sh_st_sub);

  /* 房间名 + 在线数 */
  lv_obj_t* name = sh_label(card, r->name, &sh_st_title);
  lv_obj_set_style_margin_top(name, 12, 0);
  lv_obj_t* meta = sh_label(card, r->online, &sh_st_sub);
  lv_obj_set_style_margin_top(meta, 4, 0);

  return card;
}

/* —— 首页组装——————————————————————————————————————————————————*/
void sh_home_create(lv_obj_t* parent) {
  lv_obj_t* page = sh_page(parent);

  /* 顶部：问候 + 环境胶囊 */
  lv_obj_t* head = lv_obj_create(page);
  lv_obj_remove_style_all(head);
  lv_obj_set_size(head, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(head, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(head, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(head, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* greet_col = lv_obj_create(head);
  lv_obj_remove_style_all(greet_col);
  lv_obj_set_size(greet_col, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(greet_col, LV_FLEX_FLOW_COLUMN);
  lv_obj_remove_flag(greet_col, LV_OBJ_FLAG_SCROLLABLE);

  greet_label = sh_label(greet_col, "早上好", &sh_st_h1);
  lv_obj_add_style(greet_label, &sh_st_h1, 0);
  lv_obj_t* sub =
      sh_label(greet_col, "全屋 13 台设备在线 · 一切正常", &sh_st_sub);
  lv_obj_set_style_margin_top(sub, 6, 0);

  lv_obj_t* chips = lv_obj_create(head);
  lv_obj_remove_style_all(chips);
  lv_obj_set_size(chips, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(chips, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_gap(chips, 10, 0);
  lv_obj_remove_flag(chips, LV_OBJ_FLAG_SCROLLABLE);

  const char* chip_txt[] = {"26°C 晴", "湿度 58%", "空气 优"};
  for (uint32_t i = 0; i < 3; i++) {
    lv_obj_t* chip = lv_label_create(chips);
    lv_obj_add_style(chip, &sh_st_chip, 0);
    lv_label_set_text(chip, chip_txt[i]);
    lv_obj_set_style_text_font(chip, SH_FONT_14, 0);
  }

  /* 房间网格：3列 x 2行 */
  static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};
  static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};

  lv_obj_t* grid = lv_obj_create(page);
  lv_obj_remove_style_all(grid);
  lv_obj_set_size(grid, lv_pct(100), lv_pct(100));
  lv_obj_set_flex_grow(grid, 1);
  lv_obj_set_layout(grid, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
  lv_obj_set_style_pad_gap(grid, 14, 0);
  lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

  for (uint32_t i = 0; i < sizeof(rooms) / sizeof(rooms[0]); i++) {
    room_card(grid, &rooms[i], i % 3, i / 3);
  }
}