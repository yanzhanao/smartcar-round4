# -*- coding: utf-8 -*-
"""
gen_track.py —— 按参考地图坐标表生成赛道 PNG（黑线 = 18mm 电工胶布中心线）
坐标直接抄自《简单参考地图.png》第 2 页表格，单位 mm，原点在板左上角，y 向下。

输出两张图（放在本脚本同目录）：
  track_2000x1000.png   1 像素 = 1 毫米，2000x1000 像素，用于 1:1 打印核对
  track_200x100.png     1 像素 = 1 厘米，200x100 像素，用于模拟器 / 小尺寸查看
"""
import math
import os

from PIL import Image, ImageDraw

# ---------- 板子与线宽 ----------
BOARD_W, BOARD_H = 2000, 1000      # 毫米（2m x 1m）
TAPE_W = 18                        # 18mm 电工胶布


def arc(cx, cy, r, t0, t1, step=1.0):
    """返回圆弧上的点，参数 t 单位度，图像坐标（y 向下）。
    点 = (cx + r*cos t, cy + r*sin t)。
    沿 t 增大方向走还是减小方向走，由 t0<t1 或 t0>t1 决定。"""
    pts = []
    n = max(2, int(abs(t1 - t0) / step) + 1)
    for i in range(n + 1):
        t = math.radians(t0 + (t1 - t0) * i / n)
        pts.append((cx + r * math.cos(t), cy + r * math.sin(t)))
    return pts


def build_path():
    """返回整圈赛道中心线的折线点列表（从 P 点出发向东）。"""
    path = []

    def add(pts, skip_first=False):
        path.extend(pts[1:] if (skip_first and path) else pts)

    # 1) P(600,860) -> A 入口 (1180,860)，经过 Q(1100,860)
    add([(600, 860), (1180, 860)])
    # 2) A 弧：圆心(1180,680) r=180，t 90 -> 0
    add(arc(1180, 680, 180, 90, 0), skip_first=True)
    # 3) 直道 (1360,680) -> (1360,320)，穿过十字 X(1360,500)
    add([(1360, 680), (1360, 320)])
    # 4) B 弧：圆心(1540,320) r=180，t 180 -> 270
    add(arc(1540, 320, 180, 180, 270), skip_first=True)
    # 5) 直道 (1540,140) -> (1680,140)
    add([(1540, 140), (1680, 140)])
    # 6) C 弧：圆心(1680,320) r=180，t 270 -> 450（半圆）
    add(arc(1680, 320, 180, 270, 450), skip_first=True)
    # 7) 直道 (1680,500) -> (1100,500)，穿过十字 X(1360,500)
    add([(1680, 500), (1100, 500)])
    # 8) D 弧：圆心(1100,250) r=250，t 90 -> 163.74（出口 860,320，与 E 相切）
    add(arc(1100, 250, 250, 90, 163.7398), skip_first=True)
    # 9) E 弧：圆心(620,390) r=250，t 343.74 -> 270（入口 860,320，出口 620,140）
    add(arc(620, 390, 250, 343.7398, 270), skip_first=True)
    # 10) 直道 (620,140) -> (360,140)
    add([(620, 140), (360, 140)], skip_first=True)
    # 11) F 弧：圆心(360,360) r=220，t 270 -> 180
    add(arc(360, 360, 220, 270, 180), skip_first=True)
    # 12) 直道 (140,360) -> (140,640)
    add([(140, 360), (140, 640)], skip_first=True)
    # 13) G 弧：圆心(360,640) r=220，t 180 -> 90
    add(arc(360, 640, 220, 180, 90), skip_first=True)
    # 14) 直道 (360,860) -> 回到 P(600,860)
    add([(360, 860), (600, 860)], skip_first=True)

    return path


def draw(path, out_px_w, out_px_h, line_px, out_name):
    img = Image.new("L", (out_px_w, out_px_h), 255)   # 白底
    d = ImageDraw.Draw(img)
    sx = out_px_w / BOARD_W
    sy = out_px_h / BOARD_H
    px = [(x * sx, y * sy) for x, y in path]
    d.line(px, fill=0, width=line_px, joint="curve")
    here = os.path.dirname(os.path.abspath(__file__))
    out = os.path.join(here, out_name)
    img.save(out)
    print("已生成:", out, f"({out_px_w}x{out_px_h}, 线宽 {line_px}px)")


def main():
    path = build_path()
    # 总长（用来核对：大约 4.9 米）
    length = 0.0
    for (x1, y1), (x2, y2) in zip(path, path[1:]):
        length += math.hypot(x2 - x1, y2 - y1)
    print(f"赛道中心线总长约 {length / 1000:.2f} 米")

    # 1px = 1mm
    draw(path, BOARD_W, BOARD_H, TAPE_W, "track_2000x1000.png")
    # 1px = 1cm（线宽 18mm = 1.8px，取 2px）
    draw(path, BOARD_W // 10, BOARD_H // 10, 2, "track_200x100.png")


if __name__ == "__main__":
    main()
