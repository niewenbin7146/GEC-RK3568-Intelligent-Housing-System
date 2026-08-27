/**
 * sh_settings.c — 设置页
 * 左列：家庭卡片 + 关于；右列：系统设置 / 设备管理 / 用户配置 列表。
 * 交互：深色模式开关、亮度滑块（实时百分比）、自动亮度联动禁用滑块、
 *       屏保时长点击循环切换、消息通知开关。
 */
#include "sh_screens.h"
#include "sh_theme.h"

static lv_obj_t* g_bright_slider = NULL;

/* ── 深色模式开关回调 ───────────────────────────────────────── */
static void dark_mode_cb(lv_event_t* e) {
  lv_obj_t* sw = lv_event_get_target(e);
  smart_home_set_dark(lv_obj_has_state(sw, LV_STATE_CHECKED));
}

/* ── 亮度滑块：实时显示百分比 ────────────────────────────────── */
static void bright_slider_cb(lv_event_t* e) {
  lv_obj_t* sl = lv_event_get_target(e);
  lv_obj_t* pct = lv_event_get_user_data(e);
  lv_label_set_text_fmt(pct, "%d%%", (int)lv_slider_get_value(sl));
}

/* ── 自动亮度：开启时禁用手动亮度滑块 ───────────────────────── */
static void auto_bright_cb(lv_event_t* e) {
  lv_obj_t* sw = lv_event_get_target(e);
  bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
  if (g_bright_slider != NULL) {
    if (on) lv_obj_add_state(g_bright_slider, LV_STATE_DISABLED);
    else lv_obj_remove_state(g_bright_slider, LV_STATE_DISABLED);
  }
}

/* ── 屏保时长：点击循环切换 ──────────────────────────────────── */
static const char* const timeout_opts[] = {"2 分钟", "5 分钟", "10 分钟",
                                           "30 分钟", "永不"};
#define TIMEOUT_N (sizeof(timeout_opts) / sizeof(timeout_opts[0]))
static int timeout_idx = 0;
static lv_obj_t* timeout_label = NULL;

static void timeout_cb(lv_event_t* e) {
  LV_UNUSED(e);
  timeout_idx = (timeout_idx + 1) % (int)TIMEOUT_N;
  if (timeout_label) lv_label_set_text(timeout_label, timeout_opts[timeout_idx]);
}

