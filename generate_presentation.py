# -*- coding: utf-8 -*-
"""
ロボット相撲AIファームウェア (md3_program/md3_program.ino) 解説資料の生成スクリプト。

md3_program.ino を変更したら、このスクリプトの build() を同じ内容に直して再実行し、
robot_sumo_program_manual.pptx を作り直す(UPDATED の日付も更新する)。

事前準備: pip install python-pptx
実行方法: python generate_presentation.py
  -> 同じフォルダに robot_sumo_program_manual.pptx を生成する。
再実行しても毎回ゼロから作り直すので、内容を直したい場合はこのスクリプト自体を編集してから
再実行すればよい(既存の.pptxを手動で直接編集する必要はない)。
"""

import os
import sys
import zipfile

from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE, MSO_CONNECTOR
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.oxml.ns import qn

# ----------------------------------------------------------------------------
# 基本設定
# ----------------------------------------------------------------------------

OUTPUT_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "robot_sumo_program_manual.pptx")
SLIDE_W_IN = 13.333
SLIDE_H_IN = 7.5
JP_FONT = "Yu Gothic UI"

PALETTE = {
    "header_bg": RGBColor(0x1F, 0x29, 0x37),
    "header_text": RGBColor(0xFF, 0xFF, 0xFF),
    "header_sub": RGBColor(0xD1, 0xD5, 0xDB),
    "bg_light": RGBColor(0xF3, 0xF4, 0xF6),
    "bg_white": RGBColor(0xFF, 0xFF, 0xFF),
    "text_dark": RGBColor(0x11, 0x18, 0x27),
    "line_gray": RGBColor(0x59, 0x59, 0x59),
    "state_blue": RGBColor(0x25, 0x63, 0xEB),
    "state_blue_bg": RGBColor(0xDB, 0xEA, 0xFE),
    "state_green": RGBColor(0x16, 0xA3, 0x4A),
    "state_green_bg": RGBColor(0xD1, 0xFA, 0xE5),
    "state_red": RGBColor(0xDC, 0x26, 0x26),
    "state_red_bg": RGBColor(0xFE, 0xE2, 0xE2),
    "warn_orange": RGBColor(0xF5, 0x9E, 0x0B),
    "warn_orange_bg": RGBColor(0xFE, 0xF3, 0xC7),
    "sensor_purple": RGBColor(0x7C, 0x3A, 0xED),
    "sensor_purple_bg": RGBColor(0xEC, 0xE4, 0xFD),
    "sw": [
        RGBColor(0xEF, 0x44, 0x44),
        RGBColor(0xF5, 0x9E, 0x0B),
        RGBColor(0xCA, 0x8A, 0x04),
        RGBColor(0x16, 0xA3, 0x4A),
        RGBColor(0x06, 0xB6, 0xD4),
        RGBColor(0x6D, 0x28, 0xD9),
    ],
}

SLIDE_TITLES_FOR_INDEX = []  # (filled while building, used only for verification)


def set_jp_font(run, size=14, bold=False, color=None, name=JP_FONT, italic=False):
    if color is None:
        color = PALETTE["text_dark"]
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.italic = italic
    run.font.name = name
    run.font.color.rgb = color
    rPr = run._r.get_or_add_rPr()
    ea = rPr.find(qn('a:ea'))
    if ea is None:
        ea = rPr.makeelement(qn('a:ea'), {})
        rPr.append(ea)
    ea.set('typeface', name)


def add_slide(prs, title, subtitle=None, slide_no=None, total=None):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    bg = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, 0, 0, prs.slide_width, prs.slide_height)
    bg.fill.solid()
    bg.fill.fore_color.rgb = PALETTE["bg_white"]
    bg.line.fill.background()
    bg.shadow.inherit = False
    add_title_header(slide, title, subtitle, slide_no, total)
    SLIDE_TITLES_FOR_INDEX.append(title)
    return slide


def add_title_header(slide, title, subtitle=None, slide_no=None, total=None):
    band = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, Inches(0), Inches(0), Inches(SLIDE_W_IN), Inches(1.05))
    band.fill.solid()
    band.fill.fore_color.rgb = PALETTE["header_bg"]
    band.line.fill.background()
    band.shadow.inherit = False
    tf = band.text_frame
    tf.word_wrap = True
    tf.margin_left = Inches(0.4)
    tf.margin_top = Inches(0.08)
    tf.margin_bottom = Inches(0.02)
    p = tf.paragraphs[0]
    r = p.add_run()
    r.text = title
    set_jp_font(r, size=25, bold=True, color=PALETTE["header_text"])
    if subtitle:
        p2 = tf.add_paragraph()
        r2 = p2.add_run()
        r2.text = subtitle
        set_jp_font(r2, size=12, color=PALETTE["header_sub"])
    if slide_no:
        foot = slide.shapes.add_textbox(Inches(SLIDE_W_IN - 1.0), Inches(SLIDE_H_IN - 0.4), Inches(0.9), Inches(0.3))
        fp = foot.text_frame.paragraphs[0]
        fp.alignment = PP_ALIGN.RIGHT
        fr = fp.add_run()
        fr.text = "%d / %d" % (slide_no, total)
        set_jp_font(fr, size=10, color=PALETTE["line_gray"])
    return band


def add_box(slide, x, y, w, h, text, fill=None, text_color=None, font_size=13,
            bold=False, shape=MSO_SHAPE.ROUNDED_RECTANGLE, line_color=None, align=PP_ALIGN.CENTER,
            line_width_pt=1.25):
    if fill is None:
        fill = PALETTE["bg_light"]
    if text_color is None:
        text_color = PALETTE["text_dark"]
    sp = slide.shapes.add_shape(shape, Inches(x), Inches(y), Inches(w), Inches(h))
    sp.fill.solid()
    sp.fill.fore_color.rgb = fill
    sp.shadow.inherit = False
    if line_color:
        sp.line.color.rgb = line_color
        sp.line.width = Pt(line_width_pt)
    else:
        sp.line.fill.background()
    tf = sp.text_frame
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.MIDDLE
    tf.margin_left = Inches(0.06)
    tf.margin_right = Inches(0.06)
    tf.margin_top = Inches(0.03)
    tf.margin_bottom = Inches(0.03)
    lines = text.split("\n")
    for i, line in enumerate(lines):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = align
        r = p.add_run()
        r.text = line
        size = font_size if i == 0 else max(font_size - 2, 9)
        b = bold if i == 0 else False
        set_jp_font(r, size=size, bold=b, color=text_color)
    return sp


def add_arrow(slide, x1, y1, x2, y2, color=None, width_pt=1.75, arrow="triangle", both=False, dashed=False):
    if color is None:
        color = PALETTE["line_gray"]
    conn = slide.shapes.add_connector(MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1), Inches(x2), Inches(y2))
    conn.line.color.rgb = color
    conn.line.width = Pt(width_pt)
    if dashed:
        ln_el = conn.line._get_or_add_ln()
        dash = ln_el.makeelement(qn('a:prstDash'), {'val': 'dash'})
        ln_el.append(dash)
    ln = conn.line._get_or_add_ln()
    tail = ln.makeelement(qn('a:tailEnd'), {'type': arrow, 'w': 'med', 'len': 'med'})
    ln.append(tail)
    if both:
        head = ln.makeelement(qn('a:headEnd'), {'type': arrow, 'w': 'med', 'len': 'med'})
        ln.append(head)
    return conn


def add_block_arrow(slide, x, y, w, h, direction="down", color=None):
    if color is None:
        color = PALETTE["line_gray"]
    shape_type = {
        "down": MSO_SHAPE.DOWN_ARROW,
        "right": MSO_SHAPE.RIGHT_ARROW,
        "up": MSO_SHAPE.UP_ARROW,
        "left": MSO_SHAPE.LEFT_ARROW,
    }[direction]
    sp = slide.shapes.add_shape(shape_type, Inches(x), Inches(y), Inches(w), Inches(h))
    sp.fill.solid()
    sp.fill.fore_color.rgb = color
    sp.line.fill.background()
    sp.shadow.inherit = False
    return sp


def add_label(slide, x, y, w, h, text, size=11, color=None, align=PP_ALIGN.CENTER, bold=False, italic=False):
    if color is None:
        color = PALETTE["line_gray"]
    tb = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = tb.text_frame
    tf.word_wrap = True
    lines = text.split("\n")
    for i, line in enumerate(lines):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = align
        r = p.add_run()
        r.text = line
        set_jp_font(r, size=size, color=color, bold=bold, italic=italic)
    return tb


