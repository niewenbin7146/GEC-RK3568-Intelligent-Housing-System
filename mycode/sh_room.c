/**
 * sh_room.c — 房间详情页（独立屏幕）
 * 头部（返回 / 房间名 / 环境）+ 设备卡片网格（3×2）：
 * 灯光带亮度滑块、空调带温度步进与制冷/制热切换、窗帘带开合滑块、其余为开关。
 * 全部控件已接入交互逻辑：开关 / 滑块 / 步进实时更新状态文字与图标，
 * 头部「在线设备数」随开关状态同步刷新；
 * 开启态图标切换为内嵌橙色图标（C 数组），关闭态恢复原图标。
 */
#include <stdio.h>

#include "sh_screens.h"
#include "sh_theme.h"

static lv_obj_t* room_scr = NULL;
static lv_obj_t* room_title = NULL;
static lv_obj_t* room_sub = NULL;

typedef enum {
  CTRL_NONE = 0,        /* 只读（如传感器） */
  CTRL_SWITCH = 1 << 0, /* 开关 */
  CTRL_SLIDER = 1 << 1, /* 滑块（亮度 / 开合度） */
  CTRL_TEMP = 1 << 2,   /* 温度步进 */
} sh_ctrl_t;

typedef struct {
  const char* name;
  const void* img_src; /* 关闭态图标 */
  const void* img_on;  /* 开启态橙色图标 */
  sh_ctrl_t ctrl;
  bool on;            /* 当前开关状态 */
  int32_t value;      /* 亮度/开合 0-100，或温度 16-30 */
  const char* metric; /* 滑块度量词（"亮度"/"开合"），NULL 表示无 */
  const char* state;  /* 只读传感器静态文本 */
  bool heating;       /* 空调制热模式（false=制冷），其余设备忽略 */
} sh_device_t;

static sh_device_t living_room_devices[] = {
    {"智能吸顶灯", SH_ICON_BULB, &sh_img_obulb, CTRL_SLIDER | CTRL_SWITCH, true,
     80, "亮度", NULL},
    {"空调", SH_ICON_AC, &sh_img_oac, CTRL_TEMP | CTRL_SWITCH, true, 26, NULL,
     NULL},
    {"智能窗帘", SH_ICON_CURTAIN, &sh_img_ocurtain, CTRL_SLIDER | CTRL_SWITCH,
     true, 60, "开合", NULL},
    {"空气净化器", SH_ICON_PURIFIER, &sh_img_opurifier, CTRL_SWITCH, false, 0,
     NULL, NULL},
    {"小爱音箱", SH_ICON_SPEAKER, &sh_img_ospeaker, CTRL_SWITCH, false, 0, NULL,
     NULL},
    {"温湿度计", SH_ICON_THERMO, &sh_img_othermo, CTRL_NONE, false, 0, NULL,
     "26.5°C · 58%"},
};

static sh_device_t master_bedroom_devices[] = {
    {"智能吸顶灯", SH_ICON_BULB, &sh_img_obulb, CTRL_SLIDER | CTRL_SWITCH, true,
     80, "亮度", NULL},
    {"空调", SH_ICON_AC, &sh_img_oac, CTRL_TEMP | CTRL_SWITCH, true, 24, NULL,
     NULL},
    {"智能窗帘", SH_ICON_CURTAIN, &sh_img_ocurtain, CTRL_SLIDER | CTRL_SWITCH,
     true, 50, "开合", NULL},
    {"空气加湿器", SH_ICON_DROP, &sh_img_odrop, CTRL_SWITCH, false, 0, NULL,
     NULL},
};

static sh_device_t secondary_bedroom_devices[] = {
    {"台灯", SH_ICON_BULB, &sh_img_obulb, CTRL_SLIDER | CTRL_SWITCH, true, 80,
     "亮度", NULL},
    {"智能插座", SH_ICON_POWER, &sh_img_opower, CTRL_SWITCH, true, 0, NULL,
     NULL},
};