/* ── 构件 ───────────────────────────────────────────────────── */
static lv_obj_t* make_switch(lv_obj_t* parent, bool on) {
  lv_obj_t* sw = lv_switch_create(parent);
  lv_obj_set_size(sw, 52, 30);
  if (on) lv_obj_add_state(sw, LV_STATE_CHECKED);
  lv_obj_add_style(sw, &sh_st_sw_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
  return sw;
}

/* 一行：左标签 + 右（文字/箭头 或 控件） */
static lv_obj_t* row(lv_obj_t* parent, const char* label, const char* detail,
                     bool chevron) {
  lv_obj_t* r = lv_obj_create(parent);
  lv_obj_add_style(r, &sh_st_row, 0);
  lv_obj_set_size(r, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(r, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(r, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(r, LV_OBJ_FLAG_SCROLLABLE);

  sh_label(r, label, &sh_st_title);

  lv_obj_t* right = lv_obj_create(r);
  lv_obj_remove_style_all(right);
  lv_obj_set_size(right, 200, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(right, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(right, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(right, 6, 0);
  lv_obj_remove_flag(right, LV_OBJ_FLAG_SCROLLABLE);

  if (detail != NULL) sh_label(right, detail, &sh_st_sub);
  if (chevron) {
    lv_obj_t* img = lv_image_create(right);
    lv_obj_set_size(img, 24, 24);
    lv_image_set_src(img, SH_ICON_RIGHT);
  }
  return r;
}

static lv_obj_t* row_with_switch(lv_obj_t* parent, const char* label, bool on,
                                 lv_event_cb_t cb) {
  lv_obj_t* r = row(parent, label, NULL, false);
  lv_obj_t* sw = make_switch(r, on);
  if (cb != NULL) lv_obj_add_event_cb(sw, cb, LV_EVENT_VALUE_CHANGED, NULL);
  return r;
}

static lv_obj_t* row_with_slider(lv_obj_t* parent, const char* label,
                                 int32_t value) {
  lv_obj_t* r = row(parent, label, NULL, false);
  lv_obj_t* sl = lv_slider_create(r);
  lv_obj_set_width(sl, 140);
  lv_slider_set_range(sl, 0, 100);
  lv_slider_set_value(sl, value, LV_ANIM_OFF);
  lv_obj_set_style_bg_color(sl, sh_pal.border, LV_PART_MAIN);
  lv_obj_add_style(sl, &sh_st_slider_ind, LV_PART_INDICATOR);
  lv_obj_add_style(sl, &sh_st_slider_knob, LV_PART_KNOB);

  lv_obj_t* pct = sh_label(r, "", &sh_st_sub);
  lv_label_set_text_fmt(pct, "%d%%", (int)value);
  lv_obj_add_event_cb(sl, bright_slider_cb, LV_EVENT_VALUE_CHANGED, pct);

  g_bright_slider = sl; /* 供自动亮度回调禁用 */
  return r;
}

static lv_obj_t* timeout_row(lv_obj_t* parent) {
  lv_obj_t* r = lv_obj_create(parent);
  lv_obj_add_style(r, &sh_st_row, 0);
  lv_obj_set_size(r, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(r, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(r, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(r, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);
  sh_label(r, "屏保时长", &sh_st_title);
  timeout_label = sh_label(r, timeout_opts[timeout_idx], &sh_st_sub);
  lv_obj_t* img = lv_image_create(r);
  lv_obj_set_size(img, 24, 24);
  lv_image_set_src(img, SH_ICON_RIGHT);
  lv_obj_add_event_cb(r, timeout_cb, LV_EVENT_CLICKED, NULL);
  return r;
}

static void section_title(lv_obj_t* parent, const char* txt) {
  lv_obj_t* t = sh_label(parent, txt, &sh_st_sub);
  lv_obj_set_style_margin_top(t, 12, 0);
}

/* ── 设置页组装 ─────────────────────────────────────────────── */
void sh_settings_create(lv_obj_t* parent) {
  lv_obj_t* page = sh_page(parent);

  static int32_t col_dsc[] = {LV_GRID_FR(2), LV_GRID_FR(3),
                              LV_GRID_TEMPLATE_LAST};
  static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
  lv_obj_set_layout(page, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(page, col_dsc, row_dsc);
  lv_obj_set_style_pad_gap(page, 14, 0);

  /* ── 左列：家庭 + 关于 ── */
  lv_obj_t* left = lv_obj_create(page);
  lv_obj_remove_style_all(left);
  lv_obj_set_grid_cell(left, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH,
                       0, 1);
  lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(left, 14, 0);
  lv_obj_remove_flag(left, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* fam = sh_card(left);
  lv_obj_set_size(fam, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(fam, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(fam, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_t* info = lv_obj_create(fam);
  lv_obj_remove_style_all(info);
  lv_obj_set_size(info, 200, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(info, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(info, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(info, 14, 0);
  lv_obj_t* avatar = sh_icon_box(info, SH_ICON_HOME);
  lv_obj_set_size(avatar, 52, 52);
  lv_obj_t* fcol = lv_obj_create(info);
  lv_obj_remove_style_all(fcol);
  lv_obj_set_size(fcol, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_grow(fcol, 1);
  lv_obj_set_flex_flow(fcol, LV_FLEX_FLOW_COLUMN);
  lv_obj_remove_flag(fcol, LV_OBJ_FLAG_SCROLLABLE);
  sh_label(fcol, "我的家", &sh_st_title);
  lv_obj_t* fsub = sh_label(fcol, "3 位成员 · 13 台设备", &sh_st_sub);
  lv_obj_set_style_margin_top(fsub, 4, 0);
  lv_obj_t* img_right = lv_image_create(fam);
  lv_obj_set_size(img_right, 24, 24);
  lv_image_set_src(img_right, SH_ICON_RIGHT);

  lv_obj_t* about = sh_card(left);
  lv_obj_set_size(about, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(about, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_hor(about, 18, 0);
  lv_obj_set_style_pad_ver(about, 6, 0);
  row(about, "系统版本", "V1.0.0", false);
  row(about, "图形引擎", "LVGL v9.0", false);
  lv_obj_t* last = row(about, "固件", "2.1.8", true);
  lv_obj_set_style_border_width(last, 0, 0); /* 末行去发丝边 */

  /* ── 右列：选项列表 ── */
  lv_obj_t* list = sh_card(page);
  lv_obj_add_flag(list, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_grid_cell(list, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH,
                       0, 1);
  lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_hor(list, 20, 0);
  lv_obj_set_style_pad_ver(list, 10, 0);
  lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);
  lv_obj_add_style(list, &sh_st_scrollbar, LV_PART_SCROLLBAR);

  section_title(list, "系统设置");
  row_with_switch(list, "深色模式", sh_dark, dark_mode_cb);
  row_with_slider(list, "亮度", 70);
  row_with_switch(list, "自动亮度", true, auto_bright_cb);
  lv_obj_add_state(g_bright_slider, LV_STATE_DISABLED); /* 初始自动亮度开 */
  timeout_row(list);

  section_title(list, "设备管理");
  row(list, "设备列表", "13 台", true);
  row(list, "固件升级", "1 个可更新", true);
  row(list, "离线设备", "0 台", true);

  section_title(list, "用户配置");
  row(list, "账号与安全", NULL, true);
  row(list, "家庭与成员", "3 位成员", true);
  lv_obj_t* notify = row_with_switch(list, "消息通知", true, NULL);
  lv_obj_set_style_border_width(notify, 0, 0); /* 末行去发丝边 */
}