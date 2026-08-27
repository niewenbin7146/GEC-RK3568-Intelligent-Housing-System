#!/usr/bin/env python3
"""
png_to_c.py — 把 pic/*.png 转成 LVGL v9 的 C 数组（LV_COLOR_FORMAT_ARGB8888）。

输出：
  mycode/sh_icons.c  每个图一个 `_map[]` 字节数组 + `lv_image_dsc_t` 描述符
  mycode/sh_icons.h  `extern const lv_image_dsc_t sh_img_<name>;` 声明

ARGB8888 的内存字节序为 B,G,R,A（lv_color32_t 定义 + LVGLImage.py 的 0xAARRGGBB 打包一致）。
用法： python tools/png_to_c.py
"""
import os

try:
    from PIL import Image
except ImportError:
    raise SystemExit("需要 Pillow： pip install Pillow")

SRC = "pic"
OUT_C = "mycode/sh_icons.c"
OUT_H = "mycode/sh_icons.h"

BYTES_PER_LINE = 12


def ident(name):
    base = os.path.splitext(name)[0]
    return "".join(c if c.isalnum() else "_" for c in base)


def read_argb(png_path):
    """返回 (w, h, bytes) ，bytes 的每 4 字节为 B,G,R,A。"""
    im = Image.open(png_path).convert("RGBA")
    w, h = im.size
    rgba = im.tobytes()
    out = bytearray()
    for i in range(0, len(rgba), 4):
        r, g, b, a = rgba[i], rgba[i + 1], rgba[i + 2], rgba[i + 3]
        out += bytes((b, g, r, a))
    return w, h, bytes(out)


def fmt_hex(data):
    parts = [f"0x{b:02x}" for b in data]
    lines = []
    for i in range(0, len(parts), BYTES_PER_LINE):
        lines.append("    " + ", ".join(parts[i:i + BYTES_PER_LINE]) + ",")
    return "\n".join(lines)


def main():
    pngs = sorted(f for f in os.listdir(SRC) if f.lower().endswith(".png"))
    if not pngs:
        raise SystemExit(f"在 {SRC} 下没找到 PNG 文件")

    entries = []
    for f in pngs:
        w, h, data = read_argb(os.path.join(SRC, f))
        entries.append((ident(f), f, w, h, data))

    # 生成 .c
    c_parts = []
    c_parts.append(
        "/*\n"
        " * 本文件由 tools/png_to_c.py 自动生成，请勿手工编辑。\n"
        " * 颜色格式：LV_COLOR_FORMAT_ARGB8888（内存字节序 B,G,R,A）\n"
        " */\n"
        '#include "sh_icons.h"\n')
    h_parts = []
    h_parts.append(
        "/*\n"
        " * 由 tools/png_to_c.py 自动生成的图标声明。\n"
        " * 用法： lv_image_set_src(img, &sh_img_<name>);\n"
        " */\n"
        "#ifndef SH_ICONS_H\n"
        "#define SH_ICONS_H\n"
        '#include "lvgl.h"\n'
        "#ifdef __cplusplus\n"
        'extern "C" {\n'
        "#endif\n")

    for name, src, w, h, data in entries:
        c_parts.append(
            f"\n/* {src} , {w}x{h} */\n"
            f"static const uint8_t sh_img_{name}_map[] = {{\n"
            f"{fmt_hex(data)}\n"
            f"}};\n"
            f"const lv_image_dsc_t sh_img_{name} = {{\n"
            f"    .header.magic = LV_IMAGE_HEADER_MAGIC,\n"
            f"    .header.cf = LV_COLOR_FORMAT_ARGB8888,\n"
            f"    .header.w = {w},\n"
            f"    .header.h = {h},\n"
            f"    .header.stride = {w} * 4,\n"
            f"    .data_size = sizeof(sh_img_{name}_map),\n"
            f"    .data = sh_img_{name}_map,\n"
            f"}};\n")
        h_parts.append(f"extern const lv_image_dsc_t sh_img_{name};\n")

    h_parts.append("#ifdef __cplusplus\n}\n#endif\n#endif /* SH_ICONS_H */\n")

    os.makedirs(os.path.dirname(OUT_C), exist_ok=True)
    with open(OUT_C, "w", encoding="utf-8") as f:
        f.write("".join(c_parts))
    with open(OUT_H, "w", encoding="utf-8") as f:
        f.write("".join(h_parts))

    total = sum(len(e[4]) for e in entries)
    print(f"完成：{len(entries)} 张图 -> {OUT_C} / {OUT_H}")
    print(f"像素数据合计 {total} 字节，C 源文件 {os.path.getsize(OUT_C)} 字节")


if __name__ == "__main__":
    main()