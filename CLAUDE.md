# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## プロジェクト概要

ロボット相撲マシン（Atmega64搭載、通称MD3）の制御プログラム。全ロジックは単一の Arduino スケッチ
[md3_program/md3_program.ino](md3_program/md3_program.ino) にある。

**正本は `md3_program/md3_program.ino` に固定。** 以後の変更は必ずこのファイルへ直接入れ、
別名のスケッチ（`sketch_md3_...` や `(2)` 付きなど）を新しく作らない。外から別のスケッチを渡された時も、
内容をこのファイルへ統合する。`old/` は過去版の保管用で、編集も書き込みもしない。

## 解説マニュアル（robot_sumo_program_manual.pptx）の随時更新

`md3_program.ino` の動作・操作・定数・モードを変えたら、同じ作業の中で解説マニュアルも直す。
- pptx は直接編集せず、[generate_presentation.py](generate_presentation.py) の `build()` を変更内容に合わせて直し、
  `UPDATED` の日付を更新してから再生成する（毎回ゼロから作り直す）。
- 実行: `C:/Users/tokun/AppData/Local/Programs/Python/Python312/python.exe generate_presentation.py`
  （python-pptx 導入済み。`TOTAL_SLIDES` はスライド数と一致させる）
- 見た目の確認は PowerPoint COM で PNG に書き出して行える（`Presentation.Export(dir, "PNG")`）。

## 作戦カンペ（robot_sumo_cheatsheet.pptx）の随時更新

機体に貼る 60mm×70mm の1枚スライド。敵種別(SW1〜6)・初動0〜9・DIP の操作や意味を変えたら、
マニュアルと同時に [generate_cheatsheet.py](generate_cheatsheet.py) を直して `UPDATED` を更新し再生成する。
実行: `C:/Users/tokun/AppData/Local/Programs/Python/Python312/python.exe generate_cheatsheet.py`
印刷は A4 に「実際のサイズ(100%)」で出す（拡大縮小しない）。

## 回路図・設計図（docs/）

- `docs/circuit/SMMD_control_ver.3.3/`: 制御基板の KiCad プロジェクト（回路図は `SMMD_ver.2.0.kicad_sch`、MCU は U11）。
- `docs/power_circuit/SMMD_power_ver.3.21/`: バッテリーからの電源分配基板（リレー式ではなくこちらを使用）。LiPo → ヒューズ → DC-DC で 12V×2・5V を出す。
- `docs/drive_circuit/SMMD_drive_ver.3.2/`: ドライブ基板の KiCad プロジェクト（開発用。`SMMD_ver.3.2.kicad_pro` を開く）。`SMMD_drive_ver.3.0` を改名したもの。`power_circuit` の中にある `SMMD_drive_ver.3.0` は旧データ。
- `docs/design/宵星/`: 機体の3Dモデル `宵星.step` と AR_CAD の設計図 `宵星.~SGD`。
- `robot/`: 機体の設計データを入れるフォルダ。今は 3Dモデル `宵星.stl`（元は `C:\Users\tokun\Desktop\宵星.stl`）。
- 正本は E ドライブ側（元の場所は [docs/README.md](docs/README.md)）。ここはコピーなので、回路や機体が変わったらコピーし直す。
- ピンを変えたら [docs/README.md](docs/README.md) の照合表も直す。回路図のネットは
  `kicad-cli sch export netlist`（`C:/Program Files/KiCad/8.0/bin/kicad-cli.exe`）で読める。
- 照合で見つかった食い違い: 回路図は PD2=FLS（左前）/ PD3=FRS（右前）、コードは PD2=FRS / PD3=FLS（左右が逆）。

## セーフティ・リモコン（safety/）

- `safety/ATOM_Matrix_TX/`（M5Atom Matrix 送信機）と `safety/remo_rx_sumaho2_stamppico/`（M5Stamp Pico 受信機）。
  送信機 →ESP-NOW→ 受信機 →UART 115200bps→ ATmega64 で `yoiboshi` / `stop` を届ける。説明は [safety/README.md](safety/README.md)。