def add_table(slide, x, y, w, h, rows, header=True, col_widths=None, font_size=12):
    n_rows = len(rows)
    n_cols = len(rows[0])
    gtable = slide.shapes.add_table(n_rows, n_cols, Inches(x), Inches(y), Inches(w), Inches(h))
    table = gtable.table
    if col_widths:
        total = sum(col_widths)
        for c, cw in enumerate(col_widths):
            table.columns[c].width = Inches(w * cw / total)
    for r, row in enumerate(rows):
        for c, val in enumerate(row):
            cell = table.cell(r, c)
            cell.text = ""
            tf = cell.text_frame
            tf.word_wrap = True
            p = tf.paragraphs[0]
            run = p.add_run()
            run.text = str(val)
            is_header = header and r == 0
            set_jp_font(run, size=font_size, bold=is_header,
                        color=PALETTE["header_text"] if is_header else PALETTE["text_dark"])
            cell.vertical_anchor = MSO_ANCHOR.MIDDLE
            cell.margin_left = Inches(0.08)
            cell.margin_right = Inches(0.08)
            cell.fill.solid()
            if is_header:
                cell.fill.fore_color.rgb = PALETTE["header_bg"]
            elif r % 2 == 0:
                cell.fill.fore_color.rgb = PALETTE["bg_light"]
            else:
                cell.fill.fore_color.rgb = PALETTE["bg_white"]
    return table


