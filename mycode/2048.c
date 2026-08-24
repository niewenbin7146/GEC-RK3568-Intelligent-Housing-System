#include "2048.h"

#include <stdio.h>
#include <stdlib.h>

#include "../lvgl/lvgl.h"
#include "mainscr.h"
#include "time.h"

static int game_grid[4][4] = {0};  // 数字

static lv_obj_t* tile_image[4][4];  // 图片控件数组

static int prev_grid[4][4] = {0};  // 用来检测数组是否变化

// 检查是否还能移动
static int can_move(void) {
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      if (game_grid[i][j] == 0) return 1;
      if (j < 3 && game_grid[i][j] == game_grid[i][j + 1]) return 1;
      if (i < 3 && game_grid[i][j] == game_grid[i + 1][j]) return 1;
    }
  return 0;
}

static void copy_grid(int arr1[4][4], int arr2[4][4]) {
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) arr1[i][j] = arr2[i][j];
}
static int cmp_grid(int prev[4][4], int cur[4][4]) {
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      if (cur[i][j] != prev[i][j]) return 0;
  return 1;
}

// 计算棋盘中0的个数
int get_aar_zero_count() {
  int count = 0;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      if (game_grid[i][j] == 0) count++;
    }
  return count;
}
// 产生随机数的函数
static void rand_num() {
  // 计算棋盘中0的个数
  int count = get_aar_zero_count();
  // 随机生成1-count之间的随机数k，k表示的生成2或4是第几个0的位置
  int k = rand() % count + 1;
  // 找k的位置
  int j = 0;
  int found = 0;
  while (found < k) {
    if (game_grid[j / 4][j % 4] == 0) found++;
    j++;
  }
  j--;
  // 放2（大概率）或4
  game_grid[j / 4][j % 4] = (rand() % 10 == 0) ? 4 : 2;
}
// 初始化2048游戏棋盘中数字的值
static void init_2048_game() {
  // 设置随机种子
  srand(time(NULL));
  // 把游戏棋盘中的数字全部变成0
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) game_grid[i][j] = 0;
  // 生成两个随机数
  rand_num();
  rand_num();
}
// 获取滑动方向
static int get_slide(lv_point_t start_point, lv_point_t end_point) {
  int x = end_point.x - start_point.x;
  int y = end_point.y - start_point.y;
  if (x == 0 && y == 0)
    return 0;
  else if (abs(x) > abs(y))  // 左和右
  {
    if (x > 0)  // 右
    {
      return 4;
    } else  // 左
    {
      return 3;
    }
  } else  // 上和下
  {
    if (y > 0)  // 下
    {
      return 2;
    } else  // 上
    {
      return 1;
    }
  }
}
// 去0
static void qul(int* arr[]) {
  int j = 0;
  for (int i = 0; i < 4; i++) {
    if (*arr[i] > 0) {
      if (i != j) {
        int temp = *arr[i];
        *arr[i] = *arr[j];
        *arr[j] = temp;
      }
      j++;
    }
  }
}
// 合并
static void hebing(int* arr[]) {
  qul(arr);
  for (int i = 0; i < 3; i++) {
    if (*arr[i] == *arr[i + 1]) {
      *arr[i] = *arr[i] + *arr[i + 1];
      *arr[i + 1] = 0;
    }
  }
  qul(arr);
}
// 执行滑动
static void do_slide(int direction) {
  copy_grid(prev_grid, game_grid);
  for (int i = 0; i < 4; i++) {
    int* arr[4];
    for (int j = 0; j < 4; j++) {
      switch (direction) {
        case 1:
          arr[j] = &game_grid[j][i];
          break;
        case 2:
          arr[j] = &game_grid[3 - j][i];
          break;
        case 3:
          arr[j] = &game_grid[i][j];
          break;
        case 4:
          arr[j] = &game_grid[i][3 - j];
          break;
      }
    }
    hebing(arr);
  }
  if (!cmp_grid(prev_grid, game_grid)) {
    rand_num();
    if (!can_move()) {
      printf("GAME OVER\n");
    }
  }
}
// 更新显示
void update_display() {
  // 更新控件图片源
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      char buf[50] = {0};
      int val = game_grid[i][j];
      sprintf(buf, "A:../pic/%d.bmp", val);
      lv_image_set_src(tile_image[i][j], buf);
    }
  }
}

