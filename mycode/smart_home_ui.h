/**
 * smart_home_ui.h
 * ─────────────────────────────────────────────────────────────
 * 米家（Mi Home）风格智能中控 UI · LVGL v9 · 1024×600 横屏
 *
 * 静态界面框架：仅布局 / 样式 / 结构，不含业务逻辑。
 * 全部用户可见文案为中文字符串 —— 默认字体（Montserrat）无中文字形，
 * 会显示为占位框；生成 CJK 字体后即可正常显示，见 README。
 */
#ifndef SMART_HOME_UI_H
#define SMART_HOME_UI_H

#include "lvgl.h"
#include "sh_icons.h"

/* ── 字体回退 ──────────────────────────────────────────────────
 * 如需中文：用官方字体转换器（lv_font_conv 或在线工具）从
 * MiSans-Regular.ttf 生成 14 / 16 / 24 / 32 四档字体，覆盖
 * 常用汉字范围（如 0x4E00-0x9FFF 子集），然后在编译命令行重定义：
 *   -DSH_FONT_14=&lv_font_misans_14  等。 */
#if 1
#ifndef SH_FONT_14
#define SH_FONT_14 lv_font_misans_regular_14
#endif
#ifndef SH_FONT_16
#define SH_FONT_16 lv_font_misans_regular_16
#endif
#ifndef SH_FONT_24
#define SH_FONT_24 lv_font_misans_regular_24
#endif
#ifndef SH_FONT_32
#define SH_FONT_32 lv_font_misans_regular_32
#endif
#else
#ifndef SH_FONT_14
#define SH_FONT_14 (&lv_font_montserrat_14)
#endif
#ifndef SH_FONT_16
#define SH_FONT_16 (&lv_font_montserrat_16)
#endif
#ifndef SH_FONT_24
#define SH_FONT_24 (&lv_font_montserrat_24)
#endif
#ifndef SH_FONT_32
#define SH_FONT_32 (&lv_font_montserrat_32)
#endif
#endif

#ifndef SH_ICON_HOME
#define SH_ICON_HOME (&sh_img_home)
#endif
#ifndef SH_ICON_AC
#define SH_ICON_AC (&sh_img_ac)
#endif
#ifndef SH_ICON_BACK
#define SH_ICON_BACK (&sh_img_back)
#endif
#ifndef SH_ICON_BATH
#define SH_ICON_BATH (&sh_img_bath)
#endif
#ifndef SH_ICON_BED
#define SH_ICON_BED (&sh_img_bed)
#endif
#ifndef SH_ICON_BOLT
#define SH_ICON_BOLT (&sh_img_bolt)
#endif
#ifndef SH_ICON_BOOK
#define SH_ICON_BOOK (&sh_img_book)
#endif
#ifndef SH_ICON_BULB
#define SH_ICON_BULB (&sh_img_bulb)
#endif
#ifndef SH_ICON_CHART
#define SH_ICON_CHART (&sh_img_chart)
#endif
#ifndef SH_ICON_CURTAIN
#define SH_ICON_CURTAIN (&sh_img_curtain)
#endif
#ifndef SH_ICON_DROP
#define SH_ICON_DROP (&sh_img_drop)
#endif
#ifndef SH_ICON_LEAVE
#define SH_ICON_LEAVE (&sh_img_leave)
#endif
#ifndef SH_ICON_MINUS
#define SH_ICON_MINUS (&sh_img_minus)
#endif
#ifndef SH_ICON_MOON
#define SH_ICON_MOON (&sh_img_moon)
#endif
#ifndef SH_ICON_PLANT
#define SH_ICON_PLANT (&sh_img_plant)
#endif
#ifndef SH_ICON_PLUS
#define SH_ICON_PLUS (&sh_img_plus)
#endif
#ifndef SH_ICON_POT
#define SH_ICON_POT (&sh_img_pot)
#endif
#ifndef SH_ICON_POWER
#define SH_ICON_POWER (&sh_img_power)
#endif
#ifndef SH_ICON_PURIFIER
#define SH_ICON_PURIFIER (&sh_img_purifier)
#endif
#ifndef SH_ICON_RIGHT
#define SH_ICON_RIGHT (&sh_img_right)
#endif
#ifndef SH_ICON_SOFA
#define SH_ICON_SOFA (&sh_img_sofa)
#endif
#ifndef SH_ICON_SUNRISE
#define SH_ICON_SUNRISE (&sh_img_sunrise)
#endif
#ifndef SH_ICON_THERMO
#define SH_ICON_THERMO (&sh_img_thermo)
#endif
#ifndef SH_ICON_WIFI
#define SH_ICON_WIFI (&sh_img_wifi)
#endif
#ifndef SH_ICON_SPEAKER
#define SH_ICON_SPEAKER (&sh_img_speaker)
#endif
#ifndef SH_ICON_FILM
#define SH_ICON_FILM (&sh_img_film)
#endif
#ifndef SH_ICON_SUN
#define SH_ICON_SUN (&sh_img_sun)
#endif
extern lv_font_t* lv_font_misans_regular_14;
extern lv_font_t* lv_font_misans_regular_16;
extern lv_font_t* lv_font_misans_regular_24;
extern lv_font_t* lv_font_misans_regular_32;
/* 全局入口：主题 + 状态栏 + 底部导航（lv_tabview）+ 四个页签 */
void smart_home_ui_init(void);

/* 深色 / 浅色双模式：切换色板 + 全部共享样式，并刷新图表等直设色对象 */
void smart_home_set_dark(bool dark);
bool smart_home_is_dark(void);

/* 主屏幕（tabview 所在屏），供房间详情等子屏幕返回 */
lv_obj_t* smart_home_get_main_screen(void);

#endif /* SMART_HOME_UI_H */