- 正本は `C:\Users\tokun\Desktop\safety\`。ここはコピー。
- `md3_program.ino` の安全系コマンド（文字列・ボーレート）を変えたら、受信機側も合わせる。

## ビルド / 書き込み

- Arduino IDE で `md3_program` フォルダを開き、MegaCore の ATmega64（External 16 MHz）で書き込む。
- コンパイル確認: `arduino-cli compile -b MegaCore:avr:64 md3_program`
  （arduino-cli は `C:/Program Files/Arduino IDE/resources/app/lib/backend/resources/arduino-cli.exe`）
- `F_CPU` は 16MHz 固定（コード先頭で `#define F_CPU 16000000UL`）。
- タクトスイッチ SW1〜6 は押すとLOW。入力ピン(PD5/PD7/PG1/PC1/PC3/PC5)は基板のプルアップ抵抗を使う(内部プルアップは入れない)。起動時に RGB(赤→青)の後、LED1〜6 を順に点けて配線を確認する。
- 7セグ(74HC595)は LOW で点灯する配線。`shiftOut595()` が送る直前に反転する（`SEG_ACTIVE_LOW 1`）。`patterns[]` と `SEG_*` は「1=点灯」で書く。
- UART は 115200bps 固定（NanoC6側 `Serial1.begin(115200)` との対向を想定）。
- 自動テストは存在しない。実機（DIPスイッチ・タクトスイッチ・センサー・RC受信機）での動作確認が唯一の検証手段。

## 全体アーキテクチャ

### 状態機械（`SystemState`）
`SYS_SELECT_ENEMY → SYS_SELECT_ACTION → SYS_WAIT_SAFETY → SYS_READY → SYS_RUN` の一方向フロー。
`stop_requested` が立つ、またはRUN中にPB0がLOWになると `emergency_stop()` で強制的に最初（自律モードは
`SYS_SELECT_ENEMY`、RCモードは `SYS_WAIT_SAFETY`）へ戻る。安全フローの詳細はファイル冒頭のコメントを参照。

### DIPスイッチによるモード決定（起動時1回だけ読む）
- **DIPスイッチ本体の印字番号は PB と逆順**: 本体1=PB5(DIP4) / 本体2=PB4(DIP3) / 本体3=PB3(DIP2) / 本体4=PB2(DIP1)。マニュアル・カンペの DIP 表は本体の番号で書く（カンペの列は本体1・2・3の並び）。
- `PB2`: 白線センサーの論理反転（どのモードとも組み合わせ可）
- `PB3`/`PB4`/`PB5`: モード選択（`DIP_MODE_*`、`dip_capture_boot()` の switch で決まる）

| PB3 | PB4 | PB5 | モード |
|---|---|---|---|
| OFF | OFF | OFF | 通常の自律（試合用） |
| OFF | OFF | ON | 通常の自律・白線無効（`line_enabled=0`） |
| ON | OFF | OFF | センサーテストモード（モーターは絶対に回さない。タクトSWを押している間そのSWのLED1〜6が点く） |
| ON | OFF | ON | diagnostics mode（yoiboshi → PB0 で1回だけ動作。固定動作のms測定） |
| OFF | ON | OFF | 自ラジ（`self_radio_assist_task()` は雛形＝通常ラジコンと同じ） |
| ON | ON | OFF | 通常ラジコン（対物センサーOFF） |
| OFF | ON | ON | 対物センサーなしの自律 |
| ON | ON | ON | 予備（センサーテストモードとして起動） |

