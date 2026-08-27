# GEC-RK3568 智能家居中控系统

基于 **LVGL v9** 的米家（Mi Home）风格智能家居控制面板，横屏 **1024×600**。
支持 **PC（SDL2）仿真调试** 与 **RK3568 / GEC6818 嵌入式板卡**交叉编译部署；中文字体通过 FreeType 运行时加载，界面图标已全部**内嵌为 C 数组**（运行时不依赖 `pic/` 文件系统）。

---

## 功能特性

- **首页**：随时间变化的问候语 + 实时时钟/日期 + 环境温湿度胶囊 + 房间卡片网格（3×2）。
- **房间详情**：点击房间卡片进入，头部显示在线设备数；设备卡片交互：
  - 灯光：亮度滑块
  - 空调：温度步进（±）与 **制冷 / 制热** 切换
  - 窗帘：开合度滑块
  - 其余设备：开关
  - 开启态图标自动切换为橙色，关闭态禁用滑块/按钮
- **场景**：预设场景（回家 / 离家 / 睡眠 / 观影 / 早安 / 阅读等）一键执行，实时刷新执行状态与头部计数。
- **统计**：温湿度折线图 + 能耗柱状图。
- **设置**：界面亮度滑块、自动亮度、息屏超时循环、通知开关。
- **主题**：状态栏月亮/太阳按钮一键切换 **深色 / 浅色** 双主题。
- **内嵌资源**：58 张图标（普通 + 橙色两个状态）转换为 `lv_image_dsc_t` C 数组，直接编译进二进制。

---

## 界面结构

```
状态栏（WiFi / 天气 / 时钟 / 主题切换）
└── 底部导航（lv_tabview，4 个页签）
    ├── 首页   sh_home.c       房间卡片 → 进入房间详情 sh_room.c
    ├── 场景   sh_scenes.c     预设场景一键执行
    ├── 统计   sh_stats.c      温湿度折线 + 能耗柱状
    └── 设置   sh_settings.c   亮度 / 超时 / 通知 / 深色模式
```

---

## 目录结构

```
├── main.c                  # 入口：驱动初始化 + 主循环
├── mouse_cursor_icon.c     # 鼠标光标（PC 端）
├── CMakeLists.txt          # CMake 构建脚本（含交叉编译配置）
├── lv_conf.h               # LVGL 配置（驱动 / 组件开关）
├── lvgl/                   # LVGL v9 源码
├── freetype-2.13.3/        # FreeType（中文字形渲染，已内置）
├── mycode/                 # 应用层代码
│   ├── smart_home_ui.c/.h  # 全局入口 + 状态栏 + 底部导航 + 字体加载
│   ├── sh_theme.c/.h       # 双主题调色板 + 复用构件（卡片/图标盒/标签）
│   ├── sh_home.c           # 首页（问候 + 房间卡片）
│   ├── sh_room.c           # 房间详情 + 设备卡片交互
│   ├── sh_scenes.c         # 场景页
│   ├── sh_stats.c          # 统计页（图表）
│   ├── sh_settings.c       # 设置页
│   ├── sh_screens.h        # 各屏构建函数声明 + 房间数据模型
│   └── sh_icons.c/.h       # 内嵌图标（由 tools/png_to_c.py 生成）
├── pic/                    # 图标源图 PNG（转换源，运行时不需要）
├── tools/png_to_c.py       # PNG → C 数组转换脚本
├── TTF/                    # 中文字体文件
└── bin/                    # 编译产物（main）
```

> 注：`mycode/` 下的 `2048`、`mainscr`、`photo_album` 为早期遗留示例，当前未在本系统中使用。

---

## 依赖

| 依赖 | 用途 | 说明 |
|---|---|---|
| Linux | 运行环境 | PC 为 x86_64，目标板为 aarch64 / arm |
| CMake ≥ 3.10 | 构建 | |
| SDL2 + SDL2_image | PC 仿真显示 | **仅 PC 端需要**，交叉编译时关闭 |
| FreeType 2.13.3 | 中文字形渲染 | 本仓库已内置 |
| 交叉编译器 | 嵌入式编译 | RK3568：`aarch64-linux-gnu-gcc`；GEC6818：`arm-linux-gcc` |
| Python 3 + Pillow | 重新生成图标 | 仅需要重新转换 `pic/*.png` 时 |

---

## PC 端编译运行（SDL2 仿真）

```bash
mkdir -p build && cd build
cmake ..
make -j$(nproc)
```

运行（注意：字体路径为 `../TTF/SIMKAI.TTF` 相对路径，从 `build/` 或 `bin/` 目录运行即可正确解析）：

```bash
# 方式一：在 build 目录
make run

# 方式二：手动运行（CWD 需使 ../TTF 指向项目 TTF 目录）
cd bin && ./main
```

> PC 端窗口分辨率可用环境变量覆盖：`LV_SDL_VIDEO_WIDTH` / `LV_SDL_VIDEO_HEIGHT`（默认 1024×600）。

---

## 交叉编译（RK3568 / GEC6818）

详见 `CMakeLists.txt` 顶部注释。核心三步：

1. **切换显示驱动**：在 `lv_conf.h` 中关闭 `LV_USE_SDL`，开启 `LV_USE_LINUX_FBDEV`（framebuffer，最稳）或 `LV_USE_LINUX_DRM`——二选一，勿同时开启。
2. **配置交叉编译器**：取消 `CMakeLists.txt` 中对应注释，并把路径改成实际安装路径：
   ```cmake
   # RK3568（aarch64）
   set(CMAKE_C_COMPILER /path/to/aarch64-linux-gnu-gcc)
   set(CMAKE_CXX_COMPILER /path/to/aarch64-linux-gnu-g++)
   ```
3. **去掉 SDL2**：注释 `CMakeLists.txt` 中 SDL2 相关 `find_package/find_library/target_link_libraries` 片段；若用 DRM 再放开 `FindLibDRM`。

然后照常 `cmake .. && make`，产物仍为 `bin/main`。

### 上板部署

- **触摸节点**：`main.c` 的 FBDEV 分支中 `/dev/input/event6` 需改为板上实际触摸节点（`cat /proc/bus/input/devices` 查看）。
- **中文字体**：把 `TTF/` 目录拷贝上板，且程序运行目录的 `../TTF/SIMKAI.TTF` 需能定位到字体文件；或将 `smart_home_ui.c` 中的字体路径改为绝对路径。
- **图标无需部署**：图标已内嵌，`pic/` 目录可不上板。

---

## 重新生成图标 C 数组

已内嵌的图标由脚本从 `pic/*.png` 生成，修改/新增图标后重新执行：

```bash
python tools/png_to_c.py
```

将重新生成 `mycode/sh_icons.c` 与 `mycode/sh_icons.h`（`LV_COLOR_FORMAT_ARGB8888`，BGRA 字节序，与 LVGL 描述符布局一致）。

---

## 注意事项

- **不要用顶层 `Makefile` 交叉编译**：它是 LVGL 老模板，未包含 `mycode/*.c`，会报 `smart_home_ui_init` 未定义。请统一使用 CMake。
- `build/`、`bin/` 已加入 `.gitignore`，编译产物不纳入版本控制。
- `main.c` 中的 `test01/02/03` 为早期调试代码，未被 `main()` 调用，可忽略或删除。