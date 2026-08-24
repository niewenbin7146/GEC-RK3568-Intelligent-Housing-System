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

/* ── 字体回退 ──────────────────────────────────────────────────
 * 如需中文：用官方字体转换器（lv_font_conv 或在线工具）从
 * MiSans-Regular.ttf 生成 14 / 16 / 24 / 32 四档字体，覆盖
 * 常用汉字范围（如 0x4E00-0x9FFF 子集），然后在编译命令行重定义：
 *   -DSH_FONT_14=&lv_font_misans_14  等。 */
#ifndef SH_FONT_14
#define SH_FONT_14 &lv_font_montserrat_14
#endif
#ifndef SH_FONT_16
#define SH_FONT_16 &lv_font_montserrat_16
#endif
#ifndef SH_FONT_24
#define SH_FONT_24 &lv_font_montserrat_24
#endif
#ifndef SH_FONT_32
#define SH_FONT_32 &lv_font_montserrat_32
#endif

/* 全局入口：主题 + 状态栏 + 底部导航（lv_tabview）+ 四个页签 */
void smart_home_ui_init(void);

/* 深色 / 浅色双模式：切换色板 + 全部共享样式，并刷新图表等直设色对象 */
void smart_home_set_dark(bool dark);
bool smart_home_is_dark(void);

/* 主屏幕（tabview 所在屏），供房间详情等子屏幕返回 */
lv_obj_t* smart_home_get_main_screen(void);

#endif /* SMART_HOME_UI_H */