- バッテリーのセル数はDIPではなく、先頭近くの `BATTERY_10S` / `BATTERY_8S` のどちらかをコメントアウトして選ぶ。旋回表 `TURN15`/`TURN30`/`TURN45`/`TURN90`/`TURN180`（この5つだけ。60° は `TURN45 + TURN15` で作る）と旗対策の時間（`ftT()`）が切り替わる。今は 8セル（`BATTERY_8S`）で運用。8セルの旋回表は 4/8/12/24/48ms
- diagnostics mode: 選んだSWは7セグの番号とそのSWのLED(LED1〜6)で表示。SW1/SW2=右/左へ両輪旋回 TURN15 を1回だけ（`diag_turn_once()`）→ 停止、SW3=前進2ms、SW4=白線テスト(`diag_line_test()`: `DIAG_LINE_SPD`=120でゆっくり前進し、FRS/FLSが反応したら即停止。7セグに 上+左上=左前 / 上+右上=右前 / 上+左右上=両方 / 中央の横棒=`DIAG_LINE_MAX_MS`=3秒見つからず。次にSWを押すまで残す。試合の白線処理はしない)、SW5=`kunoji_right()`、SW6=`Rush()`。試合と同じ関数を呼び、どの動作も `ms_run_motion()` の最後で必ず停止させる。ロック解除は yoiboshi、開始は PB0 だけ（この流れは変えない）
- `Rush()`（初動9）は旋回表と前進msで組む: 外へ `RUSH_OUT_TURN`(TURN45) → `forward(ftT(RUSH_OUT_MS=100))` → 反対へ `RUSH_SIDE_TURN`(TURN45) でスタートと同じ向きに戻す → `forward(ftT(RUSH_PASS_MS=200))` で相手の横を抜ける → 内側へ `RUSH_FACE_TURN`(TURN90+TURN45=135°) で相手へ向き直る → auto。回る側は開始前のセンサーで決める（左90°に見えたら右から、右90°なら左から、それ以外は `RUSH_DIR_DEFAULT_LEFT`）。1〜4は `motion_blind` で敵センサーを無視し、`rush_watch` で見失いを監視（`RUSH_LOST_MS`=1秒で打ち切り）。5の向き直りは敵センサーを見て、正面に入ったら回り切る前でも押す。値はすべて仮
- ラジコン系では PE6/PE7（以前の後方白線ピン。自律では何もつながない）をRC受信機 CH_A/CH_B として使う
- 起動後のDIP変更は反映されない（電源再投入で再読込）。

### 安全系コマンド（UART）
`"yoiboshi"`（safety解除）と `"stop"`（緊急停止要求）のみを `handle_safety_message()` で処理。
走行指令はUARTでは受けず、RCモード時は PE6/PE7 の受信機パルス幅のみから読む。

### センサー系
- 対物センサーは3個だけ: OS1 左90°（PF0）/ OS5 正面（PF4、1個だけ）/ OS8 右90°（PF7）。
  左右60°/30°・正面左は外した（PF1/PF2/PF3/PF5/PF6・PA0/PA1 は読まない）。ビット位置は OS 番号のまま（bit0/bit4/bit7）。
  `sensor_mask_read_fast()` で PINF の1回の読み取りにまとめ、`SM_FRONT`（=OS5）/ `SM_LEFT`（=OS1）/ `SM_RIGHT`（=OS8）/ `SM_SIDE` / `SM_ENEMY` で判定する。
  角度は `os_angle_deg[]`（-90 / 0 / +90。平均は 0・±45・±90 のどれか）。