static sh_device_t kitchen_devices[] = {
    {"烟机插座", SH_ICON_POWER, &sh_img_opower, CTRL_SWITCH, false, 0, NULL,
     NULL},
    {"厨房灯", SH_ICON_BULB, &sh_img_obulb, CTRL_SWITCH, false, 0, NULL, NULL},
    {"温湿度计", SH_ICON_THERMO, &sh_img_othermo, CTRL_NONE, false, 0, NULL,
     "26.5°C · 58%"},
};

static sh_device_t shower_room_devices[] = {
    {"浴霸", SH_ICON_BULB, &sh_img_obulb, CTRL_SWITCH, false, 0, NULL, NULL},
    {"热水器", SH_ICON_BOLT, &sh_img_obolt, CTRL_SWITCH, false, 0, NULL, NULL},
};

static sh_device_t balcony_devices[] = {
    {"智能晾衣架", SH_ICON_PURIFIER, &sh_img_opurifier, CTRL_SWITCH, false, 0,
     NULL, NULL},
    {"绿植浇灌", SH_ICON_SPEAKER, &sh_img_ospeaker, CTRL_SWITCH, false, 0, NULL,
     NULL},
};

/* 当前房间的设备表与设备数（懒构建时填充） */
static sh_device_t* g_devices = NULL;
static int g_dev_n = 0;
static const sh_room_t* g_room = NULL;

/* —— 卡片上下文：把「设备数据 + 需要动态刷新的控件」绑在一起 —— */
#define SH_MAX_DEV 6
typedef struct {
  sh_device_t* d;
  lv_obj_t* icon_img;    /* 图标图像（开关态切换 o*.png） */
  lv_obj_t* state_label; /* 状态文字 */
  lv_obj_t* slider;      /* 亮度/开合滑块，无则 NULL */
  lv_obj_t* temp_val;    /* 温度数值标签，无则 NULL */
  lv_obj_t* min_btn;     /* 温度减按钮，无则 NULL */
  lv_obj_t* plus_btn;    /* 温度加按钮，无则 NULL */
  lv_obj_t* mode_btn;    /* 制冷/制热切换按钮，无则 NULL */
  lv_obj_t* mode_label;  /* 模式按钮文字 */
} dev_card_t;

static dev_card_t g_cards[SH_MAX_DEV];

static void back_cb(lv_event_t* e) {
  LV_UNUSED(e);
  lv_screen_load(smart_home_get_main_screen());
  if (room_scr != NULL) lv_obj_delete(room_scr);
  room_scr = NULL;
  room_title = NULL;
  room_sub = NULL;
}

/* —— 图标：开启态切换为橙色图标（内嵌 C 数组），关闭态恢复原图 —— */
static void icon_set_on(lv_obj_t* img, const void* off_src, const void* on_src,
                        bool on) {
  if (img == NULL) return;
  lv_image_set_src(img, on ? on_src : off_src);
}

/* —— 状态文字生成 —— */
static void device_state_text(const sh_device_t* d, char* buf, size_t n) {
  if (d->ctrl == CTRL_NONE) {
    snprintf(buf, n, "%s", d->state ? d->state : "");
    return;
  }
  if (d->ctrl & CTRL_SLIDER) {
    snprintf(buf, n, d->on ? "已开启 · %s %d%%" : "已关闭",
             d->metric ? d->metric : "", (int)d->value);
  } else if (d->ctrl & CTRL_TEMP) {
    snprintf(buf, n, d->on ? "%s · 已开启" : "已关闭",
             d->heating ? "制热" : "制冷");
  } else {
    snprintf(buf, n, d->on ? "已开启" : "已关闭");
  }
}

