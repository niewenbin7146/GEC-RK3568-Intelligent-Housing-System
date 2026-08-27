/**
 * sh_theme.c — 色板+共享样式实现（浅色 / 深色双模式）
 *
 * 主题机制：所有屏幕复用这里的 lv_style_t。切换主题只改样式属性
 *
 */
#include "sh_theme.h"

sh_palette_t sh_pal;
bool sh_dark = false;

/* —— 两套色板 ———————————————————————————————————————————— */
static const sh_palette_t SH_LIGHT = {
    .bg = {.red = 0xF5, .green = 0xF5, .blue = 0xF5},
    .card = {.red = 0xFF, .green = 0xFF, .blue = 0xFF},
    .fg = {.red = 0x33, .green = 0x33, .blue = 0x33},
    .sub = {.red = 0x99, .green = 0x99, .blue = 0x99},
    .border = {.red = 0xEE, .green = 0xEE, .blue = 0xEE},
    .icon_bg = {.red = 0xFF, .green = 0xFF, .blue = 0xFF},
    .accent = {.red = 0xFF, .green = 0x6B, .blue = 0x00},
    .accent_soft = {.red = 0xFF, .green = 0xF1, .blue = 0xE6}

};

static const sh_palette_t SH_DARK = {
    .bg = {.red = 0x17, .green = 0x18, .blue = 0x1B},
    .card = {.red = 0x23, .green = 0x25, .blue = 0x29},
    .fg = {.red = 0xF2, .green = 0xF3, .blue = 0xF5},
    .sub = {.red = 0x8A, .green = 0x8F, .blue = 0x96},
    .border = {.red = 0x33, .green = 0x36, .blue = 0x3B},
    .icon_bg = {.red = 0x2E, .green = 0x31, .blue = 0x36},
    .accent = {.red = 0xFF, .green = 0x7A, .blue = 0x1F},
    .accent_soft = {.red = 0x3B, .green = 0x2B, .blue = 0x1E}

};

/* —— 主题订阅表 —————————————————————————————————————————————— */
#define SH_MAX_SUBS 8
static sh_theme_cb_t subs[SH_MAX_SUBS];
static int sub_n = 0;

void sh_theme_subscribe(sh_theme_cb_t cb) {
  if (sub_n < SH_MAX_SUBS) subs[sub_n++] = cb;
}

/* —— 样式：结构只初始化一次，颜色随主题刷新 —————————————————— */
lv_style_t sh_st_screen, sh_st_card, sh_st_icon, sh_st_title, sh_st_sub,
    sh_st_h1, sh_st_big, sh_st_sec, sh_st_row, sh_st_chip, sh_st_btn,
    sh_st_btn_prime, sh_st_slider_ind, sh_st_slider_knob, sh_st_sw_on,
    sh_st_bar_top, sh_st_bar_bottom, sh_st_tab, sh_st_tab_on, sh_st_chart_div,
    sh_st_scrollbar, sh_st_chip_v2;