// 事件处理
static void slide(lv_event_t* e) {
  // 获取触发事件码
  lv_event_code_t code = lv_event_get_code(e);
  // 获取坐标
  static lv_point_t start_point;
  static lv_point_t end_point;
  // 按下
  if (code == LV_EVENT_PRESSED) {
    lv_indev_get_point(lv_indev_active(), &start_point);
  }
  // 释放
  else if (code == LV_EVENT_RELEASED) {
    lv_indev_get_point(lv_indev_active(), &end_point);
    int direction = get_slide(start_point, end_point);
    if (direction != 0) {
      do_slide(direction);
      update_display();
    }
  }
}

void init_scr_2048() {
  // 创建活动屏幕
  // lv_obj_t* scr = lv_screen_active();
  scr_2048 = lv_obj_create(NULL);
  // 设置屏幕大小
  lv_obj_set_size(scr_2048, 1024, 600);
  // 设置屏幕背景色
  lv_obj_set_style_bg_color(scr_2048, lv_color_hex(0xf5f5f7), 0);
  // 创建主棋盘底板
  lv_obj_t* img_board_bg = lv_obj_create(scr_2048);
  // 设置大小(470*470)
  lv_obj_set_size(img_board_bg, 470, 470);
  // 设置位置
  lv_obj_set_align(img_board_bg, LV_ALIGN_CENTER);
  // 给img_board_bg设置内边距
  // lv_obj_set_style_pad_all(img_board_bg, 0, 0);

  // 创建左右两侧信息卡
  lv_obj_t* left_img_panel_card = lv_obj_create(scr_2048);
  lv_obj_t* right_img_panel_card = lv_obj_create(scr_2048);
  // 设置信息卡大小
  lv_obj_set_size(left_img_panel_card, 210, 470);
  lv_obj_set_size(right_img_panel_card, 210, 470);
  // 设置信息卡位置
  lv_obj_align(left_img_panel_card, LV_ALIGN_TOP_LEFT, 40, 65);
  lv_obj_align(right_img_panel_card, LV_ALIGN_TOP_LEFT, 774, 65);

  // 创建信息卡样式
  static lv_style_t style_img_panel_card;
  // 初始化样式
  lv_style_init(&style_img_panel_card);
  lv_style_set_radius(&style_img_panel_card, 18);
  lv_style_set_border_width(&style_img_panel_card, 1);
  lv_style_set_border_color(&style_img_panel_card, lv_color_hex(0xe8e8ed));
  lv_style_set_border_opa(&style_img_panel_card, LV_OPA_COVER);
  // 应用到卡片
  lv_obj_add_style(left_img_panel_card, &style_img_panel_card, 0);
  lv_obj_add_style(right_img_panel_card, &style_img_panel_card, 0);

  // 创建返回按钮
  lv_obj_t* btn_return = lv_btn_create(scr_2048);
  // 设置返回按钮大小
  lv_obj_set_size(btn_return, 120, 60);
  // 设置按钮位置
  lv_obj_set_align(btn_return, LV_ALIGN_TOP_RIGHT);
  // 为按钮创建标签
  lv_obj_t* lab = lv_label_create(btn_return);
  // 标签显示文字
  lv_label_set_text(lab, "return");
  // 为返回按钮添加事件
  lv_obj_add_event_cb(btn_return, to_main, LV_EVENT_CLICKED, NULL);
  // // 初始化棋盘的值
  // init_2048_game();
  // 在img_board_bg中创建4*4的图像控件
  // for (int i = 0; i < 4; i++) {
  //   for (int j = 0; j < 4; j++) {
  //     // 创建图片控件
  //     tile_image[i][j] = lv_image_create(img_board_bg);
  //     // 设置图片控件大小
  //     lv_obj_set_size(tile_image[i][j], 90, 90);
  //     // 设置图片控件位置
  //     lv_obj_align(tile_image[i][j], LV_ALIGN_TOP_LEFT, 8 + j * 98, 8 + i *
  //     98); lv_obj_clear_flag(tile_image[i][j], LV_OBJ_FLAG_CLICKABLE);
  //   }
  // }
  // lv_obj_clear_flag(img_board_bg, LV_OBJ_FLAG_CLICKABLE);
  // update_display();
  // // 为窗口对象添加事件
  // lv_obj_add_event_cb(scr_2048, slide, LV_EVENT_PRESSED, NULL);
  // lv_obj_add_event_cb(scr_2048, slide, LV_EVENT_RELEASED, NULL);
  lv_screen_load(scr_2048);
}