- 正面は1個なので、押しは直進（左右の寄りで舵は取らない）。真横で見えたらその側へピボットして正面に入れる（`capture_front()`、上限 `capture_side_ms`）。左右の真横が両方なら正面の先にいるとみなしてそのまま押す。
- 正面が見えている間は、真横の反応（三枚刃の刃・旗）では曲げない（`center_lock()` / `blade3_forward_interception()` / `uc_body_center()` / `ftCenter()`）。
- Retry の空き側は、押し合いの間に真横の反応が少なかった側。同じなら左右交互。
- 前方白線センサー FRS(PD2)/FLS(PD3) は外部割り込み（INT2/INT3）で即座に高速バック（`FRONT_LINE_BACK_MS`=100ms）へ入り、その後 `After_line_detection()` で反対側へ `FRONT_LINE_TURN_MS`=`TURN90` 振り返る（右前→左、左前→右）。
- 後方の白線センサーはない（外した）。バック（Retry前・`back()`・旗の釣り判定）はどれも時間で止まる。
- RC受信機のパルス幅は INT6/INT7 で計測し、起動後に最初に受信した値をチャンネルごとの中立値として学習する
  （`rc_left_center` / `rc_right_center`、burst_taikai と同じ方式）。

### モーター制御
Timer3（Phase Correct PWM, 20kHz）で PE2-PE5 を駆動。`motor_drive_allowed()`
（`safety_ok && sys_state == SYS_RUN`）を満たさない限り `motorA_set()`/`motorB_set()` は実際には駆動しない。

### 時間指定の基本動作（`forward` / `left` / `right` / `back` / `pivot_*` / `spin_*` / `arc_ms`）
呼び出し側は時間(ms)だけ指定し、速度は `fwd/left/right/back/pivot_spd_L/R`。回転方向を逆にする車輪だけ、`motorA_set()`/`motorB_set()` の中で切り替え前にPWMを約200µs抜く（`REVERSE_FREE_US`。逆起電力・電流ピーク対策。同じ向きの継続・起動・停止では待たない）。各動作関数から `free_200us()` は呼ばない。
待ちは `responsive_motion_wait_ms()` が1msごとに白線・stop・敵を見る。末尾で brake しない。
`back()` だけは、正面（OS5）に見えたら今までどおり中断して反応し、真横で見えた時は後退を最後まで続けて直後にその方向へ向き直る（`motion_side_defer` / `motion_side_mask`）。

### 敵タイプ別オートモード
`EnemyType`（NORMAL/BLADE3/FAST/FLAG/HEAVY/MIRROR）ごとに `enemy_profiles[]`（センサーの見方・捕捉方式）を持ち、
`auto_mode()` が `auto_mode_normal()` 等へディスパッチする。正面で捕らえた後は `forward_interception()` で白線まで押し、
5秒押し合いが続いたら `retry_pending` を立てて抜け、`auto_mode()` の入口で Retry する（押しの中から直接呼ばない）。
`auto_mode_fast` / `auto_mode_heavy` は通常捕捉へのフォールバック（雛形）。

### U字カーブ初動（4: `Left_U_curve` / 8: `Right_U_curve`、`u_curve()`）
全機種共通の「横から攻める」初動。名前の側へ振り出し（`UC_OUT_MS`）→ 反対側へ弧で回り込む（`UC_ARC_MS`）。
スタートで向かい合っていても弧を走り終えるまで押しに入らない（`motion_blind`）。
三枚刃・旗だけ、スタート時に本体の中心を割り出して（`uc_body_center()`: 正面が見えていれば0°、見えなければ真横の側±90°、両側なら0°）
`UC_ALIGN_MIN_DEG` より外れていれば先に中心へ `TURN90` 向き直り、回り込んだ後は中心へ補正する
（三枚刃=`rush_reacquire_pending` → `center_lock()`、旗=`ft_loop()` の `FS_FACE`）。

