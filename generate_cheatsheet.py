# -*- coding: utf-8 -*-
"""
ロボットに直接貼る「その場で作戦を決める」カンペ(スライド1枚)の生成スクリプト。

スライドサイズを 60mm x 70mm ちょうどにしてある。印刷は「実際のサイズ(100%)」で
A4 に出せば、そのまま 60mm x 70mm で出る(拡大縮小・用紙に合わせる、は OFF)。

md3_program.ino の操作・モード・DIP を変えたら、generate_presentation.py と一緒にこの
スクリプトの内容も直して再実行する。UPDATED の日付も更新すること。

実行: python generate_cheatsheet.py  ->  robot_sumo_cheatsheet.pptx
"""

import os

from pptx import Presentation
from pptx.util import Mm, Pt
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR

OUTPUT_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "robot_sumo_cheatsheet.pptx")
UPDATED = "2026-12-19"
FONT = "Yu Gothic UI"
W, H = 60.0, 70.0   # mm

DARK = RGBColor(0x1F, 0x29, 0x37)
WHITE = RGBColor(0xFF, 0xFF, 0xFF)
BLACK = RGBColor(0x11, 0x18, 0x27)
GRAY = RGBColor(0xE5, 0xE7, 0xEB)
LEFT_BG = RGBColor(0xDB, 0xEA, 0xFE)
RIGHT_BG = RGBColor(0xFE, 0xE2, 0xE2)
MID_BG = RGBColor(0xFE, 0xF3, 0xC7)
SW_COLORS = [
    RGBColor(0xEF, 0x44, 0x44), RGBColor(0xF5, 0x9E, 0x0B), RGBColor(0xCA, 0x8A, 0x04),
    RGBColor(0x16, 0xA3, 0x4A), RGBColor(0x06, 0xB6, 0xD4), RGBColor(0x6D, 0x28, 0xD9),
]


def cell(slide, x, y, w, h, text, size=5, fill=None, color=BLACK, bold=False,
         align=PP_ALIGN.CENTER, line=None):
    """四角いセル。text は文字列、または [(文字列, サイズ, 太字)] の段落リスト。"""
    shp = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, Mm(x), Mm(y), Mm(w), Mm(h))
    if fill is None:
        shp.fill.background()
    else:
        shp.fill.solid()
        shp.fill.fore_color.rgb = fill
    if line is None:
        shp.line.fill.background()
    else:
        shp.line.color.rgb = line
        shp.line.width = Pt(0.25)
    shp.shadow.inherit = False
    tf = shp.text_frame
    tf.margin_left = tf.margin_right = Mm(0.3)
    tf.margin_top = tf.margin_bottom = 0
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.MIDDLE
    paras = text if isinstance(text, list) else [(text, size, bold)]
    for i, (t, s, b) in enumerate(paras):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = align
        p.line_spacing = 0.9
        r = p.add_run()
        r.text = t
        r.font.size = Pt(s)
        r.font.bold = b
        r.font.name = FONT
        r.font.color.rgb = color
    return shp