static void style_init(void) {
  /* 屏幕底 */
  lv_style_init(&sh_st_screen);
  lv_style_set_bg_opa(&sh_st_screen, LV_OPA_COVER);
  lv_style_set_pad_all(&sh_st_screen, 0);

  /* 白卡：圆角14 + 发丝边 + 低阴影 */
  lv_style_init(&sh_st_card);
  lv_style_set_radius(&sh_st_card, 14);
  lv_style_set_bg_opa(&sh_st_card, LV_OPA_COVER);
  lv_style_set_border_width(&sh_st_card, 1);
  lv_style_set_shadow_width(&sh_st_card, 18);
  lv_style_set_shadow_ofs_y(&sh_st_card, 4);
  lv_style_set_shadow_opa(&sh_st_card, LV_OPA_10);
  lv_style_set_pad_all(&sh_st_card, 16);

  /* 图标底板 40x40（尺寸由调用方调整） */
  lv_style_init(&sh_st_icon);
  lv_style_set_radius(&sh_st_icon, 12);
  lv_style_set_bg_opa(&sh_st_icon, LV_OPA_COVER);

  /* 文字 */
  lv_style_init(&sh_st_title);
  lv_style_set_text_font(&sh_st_title, SH_FONT_16);
  lv_style_set_text_color(&sh_st_title, sh_pal.fg);
  lv_style_init(&sh_st_sub);
  lv_style_set_text_font(&sh_st_sub, SH_FONT_14);
  lv_style_set_text_color(&sh_st_sub, sh_pal.sub);
  lv_style_init(&sh_st_h1);
  lv_style_set_text_font(&sh_st_h1, SH_FONT_24);
  lv_style_set_text_color(&sh_st_h1, sh_pal.fg);
  lv_style_init(&sh_st_big);
  lv_style_set_text_font(&sh_st_big, SH_FONT_32);
  lv_style_set_text_color(&sh_st_big, sh_pal.fg);
  lv_style_init(&sh_st_sec);
  lv_style_set_text_font(&sh_st_sec, SH_FONT_14);
  lv_style_set_text_color(&sh_st_sec, sh_pal.fg);

  /* 设置行：底部发丝边 */
  lv_style_init(&sh_st_row);
  lv_style_set_bg_opa(&sh_st_row, LV_OPA_TRANSP);
  lv_style_set_border_width(&sh_st_row, 1);
  lv_style_set_border_side(&sh_st_row, LV_BORDER_SIDE_BOTTOM);
  lv_style_set_radius(&sh_st_row, 0);
  lv_style_set_pad_ver(&sh_st_row, 14);

  /* 状态胶囊 */
  lv_style_init(&sh_st_chip);
  lv_style_set_radius(&sh_st_chip, LV_RADIUS_CIRCLE);
  lv_style_set_bg_opa(&sh_st_chip, LV_OPA_COVER);
  lv_style_set_pad_hor(&sh_st_chip, 14);
  lv_style_set_pad_ver(&sh_st_chip, 7);

  /* 状态胶囊2 */
  lv_style_init(&sh_st_chip_v2);
  lv_style_set_radius(&sh_st_chip_v2, LV_RADIUS_CIRCLE);
  lv_style_set_bg_opa(&sh_st_chip_v2, LV_OPA_COVER);
  lv_style_set_pad_hor(&sh_st_chip_v2, 14);
  lv_style_set_pad_ver(&sh_st_chip_v2, 7);

  /* 按钮 */
  lv_style_init(&sh_st_btn);
  lv_style_set_radius(&sh_st_btn, LV_RADIUS_CIRCLE);
  lv_style_set_bg_opa(&sh_st_btn, LV_OPA_COVER);
  lv_style_set_border_width(&sh_st_btn, 1);
  lv_style_set_pad_hor(&sh_st_btn, 18);
  lv_style_set_pad_ver(&sh_st_btn, 8);

  lv_style_init(&sh_st_btn_prime);
  lv_style_set_radius(&sh_st_btn_prime, LV_RADIUS_CIRCLE);
  lv_style_set_bg_opa(&sh_st_btn_prime, LV_OPA_COVER);
  lv_style_set_pad_hor(&sh_st_btn_prime, 20);
  lv_style_set_pad_ver(&sh_st_btn_prime, 9);
  // lv_style_set_text_font(&sh_st_btn_prime, SH_FONT_14);

  /* 滑块 */
  lv_style_init(&sh_st_slider_ind);            /* LV_PART_INDICATOR 上使用 */
  lv_style_init(&sh_st_slider_knob);           /* LV_PART_KNOB 上使用 */
  lv_style_set_pad_all(&sh_st_slider_knob, 7); /* 扩大触控热区 */

  /* 开关 ON 指示（LV_PART_INDICATOR | LV_STATE_CHECKED 上使用） */
  lv_style_init(&sh_st_sw_on);

  /* 顶 / 底栏 */
  lv_style_init(&sh_st_bar_top);
  lv_style_set_bg_opa(&sh_st_bar_top, LV_OPA_COVER);
  lv_style_set_border_width(&sh_st_bar_top, 1);
  lv_style_set_border_side(&sh_st_bar_top, LV_BORDER_SIDE_BOTTOM);
  lv_style_set_radius(&sh_st_bar_top, 0);
  lv_style_set_pad_hor(&sh_st_bar_top, 24);

  lv_style_init(&sh_st_bar_bottom);
  lv_style_set_bg_opa(&sh_st_bar_bottom, LV_OPA_COVER);
  lv_style_set_border_width(&sh_st_bar_bottom, 1);
  lv_style_set_border_side(&sh_st_bar_bottom, LV_BORDER_SIDE_TOP);
  lv_style_set_radius(&sh_st_bar_bottom, 0);

  /* 导航按钮 */
  lv_style_init(&sh_st_tab);
  lv_style_set_bg_opa(&sh_st_tab, LV_OPA_TRANSP);
  lv_style_set_border_width(&sh_st_tab, 0);
  lv_style_set_radius(&sh_st_tab, 0);
  // lv_style_set_text_font(&sh_st_tab, SH_FONT_14);

  lv_style_init(&sh_st_tab_on); /* LV_STATE_CHECKED 上使用 */

  /* 图表网格线（LV_PART_ITEMS 上使用） */
  lv_style_init(&sh_st_chart_div);
  lv_style_set_line_width(&sh_st_chart_div, 1);

  /* 滚动条 */
  lv_style_init(&sh_st_scrollbar);
  lv_style_set_width(&sh_st_scrollbar, 4);
  lv_style_set_radius(&sh_st_scrollbar, 2);
  lv_style_set_bg_opa(&sh_st_scrollbar, LV_OPA_40);
}