### 旗マシン対策（`ft_*`）
旗（SW4）を選んだ時だけ、初動から最後まで `ft_begin()` / `ft_loop()` の状態機械（`FS_*`）で動く（以前の `flag_capture()` 方式と `FLAG_TACTICS_V2` は削除した）。
- 戦略番号 0/1/2/3/5/6/7 は旗専用の初動（3/7 はクロッカス用の「スタートでかわす」: 斜め前へ `FT_DODGE_OUT_MS` 外れてから、通り過ぎた相手の側へ振り向く）。1/5 は NORISK 用の「かわして迎え撃つ」（3/7 と同じかわし方の後、`ftHold` で見失っても `search()` に入らず、その場で回って探す）。4/8（U_curve）と 9（Rush）は全機種共通の初動を実行し、終わるか敵を捉えたら自動へ。
- `ft_loop()` はブロックしない。白線・stop・PB0 は `loop()` 側の既存処理が担当し、白線処理後は `ft_line_evt` で仕切り直す。
- 旗の間は `enemy_react()` 系の捕捉・`forward_interception()`・Retry は使わない。
- 旗のセンサー番号は OS 番号と同じ（`ft_readOpp()`）。つないでいるのは 1（左90°）・5（正面）・8（右90°）だけ。正面判定は `ftFront()` = 5。
- 振り向き（`FS_TURN_TO`）は真横に反応した側へその場で90°回る。時間は固定旋回表の `TURN90`、速さは `FT_TURN_SPEED`。
- 見失った時（向き直り `FS_FACE` でセンサー1〜8のどれにも反応がない）は、`auto_mode_flag()` が他の敵種別と同じ `search()` に入る。探索中は `ft_search_active` でどれかが反応した時点で打ち切り、`ft_loop()` へ戻す。
- 本体の中心は `ftCenter()`（正面5が見えていれば0°、見えなければ真横の側±90°、左右両方なら旗の間=0°）。`FS_FACE` はこの中心へ振り向き、中心が `FT_CENTER_STRAIGHT_DEG` 以内なら `FS_PROBE` で前へ出て正面センサーで本体を探す。押しは全速の直進（真横の反応では曲げない）。真横だけで振り向く時は `FT_WIDE_CONF_TK` 待つ。
- 釣り判定のバック（`FS_BAIT_BACK`）は `FT_BAIT_BACK_MS` で必ず止めて `FS_BAIT_IN` へ（後ろの白線センサーはない）。

### タクトスイッチによるSafety前モード選択（`mode_selection_task()`）
1. SW1〜6長押し(700ms): 敵種別選択（通常/三枚刃/高速型/旗/重量型/鏡面型）
2. 同じSWの短押し回数で初期動作 0〜9 を選択（7セグ表示）、同じSWの長押しで確定
3. SW1+SW6同時押し: 敵種別選択へ戻る

### LED状態
`led_state`（`LedState` enum）と `led_task()` のみでRGB LEDを一元管理する。状態遷移ロジックは
`update_led_state_by_flow()` に集約されている。7セグ表示は `showDigit()` で safety受信確認等に使用。

## 未実装 / TODO（コード内コメント "やること" より）

- 白線センサーの実機動作確認
- RC受信機（PE6/PE7）の実機確認
- `self_radio_assist_task()` への自ラジ自動介入の実装（現在は常に何もしない雛形）
- `auto_mode_fast` / `auto_mode_heavy` の専用戦術の作り込み
- 初動 1〜9 は全部実装済み（時間・角度は仮の値）。3/7（`Left_V_curve` / `Right_V_curve`）は 名前の側へ `TURN45` → `forward(ftT(VC_OUT_MS))` → 反対側へ `TURN90` → `forward(ftT(VC_IN_MS))` → auto。1/5（`Left_back` / `Right_back`）は `pivot_right/left(SIDE_BACK_TURN_MS=TURN45)`（名前と反対側へ向く）→ `back(ftT(SIDE_BACK_MS))` で名前の側の後方へ下がる（値は仮）。2/6（`Left_charge` / `Right_charge`）は `pivot_left/right(CHARGE_TURN_MS=TURN45)` → `forward(ftT(CHARGE_MS))`（値は仮）。旗では 0〜3・5〜7 に旗専用の初動がある
- 旗対策のパラメータ（`FT_*`）はすべて仮の値。実機で測って調整する