def build():
    prs = Presentation()
    prs.slide_width = Mm(W)
    prs.slide_height = Mm(H)
    slide = prs.slides.add_slide(prs.slide_layouts[6])

    m = 1.5                      # 外側の余白
    iw = W - 2 * m               # 内側の幅
    y = m

    # ---- タイトル ----
    cell(slide, m, y, iw, 4.2, "MD3 作戦カンペ  (%s)" % UPDATED, size=6.5, fill=DARK, color=WHITE, bold=True)
    y += 4.2 + 0.8

    # ---- 1. 敵種別 (SW1〜6 を700ms長押し) ----
    cell(slide, m, y, iw, 3, "① 敵種別  SW長押し700ms", size=5.5, bold=True, align=PP_ALIGN.LEFT)
    y += 3
    names = [("SW1", "通常"), ("SW2", "三枚刃"), ("SW3", "高速"), ("SW4", "旗"), ("SW5", "重量"), ("SW6", "鏡面")]
    cw = iw / 6.0
    for i, (sw, nm) in enumerate(names):
        cell(slide, m + cw * i, y, cw - 0.4, 7.0,
             [(sw, 4.5, False), (nm, 6, True)], fill=SW_COLORS[i], color=WHITE)
    y += 7.0 + 0.8

    # ---- 2. 初動 (同じSWの短押し回数で0〜9) ----
    cell(slide, m, y, iw, 3, "② 初動  短押し回数→長押しで確定", size=5.5, bold=True, align=PP_ALIGN.LEFT)
    y += 3
    lab = iw / 5.0
    row_h = 6.5
    grid = [
        [("0", "待機", MID_BG), ("1", "左\nバック", LEFT_BG), ("2", "左\n突撃", LEFT_BG), ("3", "左\nV", LEFT_BG), ("4", "左\nU字", LEFT_BG)],
        [("9", "乱舞\nRush", MID_BG), ("5", "右\nバック", RIGHT_BG), ("6", "右\n突撃", RIGHT_BG), ("7", "右\nV", RIGHT_BG), ("8", "右\nU字", RIGHT_BG)],
    ]
    for r, row in enumerate(grid):
        for c, (no, nm, bg) in enumerate(row):
            cell(slide, m + lab * c, y + (row_h + 0.4) * r, lab - 0.4, row_h,
                 [(no, 7.5, True)] + [(t, 4.5, False) for t in nm.split("\n")], fill=bg)
    y += (row_h + 0.4) * 2 + 0.2
    cell(slide, m, y, iw, 6.4,
         [("共通でよく使う: 4/8=U字(横から)  9=Rush  0=その場待ち", 4.3, False),
          ("1/5=向いて後退 2/6=向いて前進 3/7=V字 旗:1/5迎撃3/7かわし", 4.3, False),
          ("SW1+SW6同時押し=敵種別の選択へ戻る", 4.3, True)],
         align=PP_ALIGN.LEFT)
    y += 6.4 + 0.5

    # ---- 3. DIP ----
    cell(slide, m, y, iw, 3, "③ DIP 番号=本体の印字(再投入で反映)", size=5.5, bold=True, align=PP_ALIGN.LEFT)
    y += 3
    pw = 4.6                              # PB列の幅
    mw = iw - pw * 3                      # モード名の幅
    rows = [
        ("000", "通常の自律 (試合用)"),
        ("001", "自律・白線センサー無効"),
        ("100", "センサーテスト(モーター停止)"),
        ("101", "診断: yoiboshi→PB0で1回動作"),
        ("010", "自ラジ(今は通常ラジコンと同じ)"),
        ("110", "通常ラジコン(対物OFF)"),
        ("011", "対物センサーなしの自律"),
        ("111", "予備=センサーテスト"),
    ]
    rh = 2.3
    hh = 3.4                              # 見出しの高さ(本体の番号とPBの2段)
    # 見出し: 列はスイッチ本体の並び(本体1=PB5, 本体2=PB4, 本体3=PB3)。rows の bits は PB3,PB4,PB5 の順
    for i, (no, pb) in enumerate([("1", "PB5"), ("2", "PB4"), ("3", "PB3")]):
        cell(slide, m + pw * i, y, pw, hh, [(no, 4.5, True), (pb, 3.3, False)], fill=DARK, color=WHITE)
    cell(slide, m + pw * 3, y, mw, hh, "モード", size=4.5, fill=DARK, color=WHITE, bold=True)
    y += hh
    for k, (bits, nm) in enumerate(rows):
        bg = GRAY if k % 2 == 0 else None
        for i, b in enumerate(bits[::-1]):
            on = (b == "1")
            cell(slide, m + pw * i, y, pw, rh, "ON" if on else "−", size=4.5,
                 fill=bg, color=(RGBColor(0xDC, 0x26, 0x26) if on else BLACK), bold=on)
        cell(slide, m + pw * 3, y, mw, rh, nm, size=4.3, fill=bg, align=PP_ALIGN.LEFT, bold=(k == 0))
        y += rh
    y += 0.3
    cell(slide, m, y, iw, 2.6, "本体4(PB2)=ON: 白線の論理を反転(どのモードとも併用可)", size=4.3,
         fill=MID_BG, align=PP_ALIGN.LEFT)
    y += 2.6

    assert y <= H - 0.5, "はみ出し: y=%.1fmm (高さ %.0fmm)" % (y, H)
    print("内容の下端: %.1f mm / %.0f mm" % (y, H))
    prs.save(OUTPUT_PATH)
    print("生成完了:", OUTPUT_PATH)


if __name__ == "__main__":
    build()
