#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#include "lvgl/demos/lv_demos.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/lvgl.h"
#include "mycode/2048.h"
#include "mycode/mainscr.h"
#include "mycode/photo_album.h"
static const char* getenv_default(const char* name, const char* dflt) {
  return getenv(name) ?: dflt;
}

#if LV_USE_LINUX_FBDEV
static void lv_linux_disp_init(void) {
  const char* device = getenv_default("LV_LINUX_FBDEV_DEVICE", "/dev/fb0");
  lv_display_t* disp = lv_linux_fbdev_create();

  lv_linux_fbdev_set_file(disp, device);

  lv_indev_t* indev =
      lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event6");
}
#elif LV_USE_LINUX_DRM
static void lv_linux_disp_init(void) {
  const char* device = getenv_default("LV_LINUX_DRM_CARD", "/dev/dri/card0");
  lv_display_t* disp = lv_linux_drm_create();

  lv_linux_drm_set_file(disp, device, -1);
}
#elif LV_USE_SDL
static void lv_linux_disp_init(void) {
  const int width = atoi(getenv("LV_SDL_VIDEO_WIDTH") ?: "1024");
  const int height = atoi(getenv("LV_SDL_VIDEO_HEIGHT") ?: "600");

  lv_sdl_window_create(width, height);
}
#else
#error Unsupported configuration
#endif
void test01() {
  // 创建活动屏幕
  lv_obj_t* scr = lv_screen_active();
  // 设置活动屏幕大小包裹子对象
  // lv_obj_set_size(scr, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  // 创建窗口对象，父对象为活动屏幕
  lv_obj_t* win = lv_obj_create(scr);
  // 设置对象大小为100*100
  lv_obj_set_size(win, 100, 100);
  // 设置对象大小为父对象的%50(不能和LV_SIZE_CONTENT同时使用)
  //  lv_obj_set_size(win,lv_pct(50),lv_pct(50));
  lv_obj_set_align(win, LV_ALIGN_CENTER);
}

void test02() {
  // 创建活动屏幕
  lv_obj_t* scr = lv_screen_active();
  // 设置活动屏幕大小包裹子对象
  // lv_obj_set_size(scr,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
  // 创建窗口对象
  lv_obj_t* win = lv_obj_create(scr);
  // 设置窗口对象宽度为512,高度为300
  lv_obj_set_size(win, 512, 300);
  // 设置对象位置在中央
  lv_obj_set_align(win, LV_ALIGN_CENTER);
  // 设置背景透明度
  lv_obj_set_style_bg_opa(win, LV_OPA_50, 0);
  // 设置背景颜色
  lv_obj_set_style_bg_color(win, lv_color_hex(0xffffff), 0);
  // 设置边框颜色
  lv_obj_set_style_border_color(win, lv_color_hex(0xffff00), 0);
  // 设置边框透明度
  lv_obj_set_style_border_opa(win, LV_OPA_COVER, 0);
  // 设置边框的宽度
  lv_obj_set_style_border_width(win, 10, 0);
  // 设置边框的弧度
  lv_obj_set_style_radius(win, 20, 0);
  // 设置边框的范围
  lv_obj_set_style_border_side(
      win, LV_BORDER_SIDE_INTERNAL | LV_BORDER_SIDE_LEFT | LV_BORDER_SIDE_RIGHT,
      0);
}

void test03() {
  // 创建活动屏幕
  lv_obj_t* scr = lv_screen_active();
  // 设置活动屏幕大小包裹子对象
  // lv_obj_set_size(scr,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
  // 创建窗口对象
  lv_obj_t* win = lv_obj_create(scr);
  // 设置窗口对象宽度为512,高度为300
  lv_obj_set_size(win, 512, 300);
  // 设置对象位置在中央
  lv_obj_set_align(win, LV_ALIGN_CENTER);
  // 设置背景透明度
  lv_obj_set_style_bg_opa(win, LV_OPA_50, 0);
  // 设置背景颜色
  lv_obj_set_style_bg_color(win, lv_color_hex(0xffffff), 0);
  // 设置边框颜色
  lv_obj_set_style_border_color(win, lv_color_hex(0x000000), 0);
  // 设置边框透明度
  lv_obj_set_style_border_opa(win, LV_OPA_COVER, 0);
  // 设置边框的宽度
  lv_obj_set_style_border_width(win, 10, 0);
  // 设置边框的弧度
  lv_obj_set_style_radius(win, 20, 0);
  // 设置边框的范围
  lv_obj_set_style_border_side(
      win, LV_BORDER_SIDE_INTERNAL | LV_BORDER_SIDE_FULL, 0);
  // 创建一个标签控件
  lv_obj_t* label = lv_label_create(win);
  // 设置标签位置
  lv_obj_set_align(label, LV_ALIGN_CENTER);
  // 设置标签的宽高
  lv_obj_set_size(label, 200, 50);
  // 设置标签的内容
  lv_label_set_text(label, "我叫聂文斌。");
  // 设置标签文本模式
  lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL_CIRCULAR);
  // lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL);
  // lv_label_set_long_mode(label, LV_LABEL_LONG_DOT);
  // lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
  // lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
  lv_obj_set_style_text_color(label, lv_color_hex(0x00ff00), 0);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_30, 0);
  lv_font_t* font = lv_freetype_font_create("../SIMKAI.TTF",
                                            LV_FREETYPE_FONT_RENDER_MODE_BITMAP,
                                            30, LV_FREETYPE_FONT_STYLE_NORMAL);
  if (!font) {
    LV_LOG_ERROR("freetype font create failed.");
    return;
  }
  lv_obj_set_style_text_font(label, font, 0);
}

int main(void) {
  lv_init();
  lv_linux_disp_init();

  init_scr_main();

  while (1) {
    lv_timer_handler();
    usleep(5000);
  }
  return 0;
}