/* ── 主题应用：改样式属性 → 整屏失效 → 通知订阅者 ───────────── */
void sh_theme_apply(bool dark) {
  sh_dark = dark;
  sh_pal = dark ? SH_DARK : SH_LIGHT;

  lv_style_set_bg_color(&sh_st_screen, sh_pal.bg);

  lv_style_set_bg_color(&sh_st_card, sh_pal.card);
  lv_style_set_border_color(&sh_st_card, sh_pal.border);
  lv_style_set_shadow_color(&sh_st_card, sh_pal.fg);

  lv_style_set_bg_color(&sh_st_icon, sh_pal.icon_bg);
  lv_style_set_text_color(&sh_st_icon, sh_pal.sub);

  lv_style_set_text_color(&sh_st_title, sh_pal.fg);
  lv_style_set_text_color(&sh_st_sub, sh_pal.sub);
  lv_style_set_text_color(&sh_st_h1, sh_pal.fg);
  lv_style_set_text_color(&sh_st_big, sh_pal.fg);
  lv_style_set_text_color(&sh_st_sec, sh_pal.fg);

  lv_style_set_border_color(&sh_st_row, sh_pal.border);

  lv_style_set_bg_color(&sh_st_chip, sh_pal.icon_bg);
  lv_style_set_text_color(&sh_st_chip, sh_pal.fg);

  lv_style_set_bg_color(&sh_st_chip_v2, sh_pal.bg);
  lv_style_set_text_color(&sh_st_chip_v2, sh_pal.fg);

  lv_style_set_bg_color(&sh_st_btn, sh_pal.icon_bg);
  lv_style_set_border_color(&sh_st_btn, sh_pal.border);
  lv_style_set_text_color(&sh_st_btn, sh_pal.fg);

  lv_style_set_bg_color(&sh_st_btn_prime, sh_pal.accent);
  lv_style_set_text_color(&sh_st_btn_prime, sh_pal.card);

  lv_style_set_bg_color(&sh_st_slider_ind, sh_pal.accent);
  lv_style_set_bg_color(&sh_st_slider_knob, sh_pal.card);
  lv_style_set_border_color(&sh_st_slider_knob, sh_pal.accent);
  lv_style_set_border_width(&sh_st_slider_knob, 3);
  lv_style_set_shadow_color(&sh_st_slider_knob, sh_pal.fg);

  lv_style_set_bg_color(&sh_st_sw_on, sh_pal.accent);

  lv_style_set_bg_color(&sh_st_bar_top, sh_pal.card);
  lv_style_set_border_color(&sh_st_bar_top, sh_pal.border);
  lv_style_set_bg_color(&sh_st_bar_bottom, sh_pal.card);
  lv_style_set_border_color(&sh_st_bar_bottom, sh_pal.border);

  lv_style_set_text_color(&sh_st_tab, sh_pal.sub);
  lv_style_set_text_color(&sh_st_tab_on, sh_pal.accent);

  lv_style_set_line_color(&sh_st_chart_div, sh_pal.border);
  lv_style_set_bg_color(&sh_st_scrollbar, sh_pal.sub);

  lv_obj_invalidate(lv_screen_active());
  for (int i = 0; i < sub_n; i++) subs[i]();
}

void sh_theme_init(void) {
  style_init();
  sh_theme_apply(false); /* 默认浅色 */
}

/* ── 常用构件 ───────────────────────────────────────────────── */
lv_obj_t* sh_card(lv_obj_t* parent) {
  lv_obj_t* o = lv_obj_create(parent);
  lv_obj_add_style(o, &sh_st_card, 0);
  lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
  return o;
}

lv_obj_t* sh_label(lv_obj_t* parent, const char* txt, const lv_style_t* style) {
  lv_obj_t* o = lv_label_create(parent);
  lv_label_set_text(o, txt);
  lv_obj_add_style(o, style, 0);
  return o;
}

lv_obj_t* sh_icon_box(lv_obj_t* parent, const void* image_src) {
  lv_obj_t* box = lv_obj_create(parent);
  lv_obj_add_style(box, &sh_st_icon, 0);
  lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_size(box, 40, 40);
  lv_obj_t* ico = lv_image_create(box);
  lv_obj_set_size(ico, 24, 24);
  lv_image_set_src(ico, image_src);
  /* 统一拉伸适配到 24×24，防止未来放入其它尺寸图标时溢出 */
  lv_image_set_align(ico, LV_IMAGE_ALIGN_STRETCH);
  lv_obj_center(ico);
  return box;
}

lv_obj_t* sh_page(lv_obj_t* parent) {
  lv_obj_t* o = lv_obj_create(parent);
  lv_obj_add_style(o, &sh_st_screen, 0);
  lv_obj_set_size(o, LV_PCT(100), LV_PCT(100));
  lv_obj_set_flex_flow(o, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(o, 24, 0);
  lv_obj_set_style_pad_gap(o, 16, 0);
  lv_obj_set_scrollbar_mode(o, LV_SCROLLBAR_MODE_AUTO);
  lv_obj_add_style(o, &sh_st_scrollbar, LV_PART_SCROLLBAR);
  return o;
}
