/**
 * sh_stats.c — 环境统计页
 * 摘要胶囊行 + 24 小时温度折线图（lv_chart, LINE）
 * + 本周能耗柱状图（lv_chart, BAR）。
 * 图表系列色 / 网格线色订阅主题回调，深浅模式切换后自动重上色。
 * （LVGL v9 图表不带坐标轴文字；如需刻度可叠加 lv_scale。）
 */
#include "sh_screens.h"
#include "sh_theme.h"

static lv_obj_t* chart_temp = NULL;
static lv_obj_t* chart_kwh = NULL;
static lv_chart_series_t* ser_temp = NULL;
static lv_chart_series_t* ser_kwh = NULL;

/* 演示数据（静态） */
static const int32_t temp_24h[] = {23, 22, 22, 21, 22, 23,
                                   24, 25, 26, 27, 27, 26};
static const int32_t kwh_week[] = {38, 42, 36, 48, 51, 44, 54}; /* ×0.1 kWh */

static void chart_style_common(lv_obj_t* chart) {
  lv_obj_set_style_bg_opa(chart, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(chart, 0, 0);
  lv_obj_set_style_pad_all(chart, 8, 0);
  lv_obj_add_style(chart, &sh_st_chart_div, LV_PART_ITEMS); /* 网格线 */
  lv_obj_remove_flag(chart, LV_OBJ_FLAG_SCROLLABLE);
}

/* 主题切换回调：给系列与网格线重新上色 */
static void stats_theme_cb(void) {
  if (ser_temp) lv_chart_set_series_color(chart_temp, ser_temp, sh_pal.accent);
  if (ser_kwh) lv_chart_set_series_color(chart_kwh, ser_kwh, sh_pal.accent);
}

/* ── 摘要胶囊 ───────────────────────────────────────────────── */
static lv_obj_t* summary_chip(lv_obj_t* parent, const char* caption,
                              const char* value) {
  lv_obj_t* card = sh_card(parent);
  lv_obj_set_flex_grow(card, 1);
  lv_obj_set_height(card, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(card, 14, 0);
  sh_label(card, caption, &sh_st_sub);
  lv_obj_t* v = sh_label(card, value, &sh_st_h1);
  lv_obj_set_style_margin_top(v, 6, 0);
  return card;
}

/* ── 图表卡片 ───────────────────────────────────────────────── */
static lv_obj_t* chart_card(lv_obj_t* parent, const char* title,
                            const char* unit, bool grow_big) {
  lv_obj_t* card = sh_card(parent);
  lv_obj_set_flex_grow(card, grow_big ? 3 : 2);
  lv_obj_set_height(card, LV_PCT(100));
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(card, 18, 0);

  lv_obj_t* head = lv_obj_create(card);
  lv_obj_remove_style_all(head);
  lv_obj_set_size(head, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(head, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(head, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(head, LV_OBJ_FLAG_SCROLLABLE);
  sh_label(head, title, &sh_st_title);
  sh_label(head, unit, &sh_st_sub);
  return card;
}

void sh_stats_create(lv_obj_t* parent) {
  lv_obj_t* page = sh_page(parent);

  lv_obj_t* h1 = sh_label(page, "环境统计", &sh_st_h1);
  lv_obj_add_style(h1, &sh_st_h1, 0);

  /* 摘要行 */
  lv_obj_t* sums = lv_obj_create(page);
  lv_obj_remove_style_all(sums);
  lv_obj_set_size(sums, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(sums, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_gap(sums, 14, 0);
  lv_obj_remove_flag(sums, LV_OBJ_FLAG_SCROLLABLE);
  summary_chip(sums, "当前温度", "26.5°C");
  summary_chip(sums, "当前湿度", "58%");
  summary_chip(sums, "今日能耗", "5.4 kWh");

  /* 图表行 */
  lv_obj_t* row = lv_obj_create(page);
  lv_obj_remove_style_all(row);
  lv_obj_set_size(row, LV_PCT(100), LV_PCT(100));
  lv_obj_set_flex_grow(row, 1);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_gap(row, 14, 0);
  lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);

  /* 折线图：24 小时温度 */
  lv_obj_t* c1 = chart_card(row, "24 小时温度趋势", "°C · 演示数据", true);
  chart_temp = lv_chart_create(c1);
  lv_obj_set_width(chart_temp, LV_PCT(100));
  lv_obj_set_flex_grow(chart_temp, 1);
  chart_style_common(chart_temp);
  lv_chart_set_type(chart_temp, LV_CHART_TYPE_LINE);
  lv_chart_set_point_count(chart_temp, 12);
  lv_chart_set_range(chart_temp, LV_CHART_AXIS_PRIMARY_Y, 18, 30);
  lv_chart_set_div_line_count(chart_temp, 4, 0);
  ser_temp =
      lv_chart_add_series(chart_temp, sh_pal.accent, LV_CHART_AXIS_PRIMARY_Y);
  for (uint32_t i = 0; i < 12; i++) {
    lv_chart_set_next_value(chart_temp, ser_temp, temp_24h[i]);
  }

  /* 柱状图：本周能耗 */
  lv_obj_t* c2 = chart_card(row, "本周能耗", "×0.1 kWh · 演示数据", false);
  chart_kwh = lv_chart_create(c2);
  lv_obj_set_width(chart_kwh, LV_PCT(100));
  lv_obj_set_flex_grow(chart_kwh, 1);
  chart_style_common(chart_kwh);
  lv_chart_set_type(chart_kwh, LV_CHART_TYPE_BAR);
  lv_chart_set_point_count(chart_kwh, 7);
  lv_chart_set_range(chart_kwh, LV_CHART_AXIS_PRIMARY_Y, 0, 80);
  lv_chart_set_div_line_count(chart_kwh, 3, 0);
  ser_kwh =
      lv_chart_add_series(chart_kwh, sh_pal.accent, LV_CHART_AXIS_PRIMARY_Y);
  for (uint32_t i = 0; i < 7; i++) {
    lv_chart_set_next_value(chart_kwh, ser_kwh, kwh_week[i]);
  }

  sh_theme_subscribe(stats_theme_cb);
}