/* —— 刷新某张设备卡片 + 头部在线数 —— */
static void dev_refresh(dev_card_t* c) {
  if (c == NULL || c->d == NULL) return;
  bool on = c->d->on;

  char buf[64];
  device_state_text(c->d, buf, sizeof(buf));
  if (c->state_label) lv_label_set_text(c->state_label, buf);

  /* 图标染色：开启态切橙色图标 */
  if (c->icon_img) icon_set_on(c->icon_img, c->d->img_src, c->d->img_on, on);

  /* 关闭态禁用滑块 / 温度步进按钮 */
  if (c->slider) {
    if (on)
      lv_obj_remove_state(c->slider, LV_STATE_DISABLED);
    else
      lv_obj_add_state(c->slider, LV_STATE_DISABLED);
  }
  if (c->min_btn) {
    if (on)
      lv_obj_remove_state(c->min_btn, LV_STATE_DISABLED);
    else
      lv_obj_add_state(c->min_btn, LV_STATE_DISABLED);
  }
  if (c->plus_btn) {
    if (on)
      lv_obj_remove_state(c->plus_btn, LV_STATE_DISABLED);
    else
      lv_obj_add_state(c->plus_btn, LV_STATE_DISABLED);
  }
  if (c->mode_btn) {
    if (on)
      lv_obj_remove_state(c->mode_btn, LV_STATE_DISABLED);
    else
      lv_obj_add_state(c->mode_btn, LV_STATE_DISABLED);
  }

  /* 头部在线设备数同步刷新 */
  if (room_sub != NULL && g_room != NULL) {
    int online = 0;
    for (int i = 0; i < g_dev_n; i++) {
      if (g_devices[i].on) online++;
    }
    lv_label_set_text_fmt(room_sub, "%d 台设备开启 · %s · %s", online,
                          g_room->temp, g_room->humi);
  }
}

/* —— 交互回调 —— */
static void switch_cb(lv_event_t* e) {
  lv_obj_t* sw = lv_event_get_target(e);
  dev_card_t* c = lv_event_get_user_data(e);
  c->d->on = lv_obj_has_state(sw, LV_STATE_CHECKED);
  dev_refresh(c);
}

static void slider_cb(lv_event_t* e) {
  lv_obj_t* sl = lv_event_get_target(e);
  dev_card_t* c = lv_event_get_user_data(e);
  c->d->value = lv_slider_get_value(sl);
  dev_refresh(c);
}

static void temp_adjust(dev_card_t* c, int delta) {
  c->d->value += delta;
  if (c->d->value < 16) c->d->value = 16;
  if (c->d->value > 30) c->d->value = 30;
  if (c->temp_val) lv_label_set_text_fmt(c->temp_val, "%d°C", (int)c->d->value);
  dev_refresh(c);
}
static void temp_minus_cb(lv_event_t* e) {
  temp_adjust(lv_event_get_user_data(e), -1);
}
static void temp_plus_cb(lv_event_t* e) {
  temp_adjust(lv_event_get_user_data(e), +1);
}

static void mode_cb(lv_event_t* e) {
  dev_card_t* c = lv_event_get_user_data(e);
  c->d->heating = !c->d->heating;
  if (c->mode_label) {
    lv_label_set_text(c->mode_label, c->d->heating ? "制热" : "制冷");
  }
  dev_refresh(c);
}