def add_note_box(slide, x, y, w, h, text, kind="warn"):
    colors = {
        "warn": (PALETTE["warn_orange_bg"], PALETTE["warn_orange"]),
        "info": (PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        "ok": (PALETTE["state_green_bg"], PALETTE["state_green"]),
        "danger": (PALETTE["state_red_bg"], PALETTE["state_red"]),
    }
    fill, line = colors[kind]
    return add_box(slide, x, y, w, h, text, fill=fill, text_color=PALETTE["text_dark"],
                    font_size=13, bold=False, line_color=line, line_width_pt=1.5, align=PP_ALIGN.LEFT)


# ----------------------------------------------------------------------------
# スライド構築
# ----------------------------------------------------------------------------

SOURCE_FILE = "md3_program/md3_program.ino"
SOURCE_VERSION = "Atmega64_MD3 program Ver.1.1"
UPDATED = "2026-12-19"

TOTAL_SLIDES = 33


def build(prs):
    n = [0]

    def next_no():
        n[0] += 1
        return n[0]

    def bullets(slide, items, x=0.7, y=1.3, w=11.9, h=0.5, step=0.56, size=12.5):
        for s in items:
            add_box(slide, x, y, w, h, s, fill=PALETTE["bg_light"], font_size=size, align=PP_ALIGN.LEFT)
            y += step
        return y

    # 1. タイトル
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    bg = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, 0, 0, prs.slide_width, prs.slide_height)
    bg.fill.solid(); bg.fill.fore_color.rgb = PALETTE["header_bg"]; bg.line.fill.background(); bg.shadow.inherit = False
    add_box(slide, 1.0, 2.4, 11.33, 1.3, "ロボット相撲AI ファームウェア解説",
            fill=PALETTE["header_bg"], text_color=PALETTE["header_text"], font_size=40, bold=True,
            shape=MSO_SHAPE.RECTANGLE, align=PP_ALIGN.CENTER)
    add_label(slide, 1.0, 3.7, 11.33, 0.5, "プログラムの動作と各ボタンの操作方法",
              size=20, color=PALETTE["header_sub"], align=PP_ALIGN.CENTER)
    add_label(slide, 1.0, 4.4, 11.33, 0.4,
              "%s  (%s)" % (SOURCE_FILE, SOURCE_VERSION),
              size=13, color=PALETTE["header_sub"], align=PP_ALIGN.CENTER)
    add_label(slide, 1.0, 4.85, 11.33, 0.4, "最終更新: %s(プログラムの変更に合わせて随時更新)" % UPDATED,
              size=12, color=PALETTE["header_sub"], align=PP_ALIGN.CENTER)
    add_label(slide, 1.0, 6.6, 11.33, 0.4, "資料作成: Claude Code", size=11,
              color=PALETTE["header_sub"], align=PP_ALIGN.CENTER)
    SLIDE_TITLES_FOR_INDEX.append("タイトル")
    next_no()

    # 2. アジェンダ
    slide = add_slide(prs, "本資料の構成", "この資料で説明する内容の全体像", next_no(), TOTAL_SLIDES)
    agenda = [
        "1. ロボット概要とハードウェア構成",
        "2. 状態遷移・起動シーケンス・安全動作フロー",
        "3. LED表示・メインループ・スタートボタン(PB0)",
        "4. タクトスイッチ操作(敵種別 → 初期動作 0〜9)・基本動作の関数と旋回表・Rush・旗の戦略番号",
        "5. DIPスイッチと8つの動作モード(テストモード・ラジコン含む)",
        "6. 敵種別ごとの戦術・白線回避・Retry・バッテリー設定",
        "7. タイミング定数一覧・現状の制限事項",
    ]
    y = 1.5
    for item in agenda:
        add_box(slide, 1.2, y, 10.9, 0.68, item, fill=PALETTE["bg_light"], font_size=17,
                align=PP_ALIGN.LEFT, bold=False)
        y += 0.8

    # 3. ロボット概要
    slide = add_slide(prs, "ロボット概要", "本体はどんなロボットか", next_no(), TOTAL_SLIDES)
    cx, cy = 6.2, 4.0
    add_box(slide, cx - 1.3, cy - 0.6, 2.6, 1.2, "ロボット本体\n(ATmega64 / 16MHz)", fill=PALETTE["state_blue_bg"],
            line_color=PALETTE["state_blue"], font_size=15, bold=True)
    spokes = [
        (2.0, 1.5, "2輪差動駆動\n(左右モーター独立)"),
        (9.6, 1.5, "自律 / ラジコン / テスト\n(DIPで8モード)"),
        (2.0, 5.6, "6種類の敵タイプ別に\n戦術を切り替える"),
        (9.6, 5.6, "安全審判システムと\nUART(115200bps)で連携"),
    ]
    for sx, sy, text in spokes:
        add_box(slide, sx, sy, 3.0, 1.1, text, fill=PALETTE["bg_light"], font_size=13)
        add_arrow(slide, cx, cy, sx + 1.5, sy + 0.55, color=PALETTE["line_gray"], width_pt=1.5)

    # 4. ハードウェア構成マップ
    slide = add_slide(prs, "ハードウェア構成マップ", "マイコンにつながる部品の全体像", next_no(), TOTAL_SLIDES)
    cx, cy = 6.5, 4.0
    add_box(slide, cx - 1.1, cy - 0.5, 2.2, 1.0, "ATmega64", fill=PALETTE["header_bg"],
            text_color=PALETTE["header_text"], font_size=16, bold=True)
    hw = [
        (0.5, 1.35, 2.6, 0.85, "タクトスイッチ SW1〜6\n+ LED1〜6", PALETTE["bg_light"], PALETTE["sw"][0]),
        (3.6, 1.35, 2.4, 0.85, "スタートボタン\nPB0", PALETTE["state_green_bg"], PALETTE["state_green"]),
        (9.0, 1.35, 2.6, 0.85, "DIPスイッチ PB2〜PB5\n(起動時のみ読込)", PALETTE["warn_orange_bg"], PALETTE["warn_orange"]),
        (0.5, 3.4, 2.6, 0.85, "敵検知センサー 3個\nOS1 / OS5 / OS8", PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
        (0.5, 5.45, 2.6, 0.85, "白線センサー 前2個\nFRS / FLS", PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
        (9.0, 3.4, 2.7, 0.85, "モーター (左A/右B)\nTimer3 PWM 20kHz", PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        (9.0, 5.45, 2.7, 0.85, "RGB LED / 7セグ(74HC595)\n/ ブザー / UART", PALETTE["bg_light"], PALETTE["line_gray"]),
        (3.6, 6.15, 2.6, 0.85, "RC受信機 CH_A/CH_B\n(PE6/PE7・ラジコン時)", PALETTE["bg_light"], PALETTE["line_gray"]),
    ]
    for x, y, w, h, text, fill, line in hw:
        add_box(slide, x, y, w, h, text, fill=fill, line_color=line, font_size=12)
        add_arrow(slide, cx, cy, x + w / 2, y + h / 2, color=PALETTE["line_gray"], width_pt=1.25)

    # 5. 敵検知センサーの配置
    slide = add_slide(prs, "敵検知センサーの配置", "つないでいるのは 左90°・正面・右90° の3個だけ", next_no(), TOTAL_SLIDES)
    cx, cy = 6.667, 6.6
    labels = ["OS1\n左90°", "OS5\n正面", "OS8\n右90°"]
    import math
    angles = [180, 90, 0]
    radius = 3.2
    add_box(slide, cx - 0.55, cy - 0.35, 1.1, 0.7, "ロボット\n前方", fill=PALETTE["header_bg"],
            text_color=PALETTE["header_text"], font_size=11, bold=True)
    for i in range(len(labels)):
        ang = math.radians(angles[i])
        px = cx + radius * math.cos(ang)
        py = cy - radius * math.sin(ang)
        add_arrow(slide, cx, cy, px, py, color=PALETTE["sensor_purple"], width_pt=1.0, arrow="none")
        add_box(slide, px - 0.55, py - 0.35, 1.1, 0.7, labels[i], fill=PALETTE["sensor_purple_bg"],
                line_color=PALETTE["sensor_purple"], font_size=10)
    add_label(slide, 0.4, 1.25, 3.4, 1.9,
              "つなぐピン:\nOS1 左90° = PF0\nOS5 正面 = PF4(レーザーToF)\nOS8 右90° = PF7\n左右60°/30°・正面左は外した\n(PF1/2/3/5/6・PA0/PA1は未使用)",
              size=11, align=PP_ALIGN.LEFT)
    add_label(slide, 9.6, 1.25, 3.5, 1.9,
              "判定は意味付きマスク SM_*:\nSM_FRONT = OS5\nSM_LEFT = OS1 / SM_RIGHT = OS8\nSM_SIDE = OS1+OS8\n正面は1個なので押しは直進",
              size=11, align=PP_ALIGN.LEFT)

    # 6. 操作パネル配置図
    slide = add_slide(prs, "操作パネル配置図", "本体上のボタン・スイッチ配置のイメージ", next_no(), TOTAL_SLIDES)
    for i in range(6):
        x = 0.7 + i * 2.0
        add_box(slide, x, 1.5, 1.5, 0.85, "SW%d" % (i + 1), fill=PALETTE["sw"][i],
                text_color=PALETTE["header_text"], font_size=16, bold=True)
        add_arrow(slide, x + 0.75, 2.35, x + 0.75, 2.75, arrow="triangle", width_pt=1.25)
        add_box(slide, x, 2.8, 1.5, 0.6, "LED%d" % (i + 1), fill=PALETTE["bg_light"], font_size=12)
    add_box(slide, 1.0, 4.0, 3.0, 0.9, "スタートボタン\nPB0", fill=PALETTE["state_green_bg"],
            line_color=PALETTE["state_green"], font_size=14, bold=True)
    add_box(slide, 4.6, 4.0, 3.6, 0.9, "DIPスイッチ\nPB2 PB3 PB4 PB5", fill=PALETTE["warn_orange_bg"],
            line_color=PALETTE["warn_orange"], font_size=13, bold=True)
    add_box(slide, 8.8, 4.0, 3.6, 0.9, "7セグ表示 / RGB LED\n(状態表示)", fill=PALETTE["bg_light"], font_size=13)
    add_label(slide, 0.7, 5.3, 11.9, 0.9,
              "SW1〜6は「長押しで敵種別を選ぶ」→「同じSWの短押し回数で初期動作0〜9を選び、長押しで確定」の2段階(詳細は後述)。",
              size=13, italic=True, align=PP_ALIGN.LEFT)

    # 7. 全体ステートマシン
    slide = add_slide(prs, "全体ステートマシン", "プログラムが遷移する5つの状態(+テスト用2状態)", next_no(), TOTAL_SLIDES)
    states = ["敵種別選択\nSYS_SELECT_ENEMY", "初期動作選択\nSYS_SELECT_ACTION",
              "安全確認待ち\nSYS_WAIT_SAFETY", "スタート待機\nSYS_READY", "実行中\nSYS_RUN"]
    colors = [PALETTE["bg_light"], PALETTE["bg_light"], PALETTE["warn_orange_bg"],
              PALETTE["state_green_bg"], PALETTE["state_blue_bg"]]
    lines = [None, None, PALETTE["warn_orange"], PALETTE["state_green"], PALETTE["state_blue"]]
    x = 0.5
    w = 2.2
    yb = 2.3
    for i, s in enumerate(states):
        add_box(slide, x, yb, w, 1.1, s, fill=colors[i], line_color=lines[i], font_size=12, bold=True)
        if i < len(states) - 1:
            add_block_arrow(slide, x + w + 0.02, yb + 0.35, 0.36, 0.4, direction="right")
        x += w + 0.38
    add_box(slide, 3.6, 4.2, 3.0, 0.85, "emergency_stop()", fill=PALETTE["state_red_bg"],
            line_color=PALETTE["state_red"], font_size=13, bold=True)
    add_arrow(slide, 4.9, 4.2, 1.6, 3.45, color=PALETTE["state_red"], width_pt=1.5, dashed=True)
    add_label(slide, 0.5, 5.1, 4.0, 0.5, "戻り先: 自律 → 敵種別選択", size=11, align=PP_ALIGN.LEFT)
    add_arrow(slide, 6.2, 4.2, 6.5, 3.45, color=PALETTE["state_red"], width_pt=1.5, dashed=True)
    add_label(slide, 4.5, 5.1, 5.0, 0.5, "戻り先: ラジコン → 安全確認待ち(選択不要のため)", size=11, align=PP_ALIGN.LEFT)
    add_box(slide, 9.3, 4.2, 3.5, 0.85, "SYS_TEST_SENSOR / SYS_TEST_MS\n(DIPでテストモード時のみ)",
            fill=PALETTE["sensor_purple_bg"], line_color=PALETTE["sensor_purple"], font_size=11)
    add_note_box(slide, 0.5, 5.9, 12.3, 0.85,
                 "emergency_stop() は「stop」受信 または RUN中にPB0がLOWになったときに実行される。",
                 kind="danger")

    # 8. 起動シーケンス
    slide = add_slide(prs, "起動シーケンス (setup())", "電源を入れてから最初の状態に入るまで", next_no(), TOTAL_SLIDES)
    steps = [
        "JTAG無効化 / I/Oピン設定",
        "DIPスイッチを読込む (起動時に1回だけ・PB2〜PB5)",
        "UART・PWM・白線割込み・RC受信機を初期化",
        "7セグ消灯、RGB自己診断 (赤250ms→青250ms→消灯)→LED1〜6を120msずつ順に点灯",
        "DIPで決まったモードへ分岐 → 起動音(G5→A5→B5) → センサー初期化",
    ]
    y = 1.35
    for s in steps:
        add_box(slide, 1.0, y, 11.3, 0.58, s, fill=PALETTE["bg_light"], font_size=13, align=PP_ALIGN.LEFT)
        y += 0.68
    y += 0.15
    branches = [
        (0.6, "自律モード\nSYS_SELECT_ENEMYへ\n(7セグ消灯)", PALETTE["state_green_bg"], PALETTE["state_green"]),
        (3.75, "ラジコン系\nSYS_WAIT_SAFETYへ直行\n7セグに「4」", PALETTE["warn_orange_bg"], PALETTE["warn_orange"]),
        (6.9, "センサーテスト\nSYS_TEST_SENSOR\n7セグ中央の横棒", PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
        (10.05, "diagnostics\nSYS_TEST_MS\n7セグ上下の横棒", PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
    ]
    for bx, text, fill, line in branches:
        add_box(slide, bx, y, 2.85, 1.15, text, fill=fill, line_color=line, font_size=12)
    add_label(slide, 0.6, y + 1.25, 12.3, 0.5,
              "テストモードは「stop受信と同じ状態」から始まるので、モーター指令はすべて無視される。",
              size=12, align=PP_ALIGN.LEFT)

    # 9. 安全動作フロー
    slide = add_slide(prs, "安全動作フロー(公式手順)", "ソースコード先頭のコメントに明記された正式な安全手順", next_no(), TOTAL_SLIDES)
    steps = [
        ("①", "タクトスイッチで敵種別 → 初期動作(0〜9)を選択して確定", PALETTE["bg_light"], None),
        ("②", "「yoiboshi」受信で安全解除", PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("③", "PB0(スタートボタン)がHIGHになるのを待つ", PALETTE["state_green_bg"], PALETTE["state_green"]),
        ("④", "動作開始 (SYS_RUN) → 初期動作を1回 → 敵種別ごとの自動戦術", PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("⑤", "「stop」受信 または RUN中にPB0がLOW → 緊急停止", PALETTE["state_red_bg"], PALETTE["state_red"]),
        ("⑥", "①(敵種別の選択)へ戻る", PALETTE["bg_light"], None),
    ]
    y = 1.35
    for num, text, fill, line in steps:
        add_box(slide, 0.9, y, 0.7, 0.62, num, fill=PALETTE["header_bg"], text_color=PALETTE["header_text"],
                font_size=16, bold=True)
        add_box(slide, 1.75, y, 10.2, 0.62, text, fill=fill, line_color=line, font_size=14, align=PP_ALIGN.LEFT)
        y += 0.75
    add_note_box(slide, 0.9, y + 0.15, 11.05, 0.7,
                 "UARTで受けるのは「yoiboshi」と「stop」だけ。走行指令はUARTでは受けない。", kind="info")

    # 10. LEDステータス表示の意味
    slide = add_slide(prs, "LEDステータス表示の意味", "RGB LEDとLED1〜6が示す状態", next_no(), TOTAL_SLIDES)
    rows = [
        ["状態", "RGB LED", "LED1〜6"],
        ["電源ON / タクト選択中", "消灯", "押しているSW・選んだ敵種別が点灯"],
        ["Safety前に正面センサー(OS5)が反応", "緑 点滅(150ms・表示のみ)", "—"],
        ["初期動作確定後 / safety待ち", "消灯", "敵種別LEDが250ms周期で点滅"],
        ["yoiboshi受信後 / PB0待ち", "赤 高速点滅(100ms)", "敵種別LEDの点滅を継続"],
        ["PB0 HIGH / RUN中", "青 点灯", "—"],
        ["stop受信 / RUN中にPB0 LOW", "赤 高速点滅(ラッチ)", "全消灯"],
    ]
    add_table(slide, 0.7, 1.4, 11.9, 3.6, rows, col_widths=[3.6, 2.8, 3.5], font_size=12)
    strip = [("消灯", PALETTE["bg_light"], PALETTE["line_gray"]),
             ("赤点滅", PALETTE["state_red_bg"], PALETTE["state_red"]),
             ("青点灯", PALETTE["state_blue_bg"], PALETTE["state_blue"]),
             ("赤点滅", PALETTE["state_red_bg"], PALETTE["state_red"])]
    x = 0.7
    for label, fill, line in strip:
        add_box(slide, x, 5.35, 2.6, 0.8, label, fill=fill, line_color=line, font_size=13)
        x += 3.1
    add_label(slide, 0.7, 6.3, 11.9, 0.5, "選択 → 安全解除待ち → 実行中 → 停止、という流れに対応。停止の赤点滅はSW操作で消える。",
              size=12, align=PP_ALIGN.LEFT)

    # 11. メインループの処理順序
    slide = add_slide(prs, "メインループの処理順序", "loop() が毎サイクル(約1ms)実行する順番", next_no(), TOTAL_SLIDES)
    steps = [
        "① UART受信の確認音(yoiboshi=高音 / stop=低音)",
        "② テストモードならテスト処理だけ行って終わり(以降には進まない)",
        "③ stop_requested があれば即 emergency_stop()",
        "④ RGB LEDの状態を更新",
        "⑤ 選択中(敵種別/初期動作): モーターロック + mode_selection_task()",
        "⑥ WAIT_SAFETY: yoiboshi待ち(SW1+SW6同時押しで選び直し可)",
        "⑦ READY: 敵種別LED点滅・Rush用にセンサー先読み、PB0のLOW→HIGHでSYS_RUNへ",
        "⑧ RUN中にPB0がLOW → 緊急停止",
        "⑨ 前方白線バック後の振り返り(TURN90。後方の白線センサーはない)",
        "⑩ RUN: ラジコンなら rc_mode_task() / 自律なら初期動作を1回 → auto_mode()",
    ]
    bullets(slide, steps, y=1.3, h=0.5, step=0.565, size=12.5)

    # 12. スタートボタン(PB0)の動作
    slide = add_slide(prs, "スタートボタン(PB0)の動作", "誤始動防止とキルスイッチの2つの役割", next_no(), TOTAL_SLIDES)
    add_box(slide, 0.8, 1.5, 5.6, 2.2,
            "① READY状態での「武装」条件\n\nPB0が一度LOWであることを\n確認してからHIGHへ変化\n→ SYS_RUNへ移行\n\n(押しっぱなしのまま安全解除しても\n誤って即スタートしない)",
            fill=PALETTE["state_green_bg"], line_color=PALETTE["state_green"], font_size=13, align=PP_ALIGN.LEFT)
    add_box(slide, 6.9, 1.5, 5.6, 2.2,
            "② RUN中のキルスイッチ機能\n\nPB0がHIGH→LOWになった瞬間\n→ 即座にemergency_stop()\n\n(スタートモジュールがLOWになると\nそのまま緊急停止する)",
            fill=PALETTE["state_red_bg"], line_color=PALETTE["state_red"], font_size=13, align=PP_ALIGN.LEFT)
    add_note_box(slide, 0.8, 4.2, 11.7, 0.9,
                 "SW1〜6とは極性が逆(SW1〜6は押下でLOW、PB0は押下でHIGH)である点に注意。", kind="info")

    # 13. 段階1: 敵種別選択
    slide = add_slide(prs, "SW1〜6 段階1: 敵種別の選択", "SYS_SELECT_ENEMY状態で、700ms長押しすると決定", next_no(), TOTAL_SLIDES)
    rows = [["スイッチ", "敵種別", "設定関数", "自動戦術(auto_mode_*)"]]
    data = [("SW1", "通常", "Anti_Normal()", "auto_mode_normal()"),
            ("SW2", "三枚刃", "Anti_Blade3()", "auto_mode_blade3()"),
            ("SW3", "高速型", "Anti_Fast()", "auto_mode_fast()"),
            ("SW4", "旗", "Anti_Flag()", "auto_mode_flag() → ft_loop()"),
            ("SW5", "重量型", "Anti_Heavy()", "auto_mode_heavy()"),
            ("SW6", "鏡面型", "Anti_mirror()", "auto_mode_mirror()")]
    for row in data:
        rows.append(list(row))
    add_table(slide, 0.9, 1.4, 11.5, 3.4, rows, col_widths=[1.4, 1.8, 2.8, 4.2])
    add_label(slide, 0.9, 5.0, 11.5, 1.0,
              "押している間はそのSWのLEDが点灯(途中で離すと消える)。700ms押し続けると確定 → LED点灯のまま、\n"
              "7セグに「0」を表示して段階2(初期動作選択)へ。確定後は全SWを離すまで次の入力を受け付けない。",
              size=12, align=PP_ALIGN.LEFT)

    # 基本動作の関数
    slide = add_slide(prs, "基本動作の関数(時間指定)", "forward / left / right / back / pivot / spin / arc_ms。呼び出し側は時間(ms)だけ指定する", next_no(), TOTAL_SLIDES)
    rows = [
        ["関数", "左輪", "右輪", "動き"],
        ["forward(ms)", "前 255", "前 255", "直進"],
        ["left(ms)", "停止(0)", "前 220", "左へ弧(右輪だけで進む)"],
        ["right(ms)", "前 220", "停止(0)", "右へ弧(左輪だけで進む)"],
        ["back(ms)", "後 220", "後 220", "後退(敵の見え方で止まり方が変わる。下記)"],
        ["pivot_left(ms)", "後 220", "前 220", "その場で左旋回。ms に TURN45 などを渡すと角度で回れる"],
        ["pivot_right(ms)", "前 220", "後 220", "その場で右旋回(同上)"],
        ["spin_left / spin_right(ms)", "pivot と同じ", "pivot と同じ", "pivot の別名(中身は同じ)"],
        ["arc_ms(spdL, spdR, ms)", "前 spdL", "前 spdR", "速度差をつけた弧(U字カーブ・コの字など)"],
        ["brake(ms)", "停止", "停止", "止まって待つ(待っている間も敵・白線・stopを見る)"],
    ]
    add_table(slide, 0.5, 1.3, 12.3, 3.6, rows, col_widths=[3.0, 1.6, 1.6, 6.1], font_size=11)
    add_note_box(slide, 0.5, 5.05, 6.0, 2.0,
                 "共通の決まり\n"
                 "・回転方向を逆にする車輪だけ、切り替え前にPWMを約200µs抜く(motorA_set / motorB_set の中で自動)。逆起電力・電流ピーク対策。同じ向きの継続・起動・停止では待たない\n"
                 "・待ち時間は1msごとに 白線 / stop / 敵 を見る(responsive_motion_wait_ms)\n"
                 "・末尾で brake しない(次の動作へ続けやすくする)。速度は fwd/left/right/back/pivot_spd_L/R で調整",
                 kind="info")
    add_note_box(slide, 6.8, 5.05, 6.0, 2.0,
                 "back() の敵の扱い\n"
                 "・正面(OS5)に見えた → 後退を中断して、すぐ捕捉・押しへ\n"
                 "・真横(OS1/OS8)に見えた → 後退は最後まで続け、終わった直後にその方向へ向き直る\n"
                 "旗の間は ft_* が自前でモーターを回すので、この関数は使わない",
                 kind="warn")

    # 旋回表 TURN*
    slide = add_slide(prs, "旋回表 TURN15〜TURN180(角度 → 時間)", "pivot_left / pivot_right / spin_left / spin_right の ms に渡すと、その角度ぶん回る", next_no(), TOTAL_SLIDES)
    rows = [
        ["名前", "角度", "8セル(ms)", "10セル(ms)", "主な使いどころ"],
        ["TURN15", "15°", "4", "2", "細かい向き直し"],
        ["TURN30", "30°", "8", "5", "診断モードの旋回確認など"],
        ["TURN45", "45°", "12", "16", "初動 1/2/5/6(Left_back・Left_charge など)"],
        ["TURN90", "90°", "24", "36", "真横(OS1/OS8)に見えた時・旗の振り向き・前白線の振り返り"],
        ["TURN180", "180°", "48", "56", "後ろへ振り返る"],
        ["(60°)", "60°", "16", "18", "表にない。TURN45 + TURN15 で作る"],
    ]
    add_table(slide, 0.5, 1.3, 12.3, 3.3, rows, col_widths=[1.8, 1.2, 1.7, 1.7, 5.9], font_size=11.5)
    add_note_box(slide, 0.5, 5.0, 6.0, 2.0,
                 "使い方\n"
                 "  pivot_left(TURN45);    // その場で左へ45°\n"
                 "  if (motion_should_abort()) return;\n"
                 "  forward(ftT(CHARGE_MS));  // 続けて前進\n"
                 "動作を続ける時は、間に motion_should_abort() を入れて 敵・白線・stop で打ち切る",
                 kind="info")
    add_note_box(slide, 6.8, 5.0, 6.0, 2.0,
                 "セル数で自動切替\n"
                 "・先頭の BATTERY_10S / BATTERY_8S で TURN8S_* と TURN10S_* が切り替わる\n"
                 "・速さは pivot_spd_L/R(220)のとき。速さを変えたら表も測り直す\n"
                 "・角度がずれたら、診断モード SW1/SW2(TURN15を1回)で確かめて値を直す",
                 kind="warn")

    # 14. 段階2: 初期動作 0〜9
    slide = add_slide(prs, "SW1〜6 段階2: 初期動作 0〜9", "段階1で長押ししたSWの短押し回数で番号を選ぶ(7セグに表示)", next_no(), TOTAL_SLIDES)
    rows = [["番号", "関数", "内容", "現状"]]
    data = [
        ("0", "Auto_wait()", "何もせず自動戦術へ(待ち)", "そのまま自動へ"),
        ("1", "Left_back()", "pivot_right で右へ45°向いてから back() → 左後方へ下がる", "実装済み(値は仮)"),
        ("2", "Left_charge()", "pivot_left で左へ45°向いてから前進(CHARGE_MS)", "実装済み(値は仮)"),
        ("3", "Left_V_curve()", "左45°→前進→右90°で切り返し→前進→自動へ", "実装済み(値は仮)"),
        ("4", "Left_U_curve()", "左へ振り出し、右へ弧で回り込んで横から攻める", "実装済み"),
        ("5", "Right_back()", "pivot_left で左へ向いてから back() → 右後方へ(左右反転)", "実装済み(値は仮)"),
        ("6", "Right_charge()", "pivot_right で右へ向いてから前進(Left_charge の左右反転)", "実装済み(値は仮)"),
        ("7", "Right_V_curve()", "右45°→前進→左90°→前進(Left_V_curve の左右反転)", "実装済み(値は仮)"),
        ("8", "Right_U_curve()", "Left_U_curve の左右反転", "実装済み"),
        ("9", "Rush()", "乱舞: 45°外へ→前進→向きを戻す→横を抜ける→135°向き直る", "実装済み(値は仮)"),
    ]
    for row in data:
        rows.append(list(row))
    add_table(slide, 0.9, 1.3, 11.5, 5.0, rows, col_widths=[0.9, 2.4, 4.6, 2.2], font_size=11.5)
    add_label(slide, 0.9, 6.4, 11.5, 0.6,
              "※旗(SW4)を選んだときは 0〜3・5〜7 が旗専用の初動に置き換わる(4/8/9 は共通。後述)。",
              size=12, align=PP_ALIGN.LEFT)

    # 15. 段階2の操作フロー
    slide = add_slide(prs, "段階2の操作: 短押しで番号+1、長押しで確定", "同じSWでも押し方で意味が変わる(重要)", next_no(), TOTAL_SLIDES)
    add_arrow(slide, 1.0, 1.6, 12.3, 1.6, width_pt=2.0, arrow="triangle")
    for x, label in [(1.0, "0ms\n(押した瞬間)"), (7.0, "700ms")]:
        add_arrow(slide, x, 1.4, x, 1.8, width_pt=1.25, arrow="none")
        add_label(slide, x - 0.7, 1.85, 1.4, 0.5, label, size=11, align=PP_ALIGN.CENTER)
    boxes = [
        (0.8, 3.0, 5.4, "① 700ms未満で離す(短押し)\n\n→ 離した瞬間に番号+1\n(0→1→…→9→0、7セグに表示)",
         PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
        (6.9, 3.0, 5.6, "② 700ms以上押し続ける(長押し)\n\n→ 今の番号で確定 → 安全確認待ちへ\n(敵種別LEDが250ms周期で点滅)",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
    ]
    for x, y, w, text, fill, line in boxes:
        add_box(slide, x, y, w, 2.0, text, fill=fill, line_color=line, font_size=13, align=PP_ALIGN.LEFT)
        add_arrow(slide, x + w / 2, 1.9, x + w / 2, y, color=line, width_pt=1.5)
    add_note_box(slide, 0.8, 5.4, 11.7, 1.1,
                 "短押しは「離した時」に数えるので、確定の長押しで番号が進むことはない。\n"
                 "段階1で選んだSW以外は無視される。チャタリング除去は20ms。", kind="info")

    # 16. Rush
    slide = add_slide(prs, "初期動作9: Rush(乱舞)", "角度は旋回表のピボット、距離は前進の時間で決めて、相手の横を抜けて後ろへ回り込む", next_no(), TOTAL_SLIDES)
    flow = [
        ("0. 方向決め", "PB0待ちから\nセンサーを見ておく\n左90°に見える→右から\n右90°→左から\nそれ以外→左から",
         PALETTE["bg_light"], PALETTE["line_gray"]),
        ("1. 外へ向く", "pivot\nRUSH_OUT_TURN\n= TURN45\n(敵センサーは見ない)",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("2. 外へ出る", "forward\nRUSH_OUT_MS\n= 100ms\n(敵センサーは見ない)",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("3. 向きを戻す", "反対へ pivot\nRUSH_SIDE_TURN\n= TURN45\nスタートと同じ向き",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("4. 横を抜ける", "forward\nRUSH_PASS_MS\n= 200ms\n相手の横を通って後ろへ",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("5. 相手へ向く", "内側へ pivot\nRUSH_FACE_TURN\n= TURN90+TURN45\n(135°)\n正面に入ったら押す",
         PALETTE["state_green_bg"], PALETTE["state_green"]),
    ]
    x = 0.4
    for i, (head, body, fill, line) in enumerate(flow):
        add_box(slide, x, 1.4, 1.9, 0.55, head, fill=PALETTE["header_bg"], text_color=PALETTE["header_text"],
                font_size=12, bold=True)
        add_box(slide, x, 2.05, 1.9, 2.05, body, fill=fill, line_color=line, font_size=10.5, align=PP_ALIGN.LEFT)
        if i < len(flow) - 1:
            add_block_arrow(slide, x + 1.92, 2.85, 0.16, 0.35, direction="right")
        x += 2.1
    rows = [
        ["", "8セル(ms)", "10セル(ms)"],
        ["1. 外へ向く TURN45", "12", "16"],
        ["2. 外へ出る", "100", "80"],
        ["3. 向きを戻す TURN45", "12", "16"],
        ["4. 横を抜ける", "200", "160"],
        ["5. 相手へ向く 135°", "36", "52"],
    ]
    add_table(slide, 0.4, 4.35, 5.6, 2.6, rows, col_widths=[2.8, 1.4, 1.4], font_size=10.5)
    add_note_box(slide, 6.3, 4.35, 6.5, 2.6,
                 "左から回る例。右からは左右反転。前進は8セル基準(10セルは ftT() で0.8倍)\n"
                 "1〜4 は敵センサーで動きを変えない(白線・stop・PB0 は効く)。\n"
                 "RUSH_LOST_MS(1秒)どのセンサーも反応しなければ打ち切って探索へ。\n"
                 "5 の後は敵種別ごとの自動へ(三枚刃は1回だけ中心を割り出して押す)。\n"
                 "値はすべて仮。診断モード SW6 で1回だけ動かして、\n"
                 "  3の後に相手の真横の線に乗るか → RUSH_OUT_MS / RUSH_OUT_TURN\n"
                 "  4の後に相手の後ろまで抜けたか → RUSH_PASS_MS\n"
                 "  5の後に相手を向いたか → RUSH_FACE_TURN を直す。",
                 kind="info")

    # 16b. U字カーブ
    slide = add_slide(prs, "初期動作4/8: U字カーブ(横から攻める)", "全機種共通。三枚刃・旗は本体の中心を基準に回り込む", next_no(), TOTAL_SLIDES)
    flow = [
        ("0. 中心へ向き直る", "三枚刃・旗だけ。スタート時に正面が見えていなければ、\n真横に見えた側へ先に90°向く\n(正面が見えていれば・左右両方なら向かない)",
         PALETTE["sensor_purple_bg"], PALETTE["sensor_purple"]),
        ("1. 振り出す", "名前の側へ弧 150ms\n(外輪255 / 内輪128)\n向かい合っていても押さない",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("2. 回り込む", "反対側へ弧 450ms\n(外輪255 / 内輪115)\n相手の横へ回り込む",
         PALETTE["state_blue_bg"], PALETTE["state_blue"]),
        ("3. 中心へ補正", "三枚刃: 中心を割り出して向き直り押す\n旗: 向き直り(FS_FACE)で中心へ\n通常など: そのまま自動へ",
         PALETTE["state_green_bg"], PALETTE["state_green"]),
    ]
    x = 0.5
    for head, body, fill, line in flow:
        add_box(slide, x, 1.5, 2.85, 0.55, head, fill=PALETTE["header_bg"], text_color=PALETTE["header_text"],
                font_size=13, bold=True)
        add_box(slide, x, 2.15, 2.85, 1.9, body, fill=fill, line_color=line, font_size=12, align=PP_ALIGN.LEFT)
        if x < 9:
            add_block_arrow(slide, x + 2.88, 2.9, 0.3, 0.4, direction="right")
        x += 3.2
    add_note_box(slide, 0.5, 4.4, 12.3, 1.1,
                 "1・2 の間は敵センサーで動作を変えない(白線・stop・PB0 は効く)。\n"
                 "4 = 左へ振り出して右へ回り込む / 8 = 右へ振り出して左へ回り込む。時間は8セル基準(10セルは0.8倍)。",
                 kind="info")
    add_label(slide, 0.5, 5.7, 12.3, 0.6, "※時間・速度は仮の値(UC_*)。自機の速さ・相手との距離に合わせて実機で調整する。",
              size=12, align=PP_ALIGN.LEFT)

    # 17. 旗(SW4)の戦略番号
    slide = add_slide(prs, "旗(SW4)を選んだときの戦略番号", "初動から最後まで ft_* の状態機械で動く", next_no(), TOTAL_SLIDES)
    rows = [
        ["番号", "名前", "動き"],
        ["0", "Auto_wait(R★Ace用)", "センサーで位置を見て、狙う角を自動で決めて速攻"],
        ["2", "Left_charge", "左の角を狙って速攻(状況が変われば自動で修正)"],
        ["6", "Right_charge", "右の角を狙って速攻"],
        ["4", "Left_U_curve(共通)", "左へ振り出し右へ回り込む。始めに本体の中心へ向き直り、回り込み後に中心へ補正"],
        ["8", "Right_U_curve(共通)", "Left_U_curve の左右反転"],
        ["3", "Left_dodge(クロッカス用)", "スタートで左前へかわし、通り過ぎた相手の側へ振り向く"],
        ["7", "Right_dodge(クロッカス用)", "スタートで右前へかわし、通り過ぎた相手の側へ振り向く"],
        ["1", "Left_hold(NORISK用)", "左前へかわし、その後は追わずにその場で向きを合わせて迎え撃つ"],
        ["5", "Right_hold(NORISK用)", "右前へかわし、その後は追わずにその場で向きを合わせて迎え撃つ"],
        ["9", "既存の初動", "Rush を実行。終わるか敵を捉えたら自動へ"],
    ]
    add_table(slide, 0.6, 1.2, 12.1, 4.0, rows, col_widths=[1.4, 3.0, 7.0], font_size=10.5)
    add_note_box(slide, 0.6, 5.3, 12.1, 1.75,
                 "旗の間は通常の捕捉(enemy_react)・押し(forward_interception)・5秒Retryは使わない。\n"
                 "本体の中心: 正面(5)が見えていれば正面。見えなければ真横(1/8)の側へ90°振り向く。左右の真横が両方なら旗の間=正面とみなす。\n"
                 "  中心が正面なら回らずに前へ出て正面センサーで本体を探す。押し中は真横の反応(旗)では曲げずに直進。\n"
                 "見失った時: センサー(1・5・8)のどれにも反応がなければ、他の敵種別と同じ探索 search() へ(1/5 はその場で回って探す)。反応したらすぐ打ち切って戻る。\n"
                 "釣り判定: 押している最中に真横の片側だけ反応したら「正面は旗、本体は横」と判断し、バックしながら向き直って入り直す。\n"
                 "後ろの白線センサーはないので、このバックは時間(FT_BAIT_BACK_MS)で必ず止めて切り込む。\n"
                 "パラメータ FT_* はすべて仮の値(要実測)。", kind="warn")

    # 18. SW1+SW6同時押し
    slide = add_slide(prs, "SW1+SW6 同時押し = 選択リセット", "初期動作選択中や安全確認待ち中に、選択をやり直したいとき", next_no(), TOTAL_SLIDES)
    add_box(slide, 1.5, 2.6, 2.2, 1.1, "SW1", fill=PALETTE["sw"][0], text_color=PALETTE["header_text"],
            font_size=18, bold=True)
    add_box(slide, 1.5, 4.2, 2.2, 1.1, "SW6", fill=PALETTE["sw"][5], text_color=PALETTE["header_text"],
            font_size=18, bold=True)
    add_arrow(slide, 3.7, 3.15, 5.6, 3.7, width_pt=1.5)
    add_arrow(slide, 3.7, 4.75, 5.6, 3.9, width_pt=1.5)
    add_box(slide, 5.7, 3.15, 3.2, 1.1, "同時押し検出\n→ 選択リセット", fill=PALETTE["warn_orange_bg"],
            line_color=PALETTE["warn_orange"], font_size=14, bold=True)
    add_arrow(slide, 8.9, 3.7, 10.4, 3.7, width_pt=1.5)
    add_box(slide, 10.5, 3.15, 2.3, 1.1, "SYS_SELECT_ENEMY\nへ戻る", fill=PALETTE["bg_light"], font_size=12)
    add_label(slide, 1.5, 5.7, 11.3, 0.9,
              "LED1〜6は全消灯、7セグも消灯。SYS_SELECT_ACTION または SYS_WAIT_SAFETY 中に有効(yoiboshi受信後は無効)。\n"
              "両方のSWを離すまで、次の長押しは判定しない。",
              size=12, align=PP_ALIGN.LEFT)

    # 19. 停止後のスイッチ操作
    slide = add_slide(prs, "停止後のスイッチ操作", "緊急停止後、赤点滅ラッチをどう解除するか", next_no(), TOTAL_SLIDES)
    add_box(slide, 1.2, 2.0, 4.6, 1.4, "緊急停止発生\n→ 赤LED高速点滅ラッチON\n(LED1〜6・7セグ消灯、段階1へ)", fill=PALETTE["state_red_bg"],
            line_color=PALETTE["state_red"], font_size=14, align=PP_ALIGN.LEFT)
    add_arrow(slide, 5.9, 2.7, 7.3, 2.7, width_pt=1.5)
    add_box(slide, 7.4, 2.0, 4.5, 1.4, "SW1〜6のいずれかを押す\n→ ラッチ解除、RGB消灯", fill=PALETTE["state_green_bg"],
            line_color=PALETTE["state_green"], font_size=14, align=PP_ALIGN.LEFT)
    add_label(slide, 1.2, 3.8, 10.7, 0.7, "コメント原文: 「タクト操作開始: RGB消灯」— 任意のスイッチ操作が停止の確認応答になる。",
              size=12, italic=True, align=PP_ALIGN.LEFT)
    add_note_box(slide, 1.2, 4.7, 10.7, 0.8, "ラジコン系モードでは段階1ではなく安全確認待ちへ戻り、7セグは「4」のまま。", kind="info")

    # 20. DIPスイッチ一覧
    slide = add_slide(prs, "DIPスイッチ一覧", "ON = GNDへ短絡 = LOW(内部プルアップ)", next_no(), TOTAL_SLIDES)
    rows = [
        ["本体の番号", "ピン(回路名)", "役割", "OFF", "ON"],
        ["1", "PB5 (DIP4)", "モード選択ビット", "次のスライドの表を参照", "—"],
        ["2", "PB4 (DIP3)", "モード選択ビット", "次のスライドの表を参照", "—"],
        ["3", "PB3 (DIP2)", "モード選択ビット", "次のスライドの表を参照", "—"],
        ["4", "PB2 (DIP1)", "白線センサーの論理反転(前の2個)", "通常(LOW=白線)", "反転(HIGH=白線)"],
    ]
    add_table(slide, 0.5, 1.35, 12.3, 2.7, rows, col_widths=[1.5, 1.9, 3.6, 2.65, 2.65], font_size=12)
    add_note_box(slide, 0.5, 4.3, 12.3, 1.0,
                 "注意: スイッチ本体に印字された番号と回路の名前(DIP1〜4)は逆順。\n"
                 "本体1 = PB5(DIP4) … 本体4 = PB2(DIP1)。設定するときは本体の番号で数える。",
                 kind="info")
    add_note_box(slide, 0.5, 5.5, 12.3, 1.4,
                 "重要: DIPスイッチは電源投入時に1回だけ読み込まれます。\n"
                 "電源を入れたまま切り替えても、その場では反映されません。設定を変えたい場合は\n"
                 "一度電源を切ってから再度投入してください。本体4(PB2)はどのモードとも組み合わせられます。",
                 kind="warn")

    # 21. DIPモード組み合わせ
    slide = add_slide(prs, "DIPモード組み合わせ(本体1 / 2 / 3)", "本体1=PB5・本体2=PB4・本体3=PB3。3ビットの組み合わせで8つの動作モードが決まる", next_no(), TOTAL_SLIDES)
    rows = [
        ["本体1\n(PB5)", "本体2\n(PB4)", "本体3\n(PB3)", "モード", "内容"],
        ["OFF", "OFF", "OFF", "通常の自律(試合用)", "SW1〜6で敵種別・初期動作を選んで動作"],
        ["ON", "OFF", "OFF", "自律・白線無効", "前の白線センサーを無視(土俵外でも止まらない)"],
        ["ON", "ON", "OFF", "対物センサーなしの自律", "対物センサー(OS1/OS5/OS8)を使わない"],
        ["OFF", "OFF", "ON", "センサーテスト", "センサー確認のみ。モーターは絶対に回さない"],
        ["ON", "OFF", "ON", "diagnostics mode", "yoiboshi → PB0 で固定動作を1回だけ(ms測定用)"],
        ["OFF", "ON", "OFF", "自ラジ", "自動介入は未実装。今は通常ラジコンと同じ"],
        ["OFF", "ON", "ON", "通常ラジコン", "RC操作のみ。対物センサーOFF"],
        ["ON", "ON", "ON", "予備", "誤って動かないよう、センサーテストとして起動"],
    ]
    add_table(slide, 0.5, 1.3, 12.3, 5.0, rows, col_widths=[1.0, 1.0, 1.0, 3.0, 6.3], font_size=12)
    add_label(slide, 0.5, 6.4, 12.3, 0.5, "ON = スイッチを入れた状態(LOW)。ラジコン系(自ラジ/通常ラジコン)では PE6/PE7 をRC受信機に使う。",
              size=12, align=PP_ALIGN.LEFT)

    # 22. センサーテストモード
    slide = add_slide(prs, "センサーテストモード", "DIP: 本体3(PB3)だけON(モーターは絶対に回さない)", next_no(), TOTAL_SLIDES)
    add_box(slide, 0.8, 1.5, 5.6, 1.5,
            "対物センサー OS1 / OS5 / OS8\n基板上のLEDで反応を確認する\nタクトSW: 押している間そのSWのLED1〜6が点く",
            fill=PALETTE["sensor_purple_bg"], line_color=PALETTE["sensor_purple"], font_size=14, align=PP_ALIGN.LEFT)
    add_box(slide, 0.8, 3.2, 5.6, 2.0,
            "白線センサー 前の2個\n反応したセンサーの位置を7セグの縦棒で表示\n(7セグの上 = ロボットの前)\n反応が消えても100msは点灯を残す",
            fill=PALETTE["sensor_purple_bg"], line_color=PALETTE["sensor_purple"], font_size=14, align=PP_ALIGN.LEFT)
    rows = [
        ["7セグ", "意味"],
        ["左上の縦棒 f", "左前 FLS(PD3)"],
        ["右上の縦棒 b", "右前 FRS(PD2)"],
        ["中央の横棒 g", "テストモードの目印(常時点灯)"],
    ]
    add_table(slide, 7.0, 1.5, 5.6, 3.7, rows, col_widths=[2, 3], font_size=12)
    add_note_box(slide, 0.8, 5.5, 11.8, 0.9,
                 "yoiboshi / stop を受信しても状態は変わらない(受信音だけ鳴る)。7セグの向きが違う場合は SEG_LINE_* を入れ替える。点灯が白黒反転する時は SEG_ACTIVE_LOW(今は1=LOW点灯)を切り替える。",
                 kind="info")

    # 23. diagnostics mode
    slide = add_slide(prs, "diagnostics mode(固定動作のms測定)", "DIP: 本体1(PB5)と本体3(PB3)をON、本体2(PB4)はOFF", next_no(), TOTAL_SLIDES)
    rows = [
        ["SW", "動作(1回だけ行って必ず停止)"],
        ["SW1", "右へ両輪旋回 TURN15(15°・8セル4ms)を1回 → 停止"],
        ["SW2", "左へ両輪旋回 TURN15(15°・8セル4ms)を1回 → 停止"],
        ["SW3", "前進 2ms"],
        ["SW4", "白線テスト: ゆっくり前進→前の白線で即停止\n→7セグに検知した側(下の表)"],
        ["SW5", "くの字 kunoji_right()"],
        ["SW6", "Rush()(常にデフォルト側=左から回る)"],
    ]
    add_table(slide, 0.6, 1.3, 7.0, 3.9, rows, col_widths=[1, 6], font_size=12)
    add_label(slide, 0.6, 5.25, 7.2, 0.3,
              "SW4 の7セグ: 上+左上の棒=左前 / 上+右上=右前 / 上+左右上=両方 / 中央の横棒=3秒見つからない",
              size=10, align=PP_ALIGN.LEFT)
    steps = [
        "1. SWを押して動作を選ぶ\n(7セグにSW番号＋そのSWのLED点灯)",
        "2. yoiboshi受信 → PB0待ち\n(赤高速点滅。選び直し不可)",
        "3. PB0 LOW→HIGH で1回動作(青)\n→ 停止して元の状態へ(消灯)",
    ]
    y = 1.3
    for s in steps:
        add_box(slide, 8.0, y, 4.7, 1.15, s, fill=PALETTE["bg_light"], font_size=12, align=PP_ALIGN.LEFT)
        y += 1.3
    add_note_box(slide, 0.6, 5.7, 12.1, 1.2,
                 "試合と同じ関数・速度・msで動く。旋回角度が合わなければ旋回表(TURN15)を直す。\n"
                 "対物センサーは見ない。白線は SW4 だけ見る(止まるだけ。バックはしない)。SW1〜3・5・6 は広い場所で。\n"
                 "stop受信 / 動作中のPB0 LOW で即停止。SW4 の結果は次にSWを押すまで7セグに残る。",
                 kind="warn")

    # 24. RC/ラジコンモード概要
    slide = add_slide(prs, "ラジコン系モード概要", "自ラジ(本体2=PB4のみON)/ 通常ラジコン(本体2+本体3 ON)", next_no(), TOTAL_SLIDES)
    add_box(slide, 0.8, 1.4, 5.5, 1.3,
            "受信機をつなぐピン\nPE6 → RC CH_A = 左モーター\nPE7 → RC CH_B = 右モーター\n(自律では何もつながない)",
            fill=PALETTE["sensor_purple_bg"], line_color=PALETTE["sensor_purple"], font_size=12, align=PP_ALIGN.LEFT)
    add_box(slide, 6.6, 1.4, 5.7, 1.3,
            "rc_mode_task()\n左右独立の3値制御(前進全速/停止/後退全速)\n起動後すぐ安全確認待ち、7セグ「4」",
            fill=PALETTE["state_blue_bg"], line_color=PALETTE["state_blue"], font_size=12, align=PP_ALIGN.LEFT)
    add_box(slide, 0.8, 3.0, 5.5, 1.3,
            "フェイルセーフ\nどちらかのCHが未学習・未受信・\n100ms途絶 → モーター停止",
            fill=PALETTE["state_red_bg"], line_color=PALETTE["state_red"], font_size=12, align=PP_ALIGN.LEFT)
    add_box(slide, 6.6, 3.0, 5.7, 1.3,
            "デッドバンド ±30µs\n起動後に最初に受信したパルス幅を\n「中立」として自動学習(CHごと)",
            fill=PALETTE["bg_light"], font_size=12, align=PP_ALIGN.LEFT)
    add_note_box(slide, 0.8, 4.6, 11.5, 1.2,
                 "ラジコン時も前方白線の割込みバックは有効。\n"
                 "自ラジの自動介入 self_radio_assist_task() は雛形で、今は通常ラジコンと同じ動作。",
                 kind="info")

    # 25. 敵種別ごとの戦術
    slide = add_slide(prs, "敵種別ごとの自動戦術", "初期動作の後、auto_mode() が敵種別に応じて切り替える", next_no(), TOTAL_SLIDES)
    rows = [
        ["敵種別", "見つけたとき", "見つからないとき"],
        ["通常", "正面なら押す / 真横ならその側へ回して正面で捕捉(押し中に短く斜め姿勢)", "search(): 前進・左右に振る"],
        ["三枚刃", "正面が見えていれば正面優先(真横=刃は無視)/真横だけなら正面へ向けてから押す", "search()"],
        ["高速型", "通常捕捉へのフォールバック(雛形)", "search()"],
        ["旗", "ft_loop() の状態機械(速攻・押し・釣り判定)", "search()(反応したら ft_loop() へ)"],
        ["重量型", "通常と同じ押し(雛形。当て直しは未実装)", "search()"],
        ["鏡面型", "1ms内5回読みで早期確定。正面なら押す/横は短く向き直る", "その場で左右に振って待つ(迎え撃つ)"],
    ]
    add_table(slide, 0.5, 1.3, 12.3, 4.2, rows, col_widths=[1.3, 6.5, 4.0], font_size=11.5)
    add_note_box(slide, 0.5, 5.75, 12.3, 1.0,
                 "初期動作中はどの敵種別でも「通常」の設定で反応する(FIRST_ACTION_USE_ENEMY_PROFILE=0)。\n"
                 "見失って0.4秒以内なら、まず最後に見えた方向へ向き直ってから探す(真横なら90°、正面+真横なら45°)。", kind="info")

    # 26. 白線緊急回避 + Retry
    slide = add_slide(prs, "白線(土俵際)回避と Retry", "白線センサーは前の2個だけ(後ろの白線センサーは外した)", next_no(), TOTAL_SLIDES)
    add_box(slide, 0.6, 1.4, 5.8, 0.55, "前方 FRS/FLS(割込み INT2/INT3)", fill=PALETTE["header_bg"],
            text_color=PALETTE["header_text"], font_size=13, bold=True)
    add_box(slide, 0.6, 2.05, 5.8, 1.3,
            "検知した瞬間に割込み内で全速後退(100ms)\n→ 検知した側と逆方向へ両輪旋回 90°(TURN90)\n(最初に入った側だけ採用)",
            fill=PALETTE["state_red_bg"], line_color=PALETTE["state_red"], font_size=12.5, align=PP_ALIGN.LEFT)
    add_box(slide, 6.9, 1.4, 5.8, 0.55, "後方(センサーなし)", fill=PALETTE["header_bg"],
            text_color=PALETTE["header_text"], font_size=13, bold=True)
    add_box(slide, 6.9, 2.05, 5.8, 1.3,
            "後ろの白線は見えない。\nバック(Retry前・back()・旗の釣り判定)は\nどれも時間で必ず止まる",
            fill=PALETTE["warn_orange_bg"], line_color=PALETTE["warn_orange"], font_size=12.5, align=PP_ALIGN.LEFT)
    add_note_box(slide, 0.6, 3.65, 12.1, 1.3,
                 "Retry(RETRY_MS = 5000ms): 正面で捕らえて白線まで押し切れず、押し合いが5秒続いたら抜ける。\n"
                 "90msバック → 押し合い中に真横(90°)の反応が少なかった側からくの字で入り直す(同じなら左右交互)。\n"
                 "(押しの中からは直接呼ばず、auto_mode() の入口で実行。旗では使わない)", kind="info")
    add_note_box(slide, 0.6, 5.2, 12.1, 0.8,
                 "DIP 本体4(PB2)で白線の論理を反転、本体1(PB5)のみON(自律・白線無効)で白線センサーを無視できる。", kind="warn")

    # 27. バッテリー設定と旋回表
    slide = add_slide(prs, "バッテリーのセル数と固定旋回表", "DIPではなくコード先頭の #define で選ぶ", next_no(), TOTAL_SLIDES)
    add_box(slide, 0.6, 1.4, 5.0, 1.6,
            "//#define BATTERY_10S  // 10セル\n#define BATTERY_8S    // 8セル(今はこちら)\n\n使う方だけ残し、もう一方をコメントアウト",
            fill=PALETTE["bg_light"], line_color=PALETTE["line_gray"], font_size=13, align=PP_ALIGN.LEFT)
    add_label(slide, 0.6, 3.2, 5.0, 1.6,
              "切り替わるもの:\n・固定旋回表 TURN15〜TURN180\n  (15/30/45/90/180°。60°は 45°+15°)\n・旗対策の動作時間 ftT()\n両方有効/両方無効はコンパイルエラー",
              size=12, align=PP_ALIGN.LEFT, color=PALETTE["text_dark"])
    rows = [
        ["角度", "10セル [ms]", "8セル [ms]"],
        ["15°", "2", "4"],
        ["30°", "5", "8"],
        ["45°", "16", "12"],
        ["90°", "36", "24"],
        ["180°", "56", "48"],
    ]
    add_table(slide, 6.3, 1.4, 6.4, 3.4, rows, col_widths=[1.5, 2, 2], font_size=12)
    add_label(slide, 6.3, 5.9, 6.4, 0.6, "値はピボット旋回の時間。diagnostics mode で実測して調整する。",
              size=11, align=PP_ALIGN.LEFT)

    # 28. タイミング定数リファレンス
    slide = add_slide(prs, "タイミング定数リファレンス", "本資料で登場した主な時間パラメータ一覧", next_no(), TOTAL_SLIDES)
    rows = [
        ["定数", "値", "意味"],
        ["LONG_PRESS_MS", "700 ms", "敵種別の選択 / 初期動作の確定に必要な長押し時間"],
        ["SW_DEBOUNCE_MS", "20 ms", "段階2の短押しカウントのチャタリング除去"],
        ["BLINK_INTERVAL_MS", "250 ms", "safety待ち中の敵種別LEDの点滅周期"],
        ["LED_BLINK_INTERVAL_FAST_MS", "100 ms", "RGB赤の高速点滅"],
        ["LED_GREEN_BLINK_INTERVAL_MS", "150 ms", "Safety前の正面センサー反応の緑点滅"],
        ["FRONT_LINE_BACK_MS / TURN_MS", "100 ms / TURN90", "前方白線: 全速後退 / 振り返り 90°"],
        ["RETRY_MS / RETRY_BACK_MS", "5000 ms / 90 ms", "押し合いからRetryまで / Retry前のバック"],
        ["RUSH_LOST_MS", "1000 ms", "Rush外回り中の見失い打ち切り"],
        ["SEARCH_RECALL_MS", "400 ms", "見失った方向へまず向き直る有効時間"],
        ["RC_SIGNAL_TIMEOUT_US", "100 ms", "RC信号途絶時のフェイルセーフ"],
        ["RC_SWING_US", "±30 µs", "自己学習した中立点からの不感帯"],
        ["DIAG_PAUSE_MS", "1000 ms", "diagnostics の旋回と旋回の間の停止"],
    ]
    add_table(slide, 0.5, 1.25, 12.3, 5.75, rows, col_widths=[3.6, 2.0, 6.0], font_size=11)

    # 29. 現状の制限・既知のTODO
    slide = add_slide(prs, "現状の制限・既知のTODO", "ソースコード中のコメントに明記された未完了事項", next_no(), TOTAL_SLIDES)
    todos = [
        "初期動作 1〜9 はすべて実装済み(1/2/3/5/6/7 の時間・角度は仮の値)\n(旗では 0〜3・5〜7 に旗専用の初動がある)",
        "self_radio_assist_task() は雛形 →「自ラジ」は通常ラジコンと完全に同じ動作",
        "auto_mode_fast / auto_mode_heavy は通常捕捉へのフォールバック(専用戦術は未実装)",
        "白線センサー・RC受信機(PE6/PE7)の実機動作確認が未了",
        "旗対策パラメータ FT_*・Rush の時間・旋回表の(仮)の値は実機で測って調整",
    ]
    y = 1.35
    for t in todos:
        add_note_box(slide, 0.8, y, 11.7, 0.95, t, kind="warn")
        y += 1.08

    # 30. まとめ
    slide = add_slide(prs, "まとめ", "覚えておきたい重要ポイント", next_no(), TOTAL_SLIDES)
    points = [
        "安全動作フロー: 選択 → yoiboshi受信 → PB0 HIGH → 動作開始 → stop/PB0 LOWで緊急停止",
        "SW1〜6: 長押し(700ms)で敵種別 → 同じSWの短押し回数で初期動作0〜9 → 長押しで確定",
        "SW1+SW6同時押しで選び直し。PB0はRUN中のキルスイッチも兼ねる",
        "DIP: 本体4(PB2)=白線反転、本体1〜3(PB5/PB4/PB3)=8つのモード。電源投入時に1回だけ読込まれる",
        "セル数は BATTERY_10S / BATTERY_8S の #define で選ぶ(旋回表が切り替わる)",
    ]
    y = 1.5
    for p in points:
        add_box(slide, 0.8, y, 11.7, 0.85, p, fill=PALETTE["bg_light"], font_size=13.5, align=PP_ALIGN.LEFT)
        y += 0.98


def verify(path):
    print("検証開始:", path)
    assert os.path.exists(path), "ファイルが存在しません"
    size = os.path.getsize(path)
    assert size > 30000, "ファイルサイズが小さすぎます (%d bytes)" % size
    print("  - ファイルサイズ OK (%d bytes)" % size)

    bad = zipfile.ZipFile(path).testzip()
    assert bad is None, "zip破損: %s" % bad
    print("  - zip整合性 OK")

    prs2 = Presentation(path)
    n_slides = len(prs2.slides.__iter__.__self__._sldIdLst)
    assert n_slides == TOTAL_SLIDES, "スライド数が一致しません: %d" % n_slides
    print("  - スライド数 OK (%d枚)" % n_slides)

    for i, slide in enumerate(prs2.slides, 1):
        n_shapes = len(slide.shapes)
        assert n_shapes > 0, "スライド%dに図形がありません" % i
    print("  - 全スライドに図形あり OK")

    all_text = []
    for slide in prs2.slides:
        for shape in slide.shapes:
            if shape.has_text_frame:
                all_text.append(shape.text_frame.text)
            if shape.has_table:
                for row in shape.table.rows:
                    for cell in row.cells:
                        all_text.append(cell.text)
    joined = "\n".join(all_text)
    for keyword in ["yoiboshi", "700", "電源投入時", "PB0", "Rush"]:
        assert keyword in joined, "キーワード '%s' が見つかりません" % keyword
    print("  - 主要キーワード確認 OK")

    print("検証完了: 問題なし")


def main():
    prs = Presentation()
    prs.slide_width = Inches(SLIDE_W_IN)
    prs.slide_height = Inches(SLIDE_H_IN)
    build(prs)
    prs.save(OUTPUT_PATH)
    print("生成完了:", OUTPUT_PATH)
    verify(OUTPUT_PATH)
    print()
    print("※ 自動生成後の構造検証は完了していますが、実際の見た目はPowerPoint等で")
    print("  開いて最終確認してください(本機にPowerPoint/LibreOfficeの自動レンダリング")
    print("  環境がないため、レイアウトの目視確認まではできていません)。")


if __name__ == "__main__":
    main()
