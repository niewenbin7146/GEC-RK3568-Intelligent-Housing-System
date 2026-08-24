#ifndef _MAINSCR_H_
#define _MAINSCR_H_
#include "../lvgl/lvgl.h"
void init_scr_main();
extern lv_obj_t* scr_2048;
extern lv_obj_t* scr_album;
extern lv_obj_t* scr_main;
void to_main(lv_event_t* e);
void to_album(lv_event_t* e);
void to_2048(lv_event_t* e);
#endif