/* —— 控件构件 —— */
static lv_obj_t* make_switch(lv_obj_t* parent, bool on, dev_card_t* c) {
  lv_obj_t* sw = lv_switch_create(parent);
  lv_obj_set_size(sw, 52, 30);
  if (on) lv_obj_add_state(sw, LV_STATE_CHECKED);
  lv_obj_add_style(sw, &sh_st_sw_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
  lv_obj_add_event_cb(sw, switch_cb, LV_EVENT_VALUE_CHANGED, c);
  return sw;
}

static lv_obj_t* make_slider(lv_obj_t* parent, int32_t value, dev_card_t* c) {
  lv_obj_t* sl = lv_slider_create(parent);
  lv_obj_set_width(sl, LV_PCT(100));
  lv_slider_set_range(sl, 0, 100);
  lv_slider_set_value(sl, value, LV_ANIM_OFF);
  lv_obj_set_style_bg_color(sl, sh_pal.border, LV_PART_MAIN); /* 未选轨道 */
  lv_obj_add_style(sl, &sh_st_slider_ind, LV_PART_INDICATOR);
  lv_obj_add_style(sl, &sh_st_slider_knob, LV_PART_KNOB);
  lv_obj_add_event_cb(sl, slider_cb, LV_EVENT_VALUE_CHANGED, c);
  return sl;
}

static lv_obj_t* make_temp_stepper(lv_obj_t* parent, int32_t temp,
                                   dev_card_t* c) {
  lv_obj_t* row = lv_obj_create(parent);
  lv_obj_remove_style_all(row);
  lv_obj_set_size(row, LV_PCT(100), 55);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(row, 14, 0);
  lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* minus = lv_button_create(row);
  lv_obj_set_size(minus, 34, 34);
  lv_obj_add_style(minus, &sh_st_btn, 0);
  lv_obj_t* m_img = lv_image_create(minus);
  lv_obj_set_size(m_img, 24, 24);
  lv_image_set_src(m_img, SH_ICON_MINUS);
  lv_obj_center(m_img);
  lv_obj_add_event_cb(minus, temp_minus_cb, LV_EVENT_CLICKED, c);

  lv_obj_t* val = sh_label(row, "", &sh_st_title);
  lv_label_set_text_fmt(val, "%d°C", (int)temp);

  lv_obj_t* plus = lv_button_create(row);
  lv_obj_set_size(plus, 34, 34);
  lv_obj_add_style(plus, &sh_st_btn, 0);
  lv_obj_t* p_img = lv_image_create(plus);
  lv_obj_set_size(p_img, 24, 24);
  lv_image_set_src(p_img, SH_ICON_PLUS);
  lv_obj_center(p_img);
  lv_obj_add_event_cb(plus, temp_plus_cb, LV_EVENT_CLICKED, c);

  c->temp_val = val;
  c->min_btn = minus;
  c->plus_btn = plus;
  return row;
}

static lv_obj_t* make_mode_toggle(lv_obj_t* parent, bool heating,
                                  dev_card_t* c) {
  lv_obj_t* btn = lv_button_create(parent);
  lv_obj_add_style(btn, &sh_st_btn, 0);
  lv_obj_set_width(btn, LV_PCT(100));
  lv_obj_t* lbl = lv_label_create(btn);
  lv_label_set_text(lbl, heating ? "制热" : "制冷");
  lv_obj_set_style_text_font(lbl, SH_FONT_14, 0);
  lv_obj_center(lbl);
  lv_obj_add_event_cb(btn, mode_cb, LV_EVENT_CLICKED, c);
  c->mode_btn = btn;
  c->mode_label = lbl;
  return btn;
}

/* ── 设备卡片 ───────────────────────────────────────────────── */
static lv_obj_t* device_card(lv_obj_t* grid, sh_device_t* d, uint32_t col,
                             uint32_t row, dev_card_t* c) {
  c->d = d;
  c->icon_img = NULL;
  c->state_label = NULL;
  c->slider = NULL;
  c->temp_val = NULL;
  c->min_btn = NULL;
  c->plus_btn = NULL;
  c->mode_btn = NULL;
  c->mode_label = NULL;

  lv_obj_t* card = sh_card(grid);
  lv_obj_set_grid_cell(card, LV_GRID_ALIGN_STRETCH, col, 1,
                       LV_GRID_ALIGN_STRETCH, row, 1);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(card, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_START);
  lv_obj_set_style_pad_all(card, 16, 0);

  /* 顶行：图标 + 名称/状态 · 右侧开关 */
  lv_obj_t* top = lv_obj_create(card);
  lv_obj_remove_style_all(top);
  lv_obj_set_size(top, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(top, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(top, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(top, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* left = lv_obj_create(top);
  lv_obj_remove_style_all(left);
  lv_obj_set_size(left, 200, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(left, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(left, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(left, 12, 0);
  lv_obj_remove_flag(left, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* ico = sh_icon_box(left, d->img_src);
  c->icon_img = lv_obj_get_child(ico, 0);

  lv_obj_t* info_col = lv_obj_create(left);
  lv_obj_remove_style_all(info_col);
  lv_obj_set_size(info_col, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(info_col, LV_FLEX_FLOW_COLUMN);
  lv_obj_remove_flag(info_col, LV_OBJ_FLAG_SCROLLABLE);
  sh_label(info_col, d->name, &sh_st_title);
  c->state_label = sh_label(info_col, "", &sh_st_sub);
  lv_obj_set_style_margin_top(c->state_label, 3, 0);

  if (d->ctrl & CTRL_SWITCH) make_switch(top, d->on, c);

  /* 控制区 */
  if (d->ctrl & CTRL_SLIDER) c->slider = make_slider(card, d->value, c);
  if (d->ctrl & CTRL_TEMP) {
    make_temp_stepper(card, d->value, c);
    make_mode_toggle(card, d->heating, c);
  }

  dev_refresh(c); /* 刷新初始状态/图标/头部在线数 */
  return card;
}

/* ── 屏幕组装 ─────────────────────────────────────── */
static lv_obj_t* build_screen(const sh_room_t* r) {
  sh_device_t* devices = NULL;
  int size = 0;
  switch (r->num) {
    case LIVING:
      devices = living_room_devices;
      size = sizeof(living_room_devices);
      break;
    case MAS_BED:
      devices = master_bedroom_devices;
      size = sizeof(master_bedroom_devices);
      break;
    case SEC_BED:
      devices = secondary_bedroom_devices;
      size = sizeof(secondary_bedroom_devices);
      break;
    case KICTHEN:
      devices = kitchen_devices;
      size = sizeof(kitchen_devices);
      break;
    case SHOWER:
      devices = shower_room_devices;
      size = sizeof(shower_room_devices);
      break;
    case BALCONY:
      devices = balcony_devices;
      size = sizeof(balcony_devices);
      break;
    default:
      break;
  }
  g_devices = devices;
  g_dev_n = size / (int)sizeof(devices[0]);
  g_room = r;

  lv_obj_t* s = lv_obj_create(NULL);
  lv_obj_add_style(s, &sh_st_screen, 0);
  lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_flex_flow(s, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(s, 24, 0);
  lv_obj_set_style_pad_gap(s, 16, 0);

  /* 头部：返回 + 标题 + 环境胶囊 */
  lv_obj_t* head = lv_obj_create(s);
  lv_obj_remove_style_all(head);
  lv_obj_set_size(head, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(head, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(head, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(head, 14, 0);
  lv_obj_remove_flag(head, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* back = lv_button_create(head);
  lv_obj_set_size(back, 44, 44);
  lv_obj_add_style(back, &sh_st_btn, 0);
  lv_obj_set_style_radius(back, 12, 0);
  lv_obj_add_event_cb(back, back_cb, LV_EVENT_CLICKED, NULL);
  lv_obj_t* arrow = lv_image_create(back);
  lv_image_set_src(arrow, SH_ICON_BACK);
  lv_obj_center(arrow);

  lv_obj_t* tcol = lv_obj_create(head);
  lv_obj_remove_style_all(tcol);
  lv_obj_set_size(tcol, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_grow(tcol, 1);
  lv_obj_set_flex_flow(tcol, LV_FLEX_FLOW_COLUMN);
  lv_obj_remove_flag(tcol, LV_OBJ_FLAG_SCROLLABLE);
  room_title = sh_label(tcol, r->name, &sh_st_h1);
  char buf[64] = {0};
  snprintf(buf, sizeof(buf), "%s · %s", r->temp, r->humi);
  room_sub = sh_label(tcol, buf, &sh_st_sub);
  lv_obj_set_style_margin_top(room_sub, 4, 0);

  lv_obj_t* chip = sh_label(head, "空气 优", &sh_st_title);
  lv_obj_add_style(chip, &sh_st_chip, 0);

  /* 设备网格 3×2 */
  static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};
  static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                              LV_GRID_TEMPLATE_LAST};
  lv_obj_t* grid = lv_obj_create(s);
  lv_obj_remove_style_all(grid);
  lv_obj_set_size(grid, LV_PCT(100), LV_PCT(100));
  lv_obj_set_flex_grow(grid, 1);
  lv_obj_set_layout(grid, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
  lv_obj_set_style_pad_gap(grid, 14, 0);
  lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

  for (int i = 0; i < g_dev_n; i++) {
    device_card(grid, &g_devices[i], i % 3, i / 3, &g_cards[i]);
  }
  return s;
}

void sh_room_open(const sh_room_t* r) {
  if (room_scr == NULL) room_scr = build_screen(r);
  if (r->name != NULL && room_title != NULL) {
    lv_label_set_text(room_title, r->name);
  }
  lv_screen_load(room_scr);
}