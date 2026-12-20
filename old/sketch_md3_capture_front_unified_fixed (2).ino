// Atmega64_MD3 program Ver.1.1 (DIP/RC: sketch_md3_DIP_RC_burst_reference.ino から移植)

// LED enum
// 電源ON/タクト選択中: RGB消灯
// yoiboshi受信後/PB0待ち: 赤高速点滅
// PB0 HIGH/RUN中: 青点灯
// stop受信/RUN後PB0 LOW: 赤高速点滅
// タクト操作開始: RGB消灯

// 安全フロー:
// 1. タクトスイッチで選択
//    段階1: SW1〜SW6 長押し(700ms) → 敵種別を選択。対応LED点灯
//           SW1:通常 SW2:三枚刃 SW3:高速型 SW4:旗 SW5:重量型 SW6:鏡面型
//    段階2: 段階1で長押ししたSWだけで操作。短押し回数で初期動作 0〜9 を選択
//           (7セグ表示, 0から開始, 9の次は0)
//           同じSWの長押しで確定 → 敵種別LEDが250ms周期で点滅
// 2. yoiboshi受信でsafety解除
// 3. PB0 HIGH待ち
// 4. 動作開始
// 5. stop受信 または RUN中PB0 LOW で emergency_stop()
// 6. 戦略選択の最初へ戻る


/*やること*/
//白線センサーの動作確認
//センサーの動作確認
//First actionの実現
//センサーの値からauto_modeの実
//戦術
/*
戦闘プログラムAuto_mode
敵によってプログラムを変える
  　通常_待ち、攪乱
  三枚刃_横からの攻撃、回り込み
  高速型_待ち、攪乱
  　　旗_横のセンサーを確認して中心を割り出す、センサーオフ、待ち
  重量型_全方向からトライ
  鏡面型_反応次第突進、センサーオフ、待ち

void Anti_Normal();
void Anti_Blade3();
void Anti_Fast();
void Anti_Flag();
void Anti_Heavy();
void Anti_mirror();
*/

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdbool.h>
#include <string.h>

/* ===================== 関数プロトタイプ宣言 =====================*/

/* ---- 共通ユーティリティ / System ---- */
static inline void delay_ms(uint16_t ms);
static inline uint8_t read_start_pb0(void);
static inline uint8_t dip_on(uint8_t bit);
static inline void dip_capture_boot(void);
static inline uint8_t front_line_active(uint8_t bit);
static inline void force_motor_stop_raw(void);
static inline void rc_receiver_init(void);
static inline void rc_receiver_reset(void);
static inline int8_t rc_channel_command(uint16_t pulse, uint16_t center, uint8_t reverse);
static inline uint8_t self_radio_assist_task(void);
static inline void rc_mode_task(void);
static inline void handle_safety_message(const char *msg);
void uart_init(void);
void updateSwitchStates(void);
static inline void disable_jtag_runtime(void);
static inline void io_init(void);
void setup(void);
void loop(void);

/* ---- RGB LED / LED state ---- */
static inline void rgb_red(void);
static inline void rgb_green(void);
static inline void rgb_blue(void);
static inline void rgb_off(void);
static inline void led_blink_reset(void);
static inline void led_set_state(uint8_t s);
static inline void led_task(void);
static inline void led_self_test_once(void);
static inline void update_led_state_by_flow(void);

/* ---- 7セグ表示（現在コード内に残っている関数） ---- */
void shiftOut595(uint8_t data);
void showDigit(uint8_t d);
static inline void seg_blank(void);

/* ---- PWM / Motor ---- */
static inline void pwm3_set_freq_khz(uint16_t khz);
static inline uint16_t duty_from_u8(uint8_t v);
static inline void pwm_init(void);
static inline uint8_t motor_drive_allowed(void);
static inline void motorA_set(uint8_t forward, uint8_t spd);
static inline void motorB_set(uint8_t forward, uint8_t spd);
void brake(void);

/* ---- 時間指定モーション / Free / OS反応 ---- */
static inline void free_motor_us(uint16_t us);
static inline void free_200us(void);
static inline void motion_enemy_latch_clear(void);
static inline uint8_t motion_should_abort(void);
static inline void front_tracking_drive(uint16_t m);
static inline void forward_interception(void);
static inline void retry_back(uint16_t ms);
static inline void Retry(uint8_t open_left);
static inline void blade3_front_reposition(uint16_t m);
static inline void blade3_forward_interception(void);
static inline uint8_t capture_front(uint16_t first_mask);
static inline void enemy_react(void);
static inline uint8_t responsive_motion_wait_ms(uint16_t ms);
static inline void forward(uint16_t ms);
static inline void left(uint16_t ms);
static inline void right(uint16_t ms);
static inline void back(uint16_t ms);
static inline void pivot_left(uint16_t ms);
static inline void pivot_right(uint16_t ms);
static inline void spin_left(uint16_t ms);
static inline void spin_right(uint16_t ms);
static inline void arc_ms(uint8_t spdL, uint8_t spdR, uint16_t ms);
static inline void brake(uint16_t ms);

/* ---- 非常停止 / 白線割り込み ---- */
static inline void emergency_stop(void);
static inline void edge_int_init(void);
static inline void After_line_detection(void);
static inline uint8_t brs_on(void);
static inline uint8_t bls_on(void);
static inline void escape_from_brs_rear_line(void);
static inline void escape_from_bls_rear_line(void);
static inline void escape_from_both_rear_line(void);
static inline uint8_t handle_rear_line_polling(void);

/* ---- センサー / OSポーリング ---- */
static inline void sensors_init(void);
static inline uint16_t sensor_mask_read_fast(void);
static inline void sensor_update(void);
static inline uint8_t pre_front_sensor_detected(void);
static inline uint8_t enemy_detected_raw(void);

/* ---- 探索 ---- */
static inline void search(void);

/* ---- 複合モーション / Auto mode / 戦略 ---- */
static inline void kunoji_right(void);
static inline void kunoji_left_ms(void);
static inline void konoji_right(void);
static inline void konoji_left_ms(void);
static inline void fast_center_attack_ms(void);
static inline void shake_search_ms(void);
void auto_mode(void);
void auto_mode_normal(void);
void auto_mode_blade3(void);
void auto_mode_fast(void);
void auto_mode_flag(void);
void auto_mode_heavy(void);
void auto_mode_mirror(void);
void Anti_Normal(void);
void Anti_Fast(void);
void Anti_Blade3(void);
void Anti_Flag(void);
void Anti_Heavy(void);
void Anti_mirror(void);

/* ---- 初期動作 / モード選択 ---- */
void Auto_wait(void);
void Left_back(void);
void Left_charge(void);
void Left_V_curve(void);
void Left_U_curve(void);
void Right_back(void);
void Right_charge(void);
void Right_V_curve(void);
void Right_U_curve(void);
void Rush(void);
static inline uint8_t switch_pressed_index(uint8_t idx);
static inline uint8_t any_switch_pressed(void);
static inline void mode_led_set(uint8_t idx, uint8_t on);
static inline void mode_led_all_off(void);
static inline void mode_led_show_solid(uint8_t idx);
static inline void mode_led_show_blink(uint8_t idx);
static inline uint8_t sw1_sw6_same_pressed(void);
static inline void mode_selection_reset(void);
static inline void mode_selection_task(void);

/* ---- 先に参照するグローバル変数 ---- */
extern volatile uint8_t back_active;
static inline uint8_t motion_latch_handle(void);
static inline void uart_feedback_task(void);


/* ===================== ピン定義 ===================== */
int buzzerPin = 38;

#define SER   PB6
#define RCLK  PB7
#define SRCLK PG3
#define SRCLR PG4

#define BUTTON PD5

/* ===================== 対物センサー名定義 =====================*/
#define OS1  PF0  // 左90°
#define OS2  PF1  // 左60°
#define OS3  PF2  // 左30°
#define OS4  PF3  // 正面左側 (約-10°) Keyence PZ-G41N 赤色LED
#define OS5  PF4  // 正面             MISUMI レーザーTOF
#define OS6  PF5  // 正面右側 (約+10°) Omron 赤外線光電
// OS4/OS5/OS6 以外は Keyence PZ-G41N(赤色LED)。すべてNPN出力→フォトカプラ(TLP291)経由でLOW=検出。
#define OS7  PF6  // 右30°
#define OS8  PF7  // 右60°
#define OS9  PA0  // 右90°
#define OS10 PA1  // 予備
#define SENSOR_COUNT 10

/* ===================== 対物センサー 高速判定ビットマスク =====================
   PF0〜PF7はPINFを1回、PA0/PA1はPINAを1回だけ読んで sensor_mask にまとめる。
   LOW=検出。if文側は SM_FRONT / SM_LEFT / SM_RIGHT のように意味名で判定する。
*/
#define SM_OS1   (1U << 0)  // OS1  左90°
#define SM_OS2   (1U << 1)  // OS2  左60°
#define SM_OS3   (1U << 2)  // OS3  左30°
#define SM_OS4   (1U << 3)  // OS4  正面左側
#define SM_OS5   (1U << 4)  // OS5  正面
#define SM_OS6   (1U << 5)  // OS6  正面右側
#define SM_OS7   (1U << 6)  // OS7  右30°
#define SM_OS8   (1U << 7)  // OS8  右60°
#define SM_OS9   (1U << 8)  // OS9  右90°
#define SM_OS10  (1U << 9)  // OS10 予備

#define SM_FRONT       (SM_OS4 | SM_OS5 | SM_OS6)
#define SM_LEFT_NEAR   (SM_OS3)
#define SM_LEFT_WIDE   (SM_OS1 | SM_OS2)
#define SM_RIGHT_NEAR  (SM_OS7)
#define SM_RIGHT_WIDE  (SM_OS8 | SM_OS9)
#define SM_ENEMY       (SM_OS1 | SM_OS2 | SM_OS3 | SM_OS4 | SM_OS5 | SM_OS6 | SM_OS7 | SM_OS8 | SM_OS9)

/* ===================== 白線センサー名定義 =====================
   FRS/FLSは外部割り込み。BRS/BLSは割り込みではなく通常ポーリング。
   すべて内部プルアップ、LOW=白線検知として扱う。
*/
#define FRS_BIT PD2  // 右前白線センサー / INT2
#define FLS_BIT PD3  // 左前白線センサー / INT3
#define BRS_BIT PE7  // PB4=OFF: 右後ろ白線 / PB4=ON: RC CH_B = 右モータ
#define BLS_BIT PE6  // PB4=OFF: 左後ろ白線 / PB4=ON: RC CH_A = 左モータ
#define REAR_LINE_FORWARD_MS 10U// 後ろ白線センサー復帰の前進ms
#define REAR_LINE_MS 5U// 後ろ白線センサー復帰の左右回転ms
#define FRONT_LINE_BACK_MS 100UL// 前白線センサー割り込み後高速バック時間ms
#define FRONT_LINE_TURN_MS 4U// 前白線センサー復帰後の振り返り時間ms

/* 固定モーション中にOSセンサーへ反応する設定 */
#define MOTION_POLL_STEP_MS     1U
#define ENEMY_REACT_STEP_MS     12U
#define ENEMY_REACT_TURN_MS     16U
#define ENEMY_REACT_ATTACK_MS   18U
#define ENEMY_ATTACK_LIMIT_MS  350U  // 正面捕捉後、最大で前進追撃する時間
// ENEMY_LOST_CONFIRM_MS / CAPTURE_* / NEAR_TRIM_SLOW_SPD は敵種別プロファイル表へ移動
#define SEARCH_LIMIT 80U //探し続けると回転し続けるためタイムリミット

/* 最短捕捉用。30°は短時間の弧旋回、60°/90°はピボットで正面3センサへ入れる。 */
#define FRONT_TRIM_SLOW_SPD   210U   // 正面追撃中、片側だけ少し落として中心へ寄せる速度

/* 通常用。OS5単独ではなく、OS4/OS5/OS6の正面帯滞在時間で斜め化する。 */
#define NORMAL_WIDE_FRONT_LOCK_MS      35U  // OS4+OS6同時など幅広く見えた時の斜め化時間
#define NORMAL_FRONT_LOCK_MS           60U  // 通常の正面帯継続時の斜め化時間
#define NORMAL_FRONT_REPOSITION_MS     18U  // 斜め姿勢を作る時間
#define RETRY_MS         4000U  // 正面帯で押し合いが続いた時にRetryへ入る時間
#define RETRY_BACK_MS           90U  // Retry前に一度バックして刃/正面を外す時間

/* 三枚刃用。正面帯に居続けたら、押し合いを避けてコの字へ逃がす。 */
#define BLADE3_ATTACK_LIMIT_MS       120U  // 三枚刃用の正面追撃上限
#define BLADE3_WIDE_FRONT_LOCK_MS     20U  // OS4+OS6同時など幅広く見えた時の斜め化時間
#define BLADE3_FRONT_LOCK_MS          40U  // 通常の正面帯継続時の斜め化時間
#define BLADE3_RELOCK_DEG             35U  // 追撃中に中心がこれ以上ずれたら振り直す[deg]

/* 中心追従の舵。ずれ1°あたり内輪を何段落とすか、内輪の下限速度。 */
#define CENTER_TRIM_PER_DEG            3U
#define CENTER_TRIM_MIN_SPD          120U


/* ===================== 共通ユーティリティ ===================== */
static inline void delay_ms(uint16_t ms) {
  delay(ms);
}

/* ===================== UART Safety ===================== */
#define UART_BAUD 115200UL
volatile char uart_buffer[16];
volatile uint8_t uart_index = 0;
volatile bool safety_ok = false;
volatile bool stop_requested = false;
static volatile uint8_t stop_blink_latch = 0;

// [修正] UART受信の表示/音はISRでは行わず、イベントフラグだけ立てて loop 側で処理する。
static volatile uint8_t uart_evt_rx = 0;        // 何か1文字受信した
static volatile uint8_t uart_evt_yoiboshi = 0;  // yoiboshi受信
static volatile uint8_t uart_evt_stop = 0;      // stop受信

/* ===================== System state / Start module ===================== */
typedef enum {
  SYS_SELECT_ENEMY,
  SYS_SELECT_ACTION,
  SYS_WAIT_SAFETY,
  SYS_READY,
  SYS_RUN
} SystemState;

static volatile SystemState sys_state = SYS_SELECT_ENEMY;
static uint8_t pb0_start_armed = 0;
static uint8_t run_first_done = 0;

static inline uint8_t read_start_pb0(void) {
  return (PINB & (1 << PB0)) ? 1 : 0;
}

/* ===================== DIP switch =====================
   内部PULLUP使用のため、DIP ON=GNDへ短絡=LOW とする。
   PB2: 白線センサ論理反転
   PB3: 対物センサOFF
   PB4: ラジコン系モード要求
        - PB4=ON, PB3=OFF : 自ラジ（現段階では通常RCと同じ。将来自動介入を追加する雛形のみ）
        - PB4=ON, PB3=ON  : 通常ラジコン（RC操作のみ。対物センサOFF）
   PB5: 予備
   PB2/PB3/PB4/PB5は独立したビットとして扱い、複数ONを許可する。
   例: PB2+PB4 ON = 白線反転 + 自ラジ（現在はRC操作のみ）。
       PB3+PB4 ON = 通常ラジコン（対物OFF）。
   起動後のDIP変更ではモードを変えず、電源再投入時に再読込する。
*/
static uint8_t dip_line_invert = 0;
static uint8_t dip_sensor_off = 0;
static uint8_t dip_rc_request = 0;
static uint8_t dip_spare = 0;
static uint8_t radio_mode = 0;

/* ===================== RC受信機入力 =====================
   burst_taikai.ino のラジコン操作方式を基準にする。
   PB4=ONのとき、後方白線端子をRC受信機入力へ切り替える。
     PE6 (旧BLS) = RC CH_A = 左モータを直接操作
     PE7 (旧BRS) = RC CH_B = 右モータを直接操作

   起動後に各CHで最初に受信した有効パルスを中立値として記憶する。
   中立+SWINGより大きい = 前進、中立-SWINGより小さい = 後退、±SWING以内 = 停止。
   速度比例制御やステア/スロットルの差動ミキシングは行わず、左右独立の全速3値制御。
   INT6/INT7をany-changeで使いパルス幅を micros() [us] で測定する。
   PB4=OFFではINT6/INT7を使わず、PE6/PE7は従来どおりBLS/BRS。

   [移植時の変更] 単位を us に換算
   参考コードの値 5050 / 3750 / 2450 / 25 は burst_taikai のタイマカウント値
   (1カウント=0.4us と見ると 2020 / 1500 / 980 / 10 us = 標準的なRCパルス)。
   micros() は us 単位なので、そのままでは通常のRCパルス(約1000〜2000us)が
   すべて範囲外として捨てられ、RCが一切動かない。ここでは us に換算した値を使う。
     参考コード: MAX 5050 / STOP 3750 / MIN 2450 / SWING 25
     換算後   : MAX 2020 / STOP 1500 / MIN  980 / SWING 10 → 30に拡大
   SWINGは micros()の分解能(4us)と他の割り込みによる数usの揺れで
   中立付近がピクつかないよう30usにしている。
*/
#define RC_CH_MAX_LIMIT_US      2020U
#define RC_CH_STOP_FALLBACK_US  1500U
#define RC_CH_MIN_LIMIT_US       980U
#define RC_SWING_US               30U  // 中立±30usを停止帯(換算値10usから拡大: micros()分解能4us+割り込み揺れ対策)
#define RC_SIGNAL_TIMEOUT_US  100000UL

// 実機で前後が逆なら該当CHだけ1にする。
#define RC_LEFT_REVERSE   0
#define RC_RIGHT_REVERSE  0

static volatile uint32_t rc_pe6_rise_us = 0;
static volatile uint32_t rc_pe7_rise_us = 0;
static volatile uint16_t rc_left_pulse = RC_CH_STOP_FALLBACK_US;
static volatile uint16_t rc_right_pulse = RC_CH_STOP_FALLBACK_US;
static volatile uint32_t rc_left_update_us = 0;
static volatile uint32_t rc_right_update_us = 0;
static volatile uint16_t rc_left_center = RC_CH_STOP_FALLBACK_US;
static volatile uint16_t rc_right_center = RC_CH_STOP_FALLBACK_US;
static volatile uint8_t rc_left_center_valid = 0;
static volatile uint8_t rc_right_center_valid = 0;

static inline uint8_t dip_on(uint8_t bit) {
  return ((PINB & (1 << bit)) == 0) ? 1 : 0;
}

static inline void dip_capture_boot(void) {
  // PULLUPが安定するまで少し待ってから1回だけ読む。
  delay_ms(5);
  dip_line_invert = dip_on(PB2);
  dip_sensor_off  = dip_on(PB3);
  dip_rc_request  = dip_on(PB4);
  dip_spare       = dip_on(PB5);

  // 各DIPは独立。PB4がONならラジコン系モード。
  // PB3=OFFなら「自ラジ」。ただし現段階は自動介入未実装で、通常RCと同じ走行。
  // PB3=ONなら対物センサOFFの「通常ラジコン」。
  radio_mode = dip_rc_request ? 1 : 0;
}

// 前白線センサ(FRS/FLS)が白線を見ているか。PB2で論理反転。
static inline uint8_t front_line_active(uint8_t bit) {
  const uint8_t raw_low = ((PIND & (1 << bit)) == 0) ? 1 : 0;
  return dip_line_invert ? (raw_low ? 0 : 1) : raw_low;
}

/* ===================== RGB LED =====================
   共通アノード想定：LOWで点灯、HIGHで消灯。
   RGBは led_state と led_task() だけで一元管理する。
*/
static inline void rgb_red(void) {
  PORTA |= (1 << PA3) | (1 << PA4) | (1 << PA5);
  PORTA &= ~(1 << PA3);
}

static inline void rgb_green(void) {
  PORTA |= (1 << PA3) | (1 << PA4) | (1 << PA5);
  PORTA &= ~(1 << PA4);
}

static inline void rgb_blue(void) {
  PORTA |= (1 << PA3) | (1 << PA4) | (1 << PA5);
  PORTA &= ~(1 << PA5);
}

static inline void rgb_off(void) {
  PORTA |= (1 << PA3) | (1 << PA4) | (1 << PA5);
}

/* ===================== LED state enum ===================== */
typedef enum {
  LED_GREEN,
  LED_GREEN_BLINK,
  LED_BLUE,
  LED_RED_BLINK_FAST,
  LED_OFF
} LedState;

#define LED_BLINK_INTERVAL_FAST_MS 100UL
#define LED_GREEN_BLINK_INTERVAL_MS 150UL

static volatile uint8_t led_state = LED_OFF;
static uint32_t led_blink_next_ms = 0;
static uint8_t led_blink_phase = 0;

static inline void led_blink_reset(void) {
  led_blink_next_ms = 0;
  led_blink_phase = 0;
}

static inline void led_set_state(uint8_t s) {
  if (led_state != s) {
    led_state = s;
    led_blink_reset();
  }
}

static inline void led_task(void) {
  switch ((LedState)led_state) {
    case LED_GREEN:
      rgb_green();
      break;

    case LED_GREEN_BLINK:
      if ((int32_t)(millis() - led_blink_next_ms) >= 0) {
        led_blink_next_ms = millis() + LED_GREEN_BLINK_INTERVAL_MS;
        led_blink_phase ^= 1;
        if (led_blink_phase) rgb_green();
        else rgb_off();
      }
      break;

    case LED_BLUE:
      rgb_blue();
      break;

    case LED_RED_BLINK_FAST:
      if ((int32_t)(millis() - led_blink_next_ms) >= 0) {
        led_blink_next_ms = millis() + LED_BLINK_INTERVAL_FAST_MS;
        led_blink_phase ^= 1;
        if (led_blink_phase) rgb_red();
        else rgb_off();
      }
      break;

    case LED_OFF:
    default:
      rgb_off();
      break;
  }
}

/* ===================== LED/UART切り分け用 =====================
   電源投入直後に 赤→青→消灯 を出して、RGBの赤/青配線が生きているか確認する。
   yoiboshi受信時: 短い高音(7セグは選択番号のまま)
   stop受信時    : 低音(7セグ・LED1〜6は消灯して段階1へ)
*/
static inline void led_self_test_once(void) {
  rgb_red();
  delay_ms(250);
  rgb_blue();
  delay_ms(250);
  rgb_off();
}

static inline void update_led_state_by_flow(void) {
  // LED仕様:
  // 電源ON/タクト選択中        : RGB消灯
  // yoiboshi受信後/PB0待ち     : 赤高速点滅
  // PB0 HIGH/RUN中             : 青点灯
  // stop受信/RUN後PB0 LOW      : 赤高速点滅
  // タクト操作開始             : RGB消灯

  if (stop_blink_latch) {
    led_set_state(LED_RED_BLINK_FAST);
    return;
  }

  // Safety成立後にPB0 HIGH、またはRUN中なら青。
  // 注意: safety_ok=falseの状態ではPB0 HIGHだけでは青にしない。
  // Safety前のPB0 HIGHでは青にしない。
  if (sys_state == SYS_RUN || (safety_ok && read_start_pb0())) {
    led_set_state(LED_BLUE);
    return;
  }

  if (safety_ok) {
    led_set_state(LED_RED_BLINK_FAST);
    return;
  }

  // Safety解除前は、前3つの対物センサー(OS4/OS5/OS6)に反応があれば
  // RGBを緑点滅にする。表示だけで、モータは絶対に動かさない。
  if ((sys_state == SYS_SELECT_ENEMY || sys_state == SYS_SELECT_ACTION || sys_state == SYS_WAIT_SAFETY || sys_state == SYS_READY)
      && pre_front_sensor_detected()) {
    led_set_state(LED_GREEN_BLINK);
    return;
  }

  led_set_state(LED_OFF);
}

static inline void force_motor_stop_raw(void) {//モーターロック
  TCCR3A &= ~((1 << COM3A1) | (1 << COM3B1));
  OCR3A = 0;
  OCR3B = 0;
}

static inline void emergency_stop(void);

// ISRから呼ばれる。状態フラグの更新だけを行い、表示・音は一切しない。
// stop_requested はISRで即立てるので、モーション中のループは次の1msで止まる。
static inline void handle_safety_message(const char *msg) {
  // RC走行指令はPE6/PE7の受信機だけから受ける。UARTはyoiboshi/stopの安全系専用。
  if (strcmp(msg, "yoiboshi") == 0) {
    safety_ok = true;
    stop_requested = false;
    stop_blink_latch = 0;
    rc_receiver_reset();
    uart_evt_yoiboshi = 1;
    return;
  }

  if (strcmp(msg, "stop") == 0) {
    stop_requested = true;
    stop_blink_latch = 1;
    rc_receiver_reset();
    uart_evt_stop = 1;
    return;
  }
}

// loop側で呼ぶ受信フィードバック(7セグ/ブザー)。
// LEDは update_led_state_by_flow() が safety_ok / stop_blink_latch から決めるのでここでは触らない。
static inline void uart_feedback_task(void) {
  uint8_t rx, yoi, stp;
  const uint8_t sreg = SREG;
  cli();
  rx  = uart_evt_rx;       uart_evt_rx = 0;
  yoi = uart_evt_yoiboshi; uart_evt_yoiboshi = 0;
  stp = uart_evt_stop;     uart_evt_stop = 0;
  SREG = sreg;

  // 7セグは選択した戦略番号を表示し続けるため、受信では書き換えない(音のみ)。
  // stop後は emergency_stop() で7セグ消灯・LED消灯して段階1に戻る。
  if (stp) {
    tone(buzzerPin, 500, 120);
    return;
  }

  if (yoi) {
    tone(buzzerPin, 1800, 80);
    return;
  }

  if (rx) {
    // 1文字でも受信した確認音(コマンド以外)
    tone(buzzerPin, 2000, 30);
  }
}

/* ===================== RC receiver decoder ===================== */
static inline void rc_receiver_reset(void) {
  uint8_t sreg = SREG;
  cli();
  rc_pe6_rise_us = 0;
  rc_pe7_rise_us = 0;
  rc_left_pulse = rc_left_center_valid ? rc_left_center : RC_CH_STOP_FALLBACK_US;
  rc_right_pulse = rc_right_center_valid ? rc_right_center : RC_CH_STOP_FALLBACK_US;
  rc_left_update_us = 0;
  rc_right_update_us = 0;
  // 中立学習値はstop/yoiboshiでは消さない。電源投入後に最初に得た値を保持する。
  SREG = sreg;
}

static inline void rc_receiver_init(void) {
  // PE6/PE7は常に入力。PB4=OFFではBLS/BRS用PULLUP、
  // PB4=ONではRC受信機出力を接続するため内部PULLUPを切る。
  DDRE &= ~((1 << PE6) | (1 << PE7));

  EIMSK &= ~((1 << INT6) | (1 << INT7));

  if (!radio_mode) {
    PORTE |= (1 << PE6) | (1 << PE7);
    return;
  }

  PORTE &= ~((1 << PE6) | (1 << PE7));
  rc_receiver_reset();

  // INT6/INT7: any logical change (ISCx1=0, ISCx0=1)
  EICRB &= ~((1 << ISC61) | (1 << ISC60) | (1 << ISC71) | (1 << ISC70));
  EICRB |= (1 << ISC60) | (1 << ISC70);

  // 古い割り込みフラグを消してから有効化。
  EIFR = (1 << INTF6) | (1 << INTF7);
  EIMSK |= (1 << INT6) | (1 << INT7);
}

ISR(INT6_vect) {  // PE6 = RC CH_A = 左モータ (PB4=ON時)
  if (!radio_mode) return;

  const uint32_t now = micros();
  if (PINE & (1 << PE6)) {
    rc_pe6_rise_us = now;
  } else {
    const uint32_t width = now - rc_pe6_rise_us;
    if (width >= RC_CH_MIN_LIMIT_US && width <= RC_CH_MAX_LIMIT_US) {
      rc_left_pulse = (uint16_t)width;
      rc_left_update_us = now;
      // burst_taikai の ch_a_stop と同じ考え方。起動後の最初の有効値を中立として固定。
      if (!rc_left_center_valid) {
        rc_left_center = (uint16_t)width;
        rc_left_center_valid = 1;
      }
    }
  }
}

ISR(INT7_vect) {  // PE7 = RC CH_B = 右モータ (PB4=ON時)
  if (!radio_mode) return;

  const uint32_t now = micros();
  if (PINE & (1 << PE7)) {
    rc_pe7_rise_us = now;
  } else {
    const uint32_t width = now - rc_pe7_rise_us;
    if (width >= RC_CH_MIN_LIMIT_US && width <= RC_CH_MAX_LIMIT_US) {
      rc_right_pulse = (uint16_t)width;
      rc_right_update_us = now;
      // burst_taikai の ch_b_stop と同じ考え方。起動後の最初の有効値を中立として固定。
      if (!rc_right_center_valid) {
        rc_right_center = (uint16_t)width;
        rc_right_center_valid = 1;
      }
    }
  }
}

// 戻り値: +1=前進, 0=停止, -1=後退。
// burst_taikai と同じく、中立±SWINGの停止帯だけで3値判定する。
static inline int8_t rc_channel_command(uint16_t pulse, uint16_t center, uint8_t reverse) {
  int8_t cmd = 0;

  if (pulse > (uint16_t)(center + RC_SWING_US)) {
    cmd = 1;
  } else if (pulse + RC_SWING_US < center) {
    cmd = -1;
  }

  return reverse ? -cmd : cmd;
}

/* ===================== URAT受信関連 ===================== */
void uart_init(void) {//UART
  // NanoC6側 Serial1.begin(115200) に合わせる。
  // 16MHz/115200bpsではU2X0=1の方が誤差が小さい。
  uint16_t ubrr = (F_CPU / 8UL / UART_BAUD) - 1;
  UCSR0A = (1 << U2X0);
  UBRR0H = (uint8_t)(ubrr >> 8);
  UBRR0L = (uint8_t)ubrr;
  UCSR0B = (1 << RXEN0) | (1 << RXCIE0);
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

ISR(USART0_RX_vect) {
  char c = UDR0;

  // 1文字でも受信した確認(音はloop側)
  uart_evt_rx = 1;

  if (c == '\r' || c == '\n') {
    if (uart_index > 0) {
      uart_buffer[uart_index] = '\0';
      handle_safety_message((const char*)uart_buffer);
      uart_index = 0;
      uart_buffer[0] = '\0';
    }
    return;
  }

  if (uart_index >= sizeof(uart_buffer) - 1) {
    uart_index = 0;
    uart_buffer[0] = '\0';
    return;
  }

  uart_buffer[uart_index++] = c;
  uart_buffer[uart_index] = '\0';

  if (strcmp((char*)uart_buffer, "yoiboshi") == 0) {
    handle_safety_message("yoiboshi");
    uart_index = 0;
    uart_buffer[0] = '\0';
    return;
  }

  if (strcmp((char*)uart_buffer, "stop") == 0) {
    handle_safety_message("stop");
    uart_index = 0;
    uart_buffer[0] = '\0';
    return;
  }
}

/* ===================== 7セグ表示 ===================== */
uint8_t currentDigit = 0;

const uint8_t patterns[] = {
  0b00111111,  // 0
  0b00000110,  // 1
  0b01011011,  // 2
  0b01001111,  // 3
  0b01100110,  // 4
  0b01101101,  // 5
  0b01111101,  // 6
  0b00000111,  // 7
  0b01111111,  // 8
  0b01101111   // 9
};

void shiftOut595(uint8_t data) {
  PORTG |= (1 << SRCLR);  // /SRCLR=High

  for (int i = 7; i >= 0; i--) {
    if (data & (1 << i)) PORTB |= (1 << SER);
    else                 PORTB &= ~(1 << SER);

    PORTG |= (1 << SRCLK);
    PORTG &= ~(1 << SRCLK);
  }

  PORTB |= (1 << RCLK);
  PORTB &= ~(1 << RCLK);
}

void showDigit(uint8_t d) {
  shiftOut595(patterns[d % 10]);
}

// 7セグ全消灯(段階1=初期動作選択中の表示)
static inline void seg_blank(void) {
  shiftOut595(0x00);
}

/* ===================== スイッチ状態 ===================== */
uint8_t SW1State = 0, prevSW1State = 0;
uint8_t SW2State = 0, prevSW2State = 0;
uint8_t SW3State = 0, prevSW3State = 0;
uint8_t SW4State = 0, prevSW4State = 0;
uint8_t SW5State = 0, prevSW5State = 0;
uint8_t SW6State = 0, prevSW6State = 0;

void updateSwitchStates() {
  SW1State = PIND & (1 << PD5);
  SW2State = PIND & (1 << PD7);
  SW3State = PING & (1 << PG1);
  SW4State = PINC & (1 << PC1);
  SW5State = PINC & (1 << PC3);
  SW6State = PINC & (1 << PC5);
}

/* ===================== JTAG無効 ===================== */
static inline void disable_jtag_runtime(void) {
  MCUCSR |= (1 << JTD);
  MCUCSR |= (1 << JTD);
}

/* ===================== IO初期化 ===================== */
static inline void io_init(void) {
  // PORTA: PA0/PA1入力PUP, PA3/PA4/PA5/PA6出力
  // RGBの誤点灯防止のため、出力化する前に消灯レベルを書き込む。
  // 共通アノード想定: PA3/PA4/PA5 をHIGHで消灯。
  PORTA = (1 << PA0) | (1 << PA1) | (1 << PA3) | (1 << PA4) | (1 << PA5);
  DDRA = (1 << PA3) | (1 << PA4) | (1 << PA5) | (1 << PA6);
  PORTA = (1 << PA0) | (1 << PA1);

  // PORTB: PB6/PB7=74HC595, PB2..PB5 PUP
  DDRB = (1 << PB6) | (1 << PB7);
  PORTB = (1 << PB0) | (1 << PB2) | (1 << PB3) | (1 << PB4) | (1 << PB5);

  // PORTC: PC0/PC2/PC4=LEDなど
  DDRC = (1 << PC0) | (1 << PC2) | (1 << PC4);
  PORTC = 0x00;

  // PORTD: PD2/PD3=割り込み入力PUP, PD4/PD6=出力, PD5/PD7=SW入力
  DDRD = (1 << PD4) | (1 << PD6);
  PORTD = (1 << PD2) | (1 << PD3);

  // PORTE: PE2..PE5=モータ。PE6/PE7はPB4=OFFならBLS/BRS、PB4=ONならRC受信機。
  // ここでは一旦PUP入力にし、dip_capture_boot()後のrc_receiver_init()で切替える。
  DDRE = (1 << PE2) | (1 << PE3) | (1 << PE4) | (1 << PE5);
  PORTE = (1 << PE6) | (1 << PE7);

  // PORTF: センサ入力PUP
  DDRF = 0x00;
  PORTF = 0xFF;

  // PORTG: 74HC595クロック類
  DDRG = (1 << PG0) | (1 << PG3) | (1 << PG4);
  PORTG = 0x00;
}

/* ===================== モーター制御 Timer3 / PE2..PE5 =====================
   左: PHASE_A=PE2, PWM_A=PE3(OC3A)
   右: PHASE_B=PE5, PWM_B=PE4(OC3B)
*/
#define PHASE_A_PORT PORTE
#define PHASE_A_BIT  PE2
#define PWM_A_BIT    PE3

#define PHASE_B_PORT PORTE
#define PHASE_B_BIT  PE5
#define PWM_B_BIT    PE4

static uint16_t g_pwm_top = 400;  // 20kHz相当
// duty計算用の係数 = top*256/255(切り上げ)。32bit割り算を毎回しないため周波数設定時に計算。
static uint16_t g_pwm_scale = 402;

static inline void pwm3_set_freq_khz(uint16_t khz) {
  if (khz < 1) khz = 1;
  if (khz > 40) khz = 40;

  uint32_t top = F_CPU / (uint32_t)(2000UL * khz);  // Phase Correct PWM
  if (top < 2) top = 2;
  if (top > 65535) top = 65535;

  g_pwm_top = (uint16_t)top;
  g_pwm_scale = (uint16_t)(((uint32_t)g_pwm_top * 256UL + 254UL) / 255UL);
  ICR3 = g_pwm_top;
}

// [変更] v*top/255 を 32bit割り算なしで計算(AVRで約40us → 約2us)。
// 以前は motorA_set()/motorB_set() の割り込み禁止区間の中で毎回32bit割り算をしていた。
static inline uint16_t duty_from_u8(uint8_t v) {
  const uint16_t d = (uint16_t)(((uint32_t)v * g_pwm_scale) >> 8);
  return (d > g_pwm_top) ? g_pwm_top : d;
}

static inline void pwm_init(void) {
  DDRE |= (1 << PHASE_A_BIT) | (1 << PWM_A_BIT) | (1 << PWM_B_BIT) | (1 << PHASE_B_BIT);

  TCCR3A = (1 << WGM31);
  TCCR3B = (1 << WGM33) | (1 << CS30);  // no prescaler
  OCR3A = 0;
  OCR3B = 0;
  TCCR3A &= ~((1 << COM3A1) | (1 << COM3B1));

  pwm3_set_freq_khz(20);
}

static inline uint8_t motor_drive_allowed(void) {
  // [修正] stop要求(PB0 LOW含む)が立った後は、loop()のemergency_stop()までの間も
  // モーターを再び回さない。
  return (safety_ok && sys_state == SYS_RUN && !stop_requested);
}

// [追加] RUN中の中断判定(非常停止を含む)。
// モーション・追撃・捕捉など、RUN中の1msループはすべてこれで中断を判定する。
// PB0(スタートモジュール)がLOWになったら、その場でモーターを止めて stop_requested を立てる。
// → 各ループが即return → loop()先頭で emergency_stop() → 段階1へ戻る。
// 戻り値: 1=中断する(stop要求 / safety解除 / RUN以外), 0=続行
static inline uint8_t run_abort_check(void) {
  if (sys_state == SYS_RUN && !read_start_pb0()) {
    const uint8_t sreg = SREG;
    cli();
    force_motor_stop_raw();   // 白線バック中でも非常停止を優先
    stop_requested = true;
    SREG = sreg;
  }
  return (stop_requested || !safety_ok || sys_state != SYS_RUN);
}

static inline void motorA_set(uint8_t forward, uint8_t spd) {
  // [修正] 白線バック保護
  // 判定〜レジスタ書き込みを割り込み禁止で一体化する。
  //  - 判定直後にINT2/INT3が入ってバックを上書きする競合を防ぐ
  //  - OCR3x(16bit)の書き込み途中にISRが割り込んで値が壊れるのを防ぐ
  // 白線バック中(back_active=1)はメイン側からのモーター操作をすべて無視する。
  // バックの開始・終了は ISR と After_line_detection() だけが行う。
  const uint16_t duty = duty_from_u8(spd);   // 割り込み禁止の外で計算
  const uint8_t sreg = SREG;
  cli();

  if (back_active) {
    SREG = sreg;
    return;
  }

  if (spd == 0) {
    TCCR3A &= ~(1 << COM3A1);
    OCR3A = 0;
    SREG = sreg;
    return;
  }

  if (!motor_drive_allowed()) {
    force_motor_stop_raw();
    SREG = sreg;
    return;
  }

  if (forward) PHASE_A_PORT |= (1 << PHASE_A_BIT);
  else         PHASE_A_PORT &= ~(1 << PHASE_A_BIT);

  TCCR3A |= (1 << COM3A1);
  OCR3A = duty;

  SREG = sreg;
}

static inline void motorB_set(uint8_t forward, uint8_t spd) {
  // [修正] 白線バック保護
  // 判定〜レジスタ書き込みを割り込み禁止で一体化する。
  //  - 判定直後にINT2/INT3が入ってバックを上書きする競合を防ぐ
  //  - OCR3x(16bit)の書き込み途中にISRが割り込んで値が壊れるのを防ぐ
  // 白線バック中(back_active=1)はメイン側からのモーター操作をすべて無視する。
  // バックの開始・終了は ISR と After_line_detection() だけが行う。
  const uint16_t duty = duty_from_u8(spd);   // 割り込み禁止の外で計算
  const uint8_t sreg = SREG;
  cli();

  if (back_active) {
    SREG = sreg;
    return;
  }

  if (spd == 0) {
    TCCR3A &= ~(1 << COM3B1);
    OCR3B = 0;
    SREG = sreg;
    return;
  }

  if (!motor_drive_allowed()) {
    force_motor_stop_raw();
    SREG = sreg;
    return;
  }

  if (forward) PHASE_B_PORT |= (1 << PHASE_B_BIT);
  else         PHASE_B_PORT &= ~(1 << PHASE_B_BIT);

  TCCR3A |= (1 << COM3B1);
  OCR3B = duty;

  SREG = sreg;
}

// sensor_mask は高速判定用。OS1〜OS10をbit0〜bit9に対応させる。
static volatile uint16_t sensor_mask = 0;

// 固定モーション中に敵検知した場合、直後の brake() で追尾を潰さないためのラッチ。
static volatile uint8_t motion_enemy_latch = 0;

// 1の間、固定モーション(forward/left/right...)は敵センサで中断しない。
// 旗の横取り(くの字の外回り部分)で、見えている相手に引き戻されないようにする。
// 白線・stop・PB0は通常どおり効く。
static uint8_t motion_blind = 0;

// 自機の回転の見込み [deg*16/ms]。+ = 右回り、- = 左回り。
// モーター指令を出す関数(固定モーション・ステルス追尾)がその都度セットする。
// 黒/ステルス対策で「自分が回った分だけ相手の方位がずれる」のを予測するのに使う。
static int8_t own_yaw_q4 = 0;

void brake(void) {
  // 例: forward(60); right(40); brake(); の途中でOS反応した場合、
  // 最後の brake() で止めず、短い追尾動作を継続する。
  if (motion_enemy_latch && sys_state == SYS_RUN && safety_ok && !stop_requested && !back_active) {
    sensor_update();
    if (sensor_mask & SM_ENEMY) {
      enemy_react();
      return;
    }
    motion_enemy_latch = 0;
  }

  motorA_set(1, 0);
  motorB_set(1, 0);
  own_yaw_q4 = 0;
}


/* ===================== 時間指定モーション / Free =====================
   速度はここで調整する。呼び出し側は forward(20); のように時間だけ指定。
   各_ms()の末尾では brake() しない。連続動作をつなげやすくするため。
*/
volatile uint8_t fwd_spd_L   = 255;
volatile uint8_t fwd_spd_R   = 255;
volatile uint8_t left_spd_L  = 0;
volatile uint8_t left_spd_R  = 220;
volatile uint8_t right_spd_L = 220;
volatile uint8_t right_spd_R = 0;
volatile uint8_t back_spd_L  = 220;
volatile uint8_t back_spd_R  = 220;
volatile uint8_t pivot_spd_L = 220;
volatile uint8_t pivot_spd_R = 220;

// 固定モーション中にOSセンサーを見つけたら、残りの固定動作を実質キャンセルして追尾側へ寄せる。

/* ===================== RC mode ===================== */
/*
  自ラジ将来拡張用の雛形。

  PB4=ON, PB3=OFF のときだけ rc_mode_task() から呼ばれる。
  現段階では必ず0を返すだけで、センサ読出し・モータ指令・遅延を一切行わない。
  そのため「自ラジ」も今は通常RCと完全に同じ操縦挙動になる。

  将来自ラジを実装するときは、この関数内だけに対物センサ判定や
  自動介入処理を追加し、自動側がモータ指令を出した周期だけ1を返す。
  1を返した周期は rc_mode_task() 側の手動RC出力を実行しない。
*/
static inline uint8_t self_radio_assist_task(void) {
  // TODO: 自ラジの挙動は後日ここへ実装する。
  // 現在は「何もしない」ことが仕様。
  return 0;
}

static inline void rc_mode_task(void) {
  if (!radio_mode) return;

  if (!safety_ok || stop_requested || sys_state != SYS_RUN || back_active) {
    force_motor_stop_raw();
    return;
  }

  // PB4=ON + PB3=OFF = 自ラジ。
  // 現段階では雛形が0を返すため、通常RCと同じ動作になる。
  // PB3=ONでは通常ラジコンなので雛形自体を呼ばない。
  if (!dip_sensor_off && self_radio_assist_task()) {
    return;
  }

  uint16_t left_pulse, right_pulse;
  uint16_t left_center, right_center;
  uint32_t left_t, right_t;
  uint8_t left_center_ok, right_center_ok;

  uint8_t sreg = SREG;
  cli();
  left_pulse = rc_left_pulse;
  right_pulse = rc_right_pulse;
  left_center = rc_left_center;
  right_center = rc_right_center;
  left_t = rc_left_update_us;
  right_t = rc_right_update_us;
  left_center_ok = rc_left_center_valid;
  right_center_ok = rc_right_center_valid;
  SREG = sreg;

  const uint32_t now = micros();

  // どちらか1chでも未学習・未受信・信号断なら停止。
  if (!left_center_ok || !right_center_ok ||
      left_t == 0 || right_t == 0 ||
      (uint32_t)(now - left_t) > RC_SIGNAL_TIMEOUT_US ||
      (uint32_t)(now - right_t) > RC_SIGNAL_TIMEOUT_US) {
    motorA_set(1, 0);
    motorB_set(1, 0);
    return;
  }

  // burst_taikai と同じ左右独立操作。
  // CH_A(PE6)が左モータ、CH_B(PE7)が右モータ。
  const int8_t left_cmd = rc_channel_command(left_pulse, left_center, RC_LEFT_REVERSE);
  const int8_t right_cmd = rc_channel_command(right_pulse, right_center, RC_RIGHT_REVERSE);

  // 元コードはF/B/Hの3値だったので、速度は0または全速255。
  if (left_cmd > 0)       motorA_set(1, 255);
  else if (left_cmd < 0)  motorA_set(0, 255);
  else                    motorA_set(1, 0);

  if (right_cmd > 0)      motorB_set(1, 255);
  else if (right_cmd < 0) motorB_set(0, 255);
  else                    motorB_set(1, 0);
}

// 逆転前などに一瞬PWMを抜く。A3921ではPWMH=LOW相当。
static inline void free_motor_us(uint16_t us) {
  motorA_set(1, 0);
  motorB_set(1, 0);
  while (us--) {
    _delay_us(1);
  }
}

static inline void free_200us(void) {
  free_motor_us(200);
}

static inline void motion_enemy_latch_clear(void) {
  motion_enemy_latch = 0;
}

// [修正] 敵ラッチの処理。
// 以前は latch=1 のままだと、敵がもう見えていなくても各モーションが
// enemy_react()(=何もしない)で即return し、探索が止まっていた。
// 今は「今も敵が見えている時だけ」反応し、見えていなければラッチを消して
// 本来のモーション(探索など)を実行する。
// 戻り値: 1=敵へ反応したのでモーションを実行しない, 0=通常どおり実行
static inline uint8_t motion_latch_handle(void) {
  if (!motion_enemy_latch) return 0;
  if (enemy_detected_raw()) {
    enemy_react();
    return 1;
  }
  motion_enemy_latch = 0;
  return 0;
}

// 固定モーションを途中で打ち切るべきか判定する。
// 敵検知ラッチ・stop・Safety・白線バックを見て、複合モーションの残り動作を止める。
static inline uint8_t motion_should_abort(void) {
  if (run_abort_check()) return 1;
  if (back_active) return 1;
  if (motion_enemy_latch) return 1;
  return 0;
}

/* ===================== 敵種別プロファイル =====================
   段階1で選んだ敵種別(enemy_type)ごとに、センサの見方と反応の仕方を切り替える。
   ※使うのは初動が終わった後の auto(auto_mode_*)とその中の動作だけ。
     初動中は「通常」の行で動く(FIRST_ACTION_USE_ENEMY_PROFILE)。
   ここの表の数値を変えるだけで、forward()/right()などの固定モーション中の反応や、
   捕捉・追撃中のセンサの扱いを敵種別ごとに微調整できる。

   センサフィルタ(sensor_update()内で全処理に効く):
     confirm_ms : 連続でこの時間反応したら「敵あり」にする。1=即時(従来どおり)
                  誤反応が多い相手(鏡面の映り込みなど)は2〜3にする。
     hold_ms    : 反応が消えても、この時間は「敵あり」を保持する。0=即時消灯(従来どおり)
                  反応が途切れやすい相手(鏡面で光が逸れるなど)は3〜6にする。
   固定モーション中(forward/left/right/back/pivot/spin)の反応:
     motion_react_mask : どのセンサが反応したら固定動作を中断して敵へ向かうか。
                         例: SM_FRONT|SM_LEFT_NEAR|SM_RIGHT_NEAR で90°/60°は無視。
   捕捉(capture_front):
     capture_near_ms / capture_wide_ms / near_trim_spd / lost_confirm_ms
   捕捉方式 capture_style:
     CAP_STD         : 従来の capture_front()
     CAP_CENTER_LOCK : 中心ロック(三枚刃)
     CAP_FLAG        : 旗対策(内側センサ優先 + 正面確認 + 横/正面攻撃)
     CAP_STEALTH     : 黒/ステルス対策(1msの中で5回読み、2回当たった時点で即動く + 自機の回転を考慮した方位予測)
   中心ロック(CAP_CENTER_LOCK の種別だけ):
     反応しているセンサ全部の角度の平均を「敵の中心」とし、
     中心が ±lock_tol_deg 以内に lock_confirm_ms 続くまで機体をピボットで振る。
     振る速さは中心のずれに比例(swing_min_spd〜swing_max_spd)。
*/
typedef enum {
  ENEMY_NORMAL = 0,
  ENEMY_BLADE3,
  ENEMY_FAST,
  ENEMY_FLAG,
  ENEMY_HEAVY,
  ENEMY_MIRROR
} EnemyType;

static volatile uint8_t enemy_type = ENEMY_NORMAL;

#define SM_ALL (SM_ENEMY | SM_OS10)

#define CAP_STD          0
#define CAP_CENTER_LOCK  1
#define CAP_FLAG         2
#define CAP_STEALTH      3

typedef struct {
  uint16_t enable_mask;        // 使うセンサ(外したセンサは常に「反応なし」)
  uint16_t motion_react_mask;  // 固定モーション中に中断・反応するセンサ
  uint8_t  confirm_ms;         // 反応確定時間 (1=即時)
  uint8_t  hold_ms;            // 反応保持時間 (0=保持なし)
  uint8_t  lost_confirm_ms;    // 追撃/捕捉中にこの時間見えなければ見失い
  uint8_t  capture_near_ms;    // 30°から正面へ入れる最大時間
  uint8_t  capture_wide_ms;    // 60°/90°から正面へ入れる最大時間
  uint8_t  near_trim_spd;      // 30°捕捉時の内輪速度
  uint8_t  capture_style;      // CAP_STD / CAP_CENTER_LOCK / CAP_FLAG
  uint8_t  lock_tol_deg;       // 中心ロック: 許容ずれ[deg]
  uint8_t  lock_confirm_ms;    // 中心ロック: 許容内がこの時間続いたらロック
  uint8_t  lock_need_front;    // 中心ロック: 1=OS4〜OS6のどれかが見えていることも条件にする
  uint16_t lock_timeout_ms;    // 中心ロック: 最大時間
  uint8_t  swing_min_spd;      // 中心ロック: ずれが小さい時の振り速度
  uint8_t  swing_max_spd;      // 中心ロック: ずれ90°の時の振り速度
} EnemyProfile;

// 固定モーション中に反応するセンサ: 旗は60°/90°(旗が映りやすい)を無視し、正面+30°だけ。
#define SM_INNER (SM_FRONT | SM_LEFT_NEAR | SM_RIGHT_NEAR)

// 列: enable, motion_react, confirm, hold, lost, cap_near, cap_wide, near_trim,
//     capture_style, tol, lock_confirm, need_front, lock_timeout, swing_min, swing_max
static const EnemyProfile enemy_profiles[6] = {
  /* 0 通常   */ { SM_ALL, SM_ENEMY, 1, 0,  8, 35, 80, 135, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 1 三枚刃 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 35, 80, 135, CAP_CENTER_LOCK, 10, 3, 0, 150, 120, 220 },
  /* 2 高速型 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 35, 80, 135, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 3 旗     */ { SM_ALL, SM_INNER, 1, 0,  8, 35, 80, 135, CAP_FLAG,        10, 3, 0, 150, 120, 220 },
  /* 4 重量型 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 35, 80, 135, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 5 鏡面型 */ { SM_ALL, SM_ENEMY, 1, 0, 30, 35, 80, 135, CAP_STEALTH,     10, 3, 0, 150, 120, 220 },
  // 鏡面型=黒で光を吸収し反応しにくい相手用。
  //   捕捉・押し・固定モーション中は stealth_sense_1ms() の専用フィルタを使う。
  //   confirm/hold はそれ以外(sensor_update()を使う共通処理)用。
};

// 敵種別の補正(三枚刃の中心ロック / 旗対策 / 鏡面型のステルス対策 / フィルタ設定など)は
// 初動が終わった後の enemy_type に応じた auto でだけ使う。
// 初動中(run_first_done==0)は、どの敵種別を選んでいても「通常」の設定で反応する。
// 1 にすると初動中も敵種別の補正を使う。
#define FIRST_ACTION_USE_ENEMY_PROFILE 0

static inline const EnemyProfile *enemy_prof(void) {
#if !FIRST_ACTION_USE_ENEMY_PROFILE
  if (!run_first_done) return &enemy_profiles[ENEMY_NORMAL];
#endif
  const uint8_t t = enemy_type;
  return &enemy_profiles[(t < 6) ? t : 0];
}

/* ---- 敵の中心角度 ----
   左がマイナス、右がプラス[deg]。OS4/OS6は実機で約±10°。
*/
#define FRONT_SIDE_DEG 10
static const int8_t os_angle_deg[9] = {
  -90,              // OS1 左90°
  -60,              // OS2 左60°
  -30,              // OS3 左30°
  -FRONT_SIDE_DEG,  // OS4 正面左側
    0,              // OS5 正面
   FRONT_SIDE_DEG,  // OS6 正面右側
   30,              // OS7 右30°
   60,              // OS8 右60°
   90               // OS9 右90°
};

// 反応しているOS1〜OS9の角度の平均を返す。span_out には最左〜最右の幅[deg]。
// 反応なしなら0を返し、*count_out=0。
static inline int8_t enemy_center_deg(uint16_t m, uint8_t *span_out, uint8_t *count_out) {
  int16_t sum = 0;
  uint8_t cnt = 0;
  int8_t lo = 127, hi = -128;

  for (uint8_t i = 0; i < 9; i++) {
    if (m & (1U << i)) {
      const int8_t a = os_angle_deg[i];
      sum += a;
      cnt++;
      if (a < lo) lo = a;
      if (a > hi) hi = a;
    }
  }

  if (count_out) *count_out = cnt;
  if (cnt == 0) {
    if (span_out) *span_out = 0;
    return 0;
  }
  if (span_out) *span_out = (uint8_t)(hi - lo);
  return (int8_t)(sum / cnt);
}

static inline uint8_t abs_deg(int8_t d) {
  return (uint8_t)((d < 0) ? -d : d);
}

/* ---- センサフィルタ ---- */
static uint8_t sf_on_cnt[10];
static uint8_t sf_off_cnt[10];
static uint16_t sf_out = 0;
static uint16_t sf_last_ms = 0;

// 黒/ステルス対策の追跡状態(見失い後の予測探索用)
static int16_t  st_pred_q4 = 0;             // 予測した相手の方位 [deg*16] 左マイナス
static uint32_t stealth_last_seen_ms = 0;   // 最後に反応した時刻(0=なし)
static uint8_t  st_score[9];                // ステルス用フィルタのスコア(OS1〜OS9)
static uint16_t st_out = 0;                 // ステルス用フィルタの出力

static inline void sensor_filter_reset(void) {
  for (uint8_t i = 0; i < 10; i++) {
    sf_on_cnt[i] = 0;
    sf_off_cnt[i] = 0;
  }
  sf_out = 0;
  sf_last_ms = (uint16_t)millis();
  st_pred_q4 = 0;
  stealth_last_seen_ms = 0;
  own_yaw_q4 = 0;
  for (uint8_t i = 0; i < 9; i++) st_score[i] = 0;
  st_out = 0;
}

/****************************敵反応関数*******************************/
// 正面3センサに入った後も、OS4/OS5/OS6の偏りで左右を微修正しながら押す。
// OS5または左右両方が見えている時は、中心捕捉として両輪最大。
static inline void front_tracking_drive(uint16_t m) {
  if ((m & SM_OS5) || ((m & SM_OS4) && (m & SM_OS6))) {
    motorA_set(1, fwd_spd_L);
    motorB_set(1, fwd_spd_R);
  } else if (m & SM_OS4) {
    // 相手が正面左寄り。左へ寄せながら前進。
    motorA_set(1, FRONT_TRIM_SLOW_SPD);
    motorB_set(1, fwd_spd_R);
  } else if (m & SM_OS6) {
    // 相手が正面右寄り。右へ寄せながら前進。
    motorA_set(1, fwd_spd_L);
    motorB_set(1, FRONT_TRIM_SLOW_SPD);
  } else {
    motorA_set(1, fwd_spd_L);
    motorB_set(1, fwd_spd_R);
  }
}

// 通常用: 正面帯が続いた時に、短時間だけ斜め姿勢を作って真正面押しを避ける。
// 三枚刃用のような大きいコの字ではなく、軽い斜め押しに留める。
static inline void normal_front_reposition(uint16_t m) {
  static uint8_t center_side = 0;

  // OS4のみ寄りなら左へ、OS6のみ寄りなら右へ寄せる。
  // OS4/OS6両方、またはOS5中心なら左右交互に崩す。
  uint8_t make_left;
  if ((m & SM_OS4) && ((m & SM_OS6) == 0)) {
    make_left = 1;
  } else if ((m & SM_OS6) && ((m & SM_OS4) == 0)) {
    make_left = 0;
  } else {
    make_left = center_side;
    center_side ^= 1;
  }

  for (uint8_t t = 0; t < NORMAL_FRONT_REPOSITION_MS; t++) {
    if (run_abort_check()) return;
    if (back_active) return;
    if (handle_rear_line_polling()) return;

    sensor_update();
    if (!(sensor_mask & SM_FRONT)) return;

    if (make_left) {
      motorA_set(1, FRONT_TRIM_SLOW_SPD);
      motorB_set(1, fwd_spd_R);
    } else {
      motorA_set(1, fwd_spd_L);
      motorB_set(1, FRONT_TRIM_SLOW_SPD);
    }

    delay_ms(1);
  }
}


// Retry前のバック。敵センサでは中断せず、Safety/白線だけを見る。
// [修正] マクロ RETRY_BACK_MS と同名だったためコンパイル不可 → retry_back() に改名
static inline void retry_back(uint16_t ms) {
  free_200us();
  motorA_set(0, back_spd_L);
  motorB_set(0, back_spd_R);

  while (ms--) {
    if (run_abort_check()) return;
    if (back_active) return;
    if (handle_rear_line_polling()) return;
    delay_ms(1);
  }
}

// Retry。
// 正面押し合いが長く続いたら、一度バックして、反応が少なかった側=空き側からくの字で入り直す。
// open_left=1: 左側が空き → 左からくの字 / open_left=0: 右側が空き → 右からくの字。
static inline void Retry(uint8_t open_left) {
  motion_enemy_latch_clear();
  retry_back(RETRY_BACK_MS);
  if (motion_should_abort()) return;

  motion_enemy_latch_clear();
  if (open_left) {
    kunoji_left_ms();
  } else {
    kunoji_right();
  }
}

// 正面で捕捉した敵へ前進追撃する。
// OS5単独ではなく、OS4/OS5/OS6の正面帯滞在時間で真正面押しを避ける。
static inline void forward_interception(void) {
  if (!(safety_ok && sys_state == SYS_RUN)) return;

  uint8_t lost_ms = 0;
  uint8_t front_lock_ms = 0;

  // 4秒押し合いRetry用。forward_interception()が350msごとに抜けても、
  // 正面帯が継続している間はカウントを保持する。
  static uint16_t push_lock_ms = 0;
  static uint16_t os4_seen_count = 0;
  static uint16_t os6_seen_count = 0;

  for (uint16_t t = 0; t < ENEMY_ATTACK_LIMIT_MS; t++) {
    if (run_abort_check()) return;
    if (back_active) return;
    if (handle_rear_line_polling()) return;

    sensor_update();
    const uint16_t m = sensor_mask;

    if (m & SM_FRONT) {
      lost_ms = 0;
      if (front_lock_ms < 255) front_lock_ms++;

      // 正面帯で押し合っている時間と、左右正面センサの反応量を蓄積する。
      if (push_lock_ms < 60000U) push_lock_ms++;
      if ((m & SM_OS4) && os4_seen_count < 60000U) os4_seen_count++;
      if ((m & SM_OS6) && os6_seen_count < 60000U) os6_seen_count++;

      if (push_lock_ms >= RETRY_MS) {
        // OS4が少ない=左側が空いている。OS6が少ない=右側が空いている。
        const uint8_t open_left = (os4_seen_count <= os6_seen_count) ? 1 : 0;
        push_lock_ms = 0;
        os4_seen_count = 0;
        os6_seen_count = 0;
        Retry(open_left);
        return;
      }

      const uint8_t wide_front = ((m & SM_OS4) && (m & SM_OS6)) ? 1 : 0;
      const uint8_t lock_limit = wide_front ? NORMAL_WIDE_FRONT_LOCK_MS : NORMAL_FRONT_LOCK_MS;

      if (front_lock_ms >= lock_limit) {
        normal_front_reposition(m);
        return;
      }

      front_tracking_drive(m);
    } else {
      front_lock_ms = 0;
      push_lock_ms = 0;
      os4_seen_count = 0;
      os6_seen_count = 0;
      if (++lost_ms >= enemy_prof()->lost_confirm_ms) return;
    }

    delay_ms(1);
  }
}



// 三枚刃用: 正面帯が続いた時に、反応していない側を空き側としてコの字で回り込む。
// OS4が空きでOS6が反応している時は左側が空き、OS6が空きでOS4が反応している時は右側が空きと見る。
static inline void blade3_front_reposition(uint16_t m) {
  static uint8_t center_side = 0;

  if (((m & SM_OS4) == 0) && (m & SM_OS6)) {
    konoji_left_ms();
  } else if (((m & SM_OS6) == 0) && (m & SM_OS4)) {
    konoji_right();
  } else {
    // OS5中心、またはOS4/OS6両方反応。判断しにくいので左右交互に崩す。
    if (center_side == 0) {
      konoji_right();
    } else {
      konoji_left_ms();
    }
    center_side ^= 1;
  }
}

// 中心角度で舵を取りながら前進する。ずれた側の車輪を落として寄せる。
// center<0(左)なら左輪(motorA)を落とす / center>0(右)なら右輪(motorB)を落とす。
static inline void center_tracking_drive(int8_t center) {
  const uint8_t err = abs_deg(center);
  const uint8_t tol = enemy_prof()->lock_tol_deg;

  if (err <= tol) {
    motorA_set(1, fwd_spd_L);
    motorB_set(1, fwd_spd_R);
    return;
  }

  // ずれ1°あたり CENTER_TRIM_PER_DEG だけ内輪を落とす(下限 CENTER_TRIM_MIN_SPD)。
  uint16_t cut = (uint16_t)(err - tol) * CENTER_TRIM_PER_DEG;
  if (cut > (255 - CENTER_TRIM_MIN_SPD)) cut = 255 - CENTER_TRIM_MIN_SPD;
  const uint8_t inner = (uint8_t)(255 - cut);

  if (center < 0) {
    motorA_set(1, (inner < fwd_spd_L) ? inner : fwd_spd_L);
    motorB_set(1, fwd_spd_R);
  } else {
    motorA_set(1, fwd_spd_L);
    motorB_set(1, (inner < fwd_spd_R) ? inner : fwd_spd_R);
  }
}

// 三枚刃用の正面追撃。
// [変更] 正面3センサだけでなく、OS1〜OS9全部の中心角度で舵を取って押す。
//   刃が広がって OS2/OS3/OS7/OS8 まで反応しても、平均角度=相手の中心へ向かう。
//   中心が BLADE3_RELOCK_DEG より大きくずれたら抜けて、auto_mode で振り直す。
// OS4/OS5/OS6の正面帯に居続けたら、従来どおりコの字で回り込む
// (OS4+OS6のように幅広く見える時は20ms、通常の正面帯は40ms)。
static inline void blade3_forward_interception(void) {
  if (!(safety_ok && sys_state == SYS_RUN)) return;

  uint8_t lost_ms = 0;
  uint8_t front_lock_ms = 0;

  for (uint16_t t = 0; t < BLADE3_ATTACK_LIMIT_MS; t++) {
    if (run_abort_check()) return;
    if (back_active) return;
    if (handle_rear_line_polling()) return;

    sensor_update();
    const uint16_t m = sensor_mask & SM_ENEMY;

    if (!m) {
      front_lock_ms = 0;
      if (++lost_ms >= enemy_prof()->lost_confirm_ms) return;
      delay_ms(1);
      continue;
    }
    lost_ms = 0;

    const int8_t center = enemy_center_deg(m, 0, 0);
    if (abs_deg(center) > BLADE3_RELOCK_DEG) return;  // 大きくずれた → 振り直し

    if (m & SM_FRONT) {
      if (front_lock_ms < 255) front_lock_ms++;

      const uint8_t wide_front = ((m & SM_OS4) && (m & SM_OS6)) ? 1 : 0;
      const uint8_t lock_limit = wide_front ? BLADE3_WIDE_FRONT_LOCK_MS : BLADE3_FRONT_LOCK_MS;

      if (front_lock_ms >= lock_limit) {
        blade3_front_reposition(m);
        return;
      }
    } else {
      front_lock_ms = 0;
    }

    center_tracking_drive(center);
    delay_ms(1);
  }
}

// 中心ロック。反応している全センサの平均角度が正面(±lock_tol_deg)に入るまで
// その方向へピボットで機体を振る。ずれが大きいほど速く振る。
// 戻り値: 1=ロック完了, 0=見失い/タイムアウト/中断
static inline uint8_t center_lock(void) {
  const EnemyProfile *p = enemy_prof();
  uint8_t lost_ms = 0;
  uint8_t lock_ms = 0;

  for (uint16_t t = 0; t < p->lock_timeout_ms; t++) {
    if (run_abort_check()) return 0;
    if (back_active) return 0;
    if (handle_rear_line_polling()) return 0;

    sensor_update();
    const uint16_t m = sensor_mask & SM_ENEMY;

    if (!m) {
      lock_ms = 0;
      if (++lost_ms >= p->lost_confirm_ms) {
        motorA_set(1, 0);
        motorB_set(1, 0);
        return 0;
      }
      delay_ms(1);
      continue;
    }
    lost_ms = 0;

    const int8_t center = enemy_center_deg(m, 0, 0);
    const uint8_t err = abs_deg(center);
    const uint8_t front_ok = (!p->lock_need_front || (m & SM_FRONT)) ? 1 : 0;

    if (err <= p->lock_tol_deg && front_ok) {
      // 正面に入った。振りを止めて、確定時間だけ待つ。
      motorA_set(1, 0);
      motorB_set(1, 0);
      if (++lock_ms >= p->lock_confirm_ms) return 1;
    } else {
      lock_ms = 0;

      // 振り速度 = min + (max-min) × ずれ/90
      const uint8_t e = (err > 90) ? 90 : err;
      const uint16_t range = (p->swing_max_spd > p->swing_min_spd) ? (p->swing_max_spd - p->swing_min_spd) : 0;
      const uint8_t spd = (uint8_t)(p->swing_min_spd + (range * e) / 90);

      if (center < 0) {
        motorA_set(0, spd);   // 左へピボット
        motorB_set(1, spd);
      } else {
        motorA_set(1, spd);   // 右へピボット
        motorB_set(0, spd);
      }
    }

    delay_ms(1);
  }

  return 0;
}

/* ===================== 旗対策 =====================
   旗型は左右に旗を広げるので、60°/90°(ときには30°)が旗に反応しやすい。
   そこで「本体は内側にいる」と考えて、内側のセンサを優先して本体を狙う。

   1. 内側優先: 正面(OS4〜6) > 30°(OS3/OS7) > 60°/90°(OS1,2,8,9) の順で、
      内側のグループが見えていれば外側の反応は旗として無視する。
   2. 両側だけ反応(左右の旗が見えて本体が見えない): 本体は間=正面と見て、
      ゆっくり直進して正面センサで本体を探す。
   3. 片側の60°/90°だけ: すぐ振り向かず、FLAG_WIDE_CONFIRM_MS 続いたら振り向く
      (旗のはためきによる一瞬の反応では振り回されない)。
   4. 正面確認: 正面センサが FLAG_FRONT_CONFIRM_MS 連続で見えたら「本体を正面に捉えた」
      として攻撃に移る。確認中は正面3センサだけで舵を取って前進する(旗は無視される)。
   5. 攻撃 (FLAG_ATTACK_STYLE):
      0 = 正面から押す (forward_interception: 正面3センサだけで追うので旗に惑わされない)
      1 = 横から入る   (旗が見えていない側へくの字で回り込み、側面に当てる)
      2 = 自動         (片側だけ旗が見えていたら反対側から横取り、それ以外は正面)
*/
#define FLAG_ATTACK_STYLE        2U    // 0=正面 / 1=横から / 2=自動
#define FLAG_CAPTURE_LIMIT_MS  200U    // 旗捕捉の最大時間
#define FLAG_FRONT_CONFIRM_MS   10U    // 正面連続でこの時間見えたら本体と確定
#define FLAG_WIDE_CONFIRM_MS     8U    // 片側60°/90°だけの反応を、この時間続いたら振り向く
#define FLAG_PROBE_SPD         200U    // 両側だけ反応した時の直進速度
#define FLAG_SEEN_VALID_MS     400U    // この時間内に旗(外側)を見た側を「旗側」とする
// 横取り(くの字)の各区間[ms]。外回り2区間は敵センサを見ずに走る。
#define FLAG_SIDE_OUT_MS        80U    // 外へ振る
#define FLAG_SIDE_FWD_MS       120U    // 外側を前進
#define FLAG_SIDE_IN_MS         60U    // 内へ切り込む(ここから敵センサで反応)
#define FLAG_SIDE_PUSH_MS      160U    // 押し込み

static uint32_t flag_left_seen_ms = 0;   // 左側で旗(外側の反応)を最後に見た時刻
static uint32_t flag_right_seen_ms = 0;  // 右側で旗(外側の反応)を最後に見た時刻
static uint8_t flag_side_active = 0;     // 横取り中は再度の横取りをしない
static uint8_t flag_alt_side = 0;

// 内側優先で「本体」と見なすセンサだけを残す。外側で無視した反応は旗として記録する。
static inline uint16_t flag_body_mask(uint16_t m) {
  const uint32_t now = millis();
  uint16_t body;

  if (m & SM_FRONT) {
    body = m & SM_FRONT;
  } else if (m & (SM_LEFT_NEAR | SM_RIGHT_NEAR)) {
    body = m & (SM_LEFT_NEAR | SM_RIGHT_NEAR);
  } else {
    return m & (SM_LEFT_WIDE | SM_RIGHT_WIDE);
  }

  // 内側に本体が見えている時の60°/90°の反応 = 旗
  if (m & SM_LEFT_WIDE)  flag_left_seen_ms = now ? now : 1;
  if (m & SM_RIGHT_WIDE) flag_right_seen_ms = now ? now : 1;
  // 30°は本体が大きく近い時にも反応するので、旗の記録には使わない(60°/90°だけ)。

  return body;
}

static inline uint8_t flag_seen_recent(uint32_t t) {
  return (t != 0 && (uint32_t)(millis() - t) <= FLAG_SEEN_VALID_MS) ? 1 : 0;
}

// 横から入る。open_left=1: 左側から回り込む / 0: 右側から回り込む。
static inline void flag_side_attack(uint8_t open_left) {
  flag_side_active = 1;
  motion_enemy_latch_clear();

  // 外回り: 見えている相手(旗)に引き戻されないよう、敵センサを見ずに走る。
  motion_blind = 1;
  if (open_left) left(FLAG_SIDE_OUT_MS); else right(FLAG_SIDE_OUT_MS);
  if (!run_abort_check() && !back_active) forward(FLAG_SIDE_FWD_MS);
  motion_blind = 0;
  motion_enemy_latch_clear();

  // 切り込み〜押し込み: ここからは敵センサで反応し、正面確認→正面押しへ入る。
  if (!motion_should_abort()) {
    if (open_left) right(FLAG_SIDE_IN_MS); else left(FLAG_SIDE_IN_MS);
  }
  if (!motion_should_abort()) forward(FLAG_SIDE_PUSH_MS);

  flag_side_active = 0;
}

static inline void flag_attack(void) {
  uint8_t style = FLAG_ATTACK_STYLE;
  if (flag_side_active) style = 0;   // 横取り中の再捕捉は正面押し

  if (style == 1) {
    // 旗が見えていない側から。どちらも同じなら左右交互。
    const uint8_t l = flag_seen_recent(flag_left_seen_ms);
    const uint8_t r = flag_seen_recent(flag_right_seen_ms);
    uint8_t open_left;
    if (l && !r)      open_left = 0;
    else if (r && !l) open_left = 1;
    else { open_left = flag_alt_side; flag_alt_side ^= 1; }
    flag_side_attack(open_left);
    return;
  }

  if (style == 2) {
    const uint8_t l = flag_seen_recent(flag_left_seen_ms);
    const uint8_t r = flag_seen_recent(flag_right_seen_ms);
    if (l != r) {                 // 片側だけ旗 → 反対側から横取り
      flag_side_attack(r ? 1 : 0);
      return;
    }
  }

  forward_interception();         // 正面押し(正面3センサだけで追う)
}

// 旗対策の捕捉。戻り値: 1=攻撃まで実行した, 0=見失い/時間切れ/中断
static inline uint8_t flag_capture(void) {
  const EnemyProfile *p = enemy_prof();
  uint8_t lost_ms = 0;
  uint8_t front_ms = 0;
  uint8_t wide_ms = 0;

  for (uint16_t t = 0; t < FLAG_CAPTURE_LIMIT_MS; t++) {
    if (run_abort_check()) return 0;
    if (back_active) return 0;
    if (handle_rear_line_polling()) return 0;

    sensor_update();
    const uint16_t body = flag_body_mask(sensor_mask & SM_ENEMY);

    if (!body) {
      front_ms = 0;
      wide_ms = 0;
      if (++lost_ms >= p->lost_confirm_ms) {
        motorA_set(1, 0);
        motorB_set(1, 0);
        return 0;
      }
      delay_ms(1);
      continue;
    }
    lost_ms = 0;

    const uint8_t left_side  = (body & (SM_OS1 | SM_OS2 | SM_OS3)) ? 1 : 0;
    const uint8_t right_side = (body & (SM_OS7 | SM_OS8 | SM_OS9)) ? 1 : 0;

    if (body & SM_FRONT) {
      // 4. 正面確認。正面3センサだけで舵を取る。
      wide_ms = 0;
      if (++front_ms >= FLAG_FRONT_CONFIRM_MS) {
        flag_attack();
        return 1;
      }
      front_tracking_drive(body);
    } else if (left_side && right_side) {
      // 2. 両側だけ(左右の旗) → 本体は間。ゆっくり直進して正面で探す。
      front_ms = 0;
      wide_ms = 0;
      motorA_set(1, FLAG_PROBE_SPD);
      motorB_set(1, FLAG_PROBE_SPD);
    } else if (body & (SM_LEFT_NEAR | SM_RIGHT_NEAR)) {
      // 30°片側 → 前進成分を残して寄せる。
      front_ms = 0;
      wide_ms = 0;
      if (left_side) {
        motorA_set(1, p->near_trim_spd);
        motorB_set(1, fwd_spd_R);
      } else {
        motorA_set(1, fwd_spd_L);
        motorB_set(1, p->near_trim_spd);
      }
    } else {
      // 3. 片側の60°/90°だけ。続いたら振り向く。それまでは止まって様子を見る。
      front_ms = 0;
      if (wide_ms < 255) wide_ms++;
      if (wide_ms < FLAG_WIDE_CONFIRM_MS) {
        motorA_set(1, 0);
        motorB_set(1, 0);
      } else if (left_side) {
        motorA_set(0, pivot_spd_L);
        motorB_set(1, pivot_spd_R);
      } else {
        motorA_set(1, pivot_spd_L);
        motorB_set(0, pivot_spd_R);
      }
    }

    delay_ms(1);
  }

  return 0;
}

/* ===================== 黒/ステルス対策 (鏡面型) =====================
   黒い機体は光を吸収するので、センサは角・縁・ステルスの効いていない部分に
   短い時間だけ反応する。その短い反応を逃さず、見えたらすぐ動くことを優先する。

   1. 判定の基本周期は1ms(センサ自体の応答が約1msのため)。
      1msの間に200us間隔で5回読み、同じセンサが STEALTH_MIN_SUBHITS 回(2回)当たった
      時点で1msの終わりを待たずに確定して即動く(早期確定)。
      → 反応が始まってから約0.2〜0.4msで動き出す。数usのノイズは1回しか当たらないので捨てる。
   2. 予測(1msの読み取りの間に済ませる):
      自分も動いているので、センサが反応した方向と「今」の相手の方向はずれる。
      - 検出時: センサの方向から、センサの遅れ(STEALTH_LAG_US)+確定までの時間に
                自機が回った分を差し引いて、今の方位を予測する。
      - 見えない間: 200usごとに、自機の回転(own_yaw_q4)の分だけ予測方位を動かし続ける。
      モーター指令はこの予測方位から200usごとに決め直す。
      例: 左60°の相手へピボット中に反応が途切れても、回った分だけ予測方位が正面に寄り、
          45°以内で弧旋回、15°以内で直進に切り替わる(行き過ぎを防ぐ)。
      予測方位から指令:
        ±15°以内 → 全速直進(正面3センサのどれかの反応=0°なので正面捕捉はOR)
        ±45°以内 → 前進しながらそちらへ寄せる
        それより外 → ピボットで向ける
   3. 反応が途切れても、押していたら STEALTH_PUSH_HOLD_MS、
      旋回していたら STEALTH_TURN_HOLD_MS は予測方位で追い続ける。
   4. 見失っても STEALTH_PREDICT_MS の間は、予測方位へ向き直って小さく首振り(予測探索)。
      予測方位は固定モーション中も自機の回転で更新されているので、向き直る量は
      「最後に見えた方向 − それ以降に自分が回った分」になる。

   ★実機で合わせる: STEALTH_PIVOT_RATE_Q4 など自機の回転速度。
     例: ピボットで360°回るのに360msなら 1.0°/ms = 16。
*/
#define STEALTH_SUBSAMPLES         5U   // 1msの中で読む回数
#define STEALTH_SUB_US           200U   // 読む間隔[us] (5回×200us = 1ms)
#define STEALTH_MIN_SUBHITS        2U   // 1ms内で同じセンサがこの回数当たったら確定(1〜3)
#define STEALTH_SCORE_MAX         24U   // 固定モーション中の判定用スコア上限
#define STEALTH_SCORE_ATTACK      24U   // 確定したらスコアに加算(ON以上=即ON)
#define STEALTH_SCORE_DECAY        4U   // 反応なしの1msで減算(24/4 = 約6ms保持)
#define STEALTH_SCORE_ON          12U   // この値以上でON

#define STEALTH_PIVOT_RATE_Q4     16    // ピボット時の自機回転 [deg*16/ms] (16 = 1.0°/ms)
#define STEALTH_TURN_RATE_Q4       8    // left()/right() (片輪停止) [deg*16/ms]
#define STEALTH_ARC_RATE_Q4        6    // 30°寄せ(内輪 near_trim_spd) [deg*16/ms]
#define STEALTH_LAG_US          1000U   // センサ自体の応答遅れ[us]
#define STEALTH_MEAS_LAG_US  (STEALTH_LAG_US + (STEALTH_MIN_SUBHITS - 1U) * STEALTH_SUB_US)

#define STEALTH_FRONT_DEG         15    // 予測方位がこれ以内なら直進で押す
#define STEALTH_NEAR_DEG          45    // これ以内は前進しながら寄せる / 外はピボット
#define STEALTH_PUSH_HOLD_MS      60U   // 押していて見えなくなっても予測で追う時間
#define STEALTH_TURN_HOLD_MS      20U   // 旋回中に見えなくなっても予測で追う時間
#define STEALTH_CAPTURE_LIMIT_MS 400U   // 1回の捕捉処理の最大時間(抜けてもauto_modeで再開)
#define STEALTH_PREDICT_MS       300U   // 見失ってからこの時間は予測探索する
#define STEALTH_SWING_MS          25U   // 予測方位の周りを首振りする片道時間

#define ST_Q4(deg) ((int16_t)(deg) * 16)

// 1 = 直前の stealth_sense_1ms() で予測方位が最新(測り直し済み or 回転分を更新済み)。
// stealth_capture() はこの時は測り直さず、その予測方位のまま即動く。
static uint8_t st_pred_fresh = 0;

// 反応したセンサの方向[deg](中心計算はしない。センサの向きそのもの)。
static inline int16_t st_mask_to_deg(uint16_t m) {
  const uint8_t l = (m & (SM_OS1 | SM_OS2 | SM_OS3)) ? 1 : 0;
  const uint8_t r = (m & (SM_OS7 | SM_OS8 | SM_OS9)) ? 1 : 0;

  if ((m & SM_FRONT) || (l && r)) return 0;
  if (l) return (m & SM_OS3) ? -30 : ((m & SM_OS2) ? -60 : -90);
  if (r) return (m & SM_OS7) ?  30 : ((m & SM_OS8) ?  60 :  90);
  return 0;
}

static inline void st_pred_clamp(void) {
  if (st_pred_q4 >  ST_Q4(180)) st_pred_q4 =  ST_Q4(180);
  if (st_pred_q4 < -ST_Q4(180)) st_pred_q4 = -ST_Q4(180);
}

// 検出: センサの方向から、遅れの間に自機が回った分を引いて「今」の方位を予測。
// lag_us は最大 8000us 程度まで。16bitで計算する(32bit割り算はAVRで約40usかかるため)。
static inline void st_measure(uint16_t m, uint16_t lag_us) {
  const int16_t lag8 = (int16_t)(lag_us >> 3);                    // lag/8
  const int16_t turned = (int16_t)(own_yaw_q4 * lag8) / 125;      // yaw*lag/1000
  st_pred_q4 = ST_Q4(st_mask_to_deg(m)) - turned;
  st_pred_clamp();
}

// 見えない間: dt_us の間に自機が回った分だけ予測方位を動かす。
// dt_us の間に自機が回った分だけ予測方位を動かす。
// 端数(1/1000単位)を持ち越し、割り算を使わず引き算で進める(AVRで数us)。
// dt_us は最大 2000us まで(16*2000=32000 が int16 に収まる範囲)。
static int16_t st_adv_acc = 0;
static inline void st_advance(uint16_t dt_us) {
  if (dt_us > 2000U) dt_us = 2000U;
  st_adv_acc += (int16_t)own_yaw_q4 * (int16_t)dt_us;
  while (st_adv_acc >=  1000) { st_adv_acc -= 1000; st_pred_q4--; }
  while (st_adv_acc <= -1000) { st_adv_acc += 1000; st_pred_q4++; }
  st_pred_clamp();
}

// 予測方位からモーター指令。戻り値: 1=直進で押している, 0=旋回中
// 指令の種類が前回と同じならモーターに書かない(200usごとの無駄な書き込みを省く)。
// st_last_cmd=0xFF にすると次回は必ず書く(捕捉開始時など)。
static uint8_t st_last_cmd = 0xFF;
static inline uint8_t st_command(void) {
  const int16_t p = st_pred_q4;
  const int16_t a = (p < 0) ? -p : p;
  uint8_t c;
  if      (a <= ST_Q4(STEALTH_FRONT_DEG)) c = 0;              // 直進
  else if (a <= ST_Q4(STEALTH_NEAR_DEG))  c = (p < 0) ? 1 : 2; // 寄せ 左/右
  else                                    c = (p < 0) ? 3 : 4; // ピボット 左/右

  if (c == st_last_cmd) return (c == 0) ? 1 : 0;
  st_last_cmd = c;

  const uint8_t trim = enemy_prof()->near_trim_spd;
  switch (c) {
    case 0:
      motorA_set(1, fwd_spd_L);  motorB_set(1, fwd_spd_R);
      own_yaw_q4 = 0;
      return 1;
    case 1:
      motorA_set(1, trim);       motorB_set(1, fwd_spd_R);
      own_yaw_q4 = -STEALTH_ARC_RATE_Q4;
      return 0;
    case 2:
      motorA_set(1, fwd_spd_L);  motorB_set(1, trim);
      own_yaw_q4 = STEALTH_ARC_RATE_Q4;
      return 0;
    case 3:
      motorA_set(0, pivot_spd_L); motorB_set(1, pivot_spd_R);
      own_yaw_q4 = -STEALTH_PIVOT_RATE_Q4;
      return 0;
    default:
      motorA_set(1, pivot_spd_L); motorB_set(0, pivot_spd_R);
      own_yaw_q4 = STEALTH_PIVOT_RATE_Q4;
      return 0;
  }
}

// 1ms内カウント。可変シフト(1U<<i)はAVRで遅いので、ビットをずらしながら数える。
// 戻り値: この読み取りで STEALTH_MIN_SUBHITS に達したセンサ
static inline uint16_t st_count_hits(uint16_t raw, uint8_t *cnt) {
  uint16_t conf = 0;
  uint16_t b = 1;
  for (uint8_t i = 0; i < 9; i++, b <<= 1) {
    if ((raw & b) && ++cnt[i] >= STEALTH_MIN_SUBHITS) conf |= b;
  }
  return conf;
}

// 200us周期を micros() の締め切りで守る。
// delayMicroseconds(200) だと処理時間の分だけ周期が延び、予測の回転量が狂うため。
static inline void st_wait_until(uint32_t *next_us) {
  *next_us += STEALTH_SUB_US;
  uint32_t now = micros();
  if ((int32_t)(now - *next_us) > (int32_t)STEALTH_SUB_US) {
    *next_us = now;           // 大きく遅れた(割り込み等)ら仕切り直す
    return;
  }
  while ((int32_t)(micros() - *next_us) < 0) { }
}

// 固定モーション中・auto入口用。最大1msかけて5回読む。
// 同じセンサが2回当たった時点で1msの終わりを待たずに返す(早期確定)。
// 読んでいる間も予測方位を自機の回転で更新する。
static inline uint16_t stealth_sense_1ms(void) {
  uint8_t cnt[9] = {0,0,0,0,0,0,0,0,0};
  const uint16_t en = enemy_prof()->enable_mask & SM_ENEMY;
  uint32_t next_us = micros();

  for (uint8_t k = 0; k < STEALTH_SUBSAMPLES; k++) {
    const uint16_t raw = sensor_mask_read_fast() & en;
    const uint16_t conf = raw ? st_count_hits(raw, cnt) : 0;

    if (conf) {
      // 早期確定: 確定したセンサは即ON
      uint16_t b = 1;
      for (uint8_t i = 0; i < 9; i++, b <<= 1) {
        if (conf & b) st_score[i] = STEALTH_SCORE_MAX;
      }
      st_out |= conf;
      st_measure(conf, STEALTH_MEAS_LAG_US);
      st_pred_fresh = 1;
      stealth_last_seen_ms = millis() ? millis() : 1;
      sensor_mask = st_out;
      return conf;   // 今確定したセンサだけを返す(保持中の古い反応は混ぜない)
    }

    const uint32_t before = next_us;
    st_wait_until(&next_us);
    st_advance((uint16_t)(next_us - before));   // 実際に経過した時間だけ予測を進める
  }

  // 1msの間どれも確定しなかった: スコアを下げる(途切れの橋渡し)
  uint16_t b = 1;
  for (uint8_t i = 0; i < 9; i++, b <<= 1) {
    uint8_t sc = st_score[i];
    sc = (sc > STEALTH_SCORE_DECAY) ? (uint8_t)(sc - STEALTH_SCORE_DECAY) : 0;
    st_score[i] = sc;
    if (sc == 0) st_out &= ~b;
  }
  st_pred_fresh = 1;   // 予測方位は回転分を更新済み
  sensor_mask = st_out;
  return st_out;       // 保持中の反応(予測方位はそのまま使える)
}

// 黒/ステルス対策の捕捉・押し。first は反応した瞬間のセンサ値(読み直さずに即動く)。
// 200usごとに読み、確定したら方位を測り直し、見えない間は予測方位で追う。
// 戻り値: 1=時間いっぱい処理した, 0=見失い/中断
static inline uint8_t stealth_capture(uint16_t first) {
  first &= SM_ENEMY;
  if (!first) return 0;

  // stealth_sense_1ms() 経由なら予測方位は最新なので測り直さない。
  // それ以外(brake()経由など sensor_update() の値)の時だけ、ここで測る。
  if (!st_pred_fresh) st_measure(first, STEALTH_MEAS_LAG_US);
  st_pred_fresh = 0;
  st_last_cmd = 0xFF;   // 最初は必ずモーターに書く
  uint8_t pushing = st_command();
  uint32_t last_seen = millis();
  stealth_last_seen_ms = last_seen ? last_seen : 1;
  const uint32_t start = last_seen;
  const uint16_t en = enemy_prof()->enable_mask & SM_ENEMY;

  uint8_t cnt[9];
  uint8_t sub = STEALTH_SUBSAMPLES;   // 最初のループで1msの区切りに入る
  uint32_t next_us = micros();

  while ((uint32_t)(millis() - start) < STEALTH_CAPTURE_LIMIT_MS) {
    if (sub >= STEALTH_SUBSAMPLES) {
      // 1msごと: 非常停止・白線の確認と、1ms内カウントのリセット
      sub = 0;
      for (uint8_t i = 0; i < 9; i++) cnt[i] = 0;
      if (run_abort_check()) return 0;
      if (back_active) return 0;
      if (handle_rear_line_polling()) return 0;
    }

    const uint16_t raw = sensor_mask_read_fast() & en;
    const uint16_t conf = raw ? st_count_hits(raw, cnt) : 0;

    if (conf) {
      // 確定: 方位を測り直して即指令
      st_measure(conf, STEALTH_MEAS_LAG_US);
      pushing = st_command();
      last_seen = millis();
      stealth_last_seen_ms = last_seen ? last_seen : 1;
      sensor_mask = conf;
    } else {
      // 見えない: 予測方位で追う(予測方位は下の待ちで経過時間分進めてある)
      const uint16_t hold = pushing ? STEALTH_PUSH_HOLD_MS : STEALTH_TURN_HOLD_MS;
      if ((uint32_t)(millis() - last_seen) > hold) return 0;
      pushing = st_command();
    }

    const uint32_t before = next_us;
    st_wait_until(&next_us);
    st_advance((uint16_t)(next_us - before));   // 実際に経過した時間だけ予測を進める
    sub++;
  }

  return 1;
}

// 4. 予測探索。予測方位へ向き直り、その周りを小さく首振りする。
// 予測方位は固定モーション中も stealth_sense_1ms() が自機の回転で更新している。
static inline void stealth_predict_search(void) {
  motion_enemy_latch_clear();

  const int16_t p = st_pred_q4;
  const int16_t a = (p < 0) ? -p : p;
  const uint8_t go_left = (p < 0) ? 1 : 0;

  // 向き直り: 予測方位[deg] ÷ ピボット速度[deg/ms]
  if (a > ST_Q4(STEALTH_FRONT_DEG)) {
    const uint16_t turn_ms = (uint16_t)(a / STEALTH_PIVOT_RATE_Q4);
    if (go_left) pivot_left(turn_ms); else pivot_right(turn_ms);
    if (motion_should_abort()) return;
  }

  if (go_left) {
    pivot_left(STEALTH_SWING_MS);
    if (motion_should_abort()) return;
    pivot_right(STEALTH_SWING_MS * 2);
    if (motion_should_abort()) return;
    pivot_left(STEALTH_SWING_MS);
  } else {
    pivot_right(STEALTH_SWING_MS);
    if (motion_should_abort()) return;
    pivot_left(STEALTH_SWING_MS * 2);
    if (motion_should_abort()) return;
    pivot_right(STEALTH_SWING_MS);
  }
}

// 30°/60°/90°で見えた敵を、最短方向へ回してOS4/OS5/OS6へ入れる。
// 正面に入った瞬間、forward_interception()へ接続する。
// 戻り値: 1=何らかの捕捉/攻撃処理を実行した、0=敵なし。
static inline uint8_t capture_front(uint16_t first_mask) {
  if (!(safety_ok && sys_state == SYS_RUN)) return 1;
  if (first_mask == 0) return 0;

  const EnemyProfile *p = enemy_prof();
  uint16_t limit_ms = p->capture_wide_ms;

  if (first_mask & SM_FRONT) {
    forward_interception();
    return 1;
  }

  if (first_mask & SM_LEFT_NEAR) {
    // 左30°: 逆転ピボットではなく、前進成分を残して最短で正面化する。
    motorA_set(1, p->near_trim_spd);
    motorB_set(1, fwd_spd_R);
    limit_ms = p->capture_near_ms;
  } else if (first_mask & SM_RIGHT_NEAR) {
    // 右30°: 前進成分を残して右へ寄せる。
    motorA_set(1, fwd_spd_L);
    motorB_set(1, p->near_trim_spd);
    limit_ms = p->capture_near_ms;
  } else if (first_mask & SM_LEFT_WIDE) {
    // 左60°/90°: 角度が大きいのでピボットで正面へ入れる。
    motorA_set(0, pivot_spd_L);
    motorB_set(1, pivot_spd_R);
    limit_ms = p->capture_wide_ms;
  } else if (first_mask & SM_RIGHT_WIDE) {
    // 右60°/90°: 角度が大きいのでピボットで正面へ入れる。
    motorA_set(1, pivot_spd_L);
    motorB_set(0, pivot_spd_R);
    limit_ms = p->capture_wide_ms;
  } else {
    return 0;
  }

  uint8_t lost_ms = 0;

  for (uint16_t t = 0; t < limit_ms; t++) {
    if (run_abort_check()) return 1;
    if (back_active) return 1;

    sensor_update();
    const uint16_t m = sensor_mask;

    if (m & SM_FRONT) {
      forward_interception();
      return 1;
    }

    // 旋回中に完全ロストしたら、少しだけ慣性で続ける。長く粘らない。
    if (m & SM_ENEMY) lost_ms = 0;
    else if (++lost_ms >= enemy_prof()->lost_confirm_ms) return 1;

    delay_ms(1);
  }

  return 1;
}


// 固定モーション中(forward/right など)に敵を見つけた時の入口。
// [変更] 敵種別プロファイルで反応の仕方を切り替える。
//   CAP_CENTER_LOCK(三枚刃): 中心ロックで振ってから中心追従で押す。
//   CAP_FLAG(旗)          : 内側優先の旗対策捕捉。
//   CAP_STD               : 従来どおり capture_front()。
// first_mask: 検出した瞬間のセンサ値。読み直すと短い反応(黒い相手)が消えていることがあるので、
// 検出した値そのままで反応を始める。
static inline void enemy_react_mask(uint16_t first_mask) {
  const uint16_t m = first_mask & SM_ENEMY;
  if (!m) return;

  switch (enemy_prof()->capture_style) {
    case CAP_CENTER_LOCK:
      if (center_lock()) {
        if (enemy_type == ENEMY_BLADE3) blade3_forward_interception();
        else                            forward_interception();
      }
      return;

    case CAP_FLAG:
      flag_capture();
      return;

    case CAP_STEALTH:
      stealth_capture(m);
      return;

    default:
      capture_front(m);
      return;
  }
}

static inline void enemy_react(void) {
  sensor_update();
  enemy_react_mask(sensor_mask);
}

// 固定動作中の待ち時間を、1ms単位のセンサ監視付き待ちにする。
// 戻り値: 1=敵/白線/停止要求で固定動作を中断, 0=予定時間完了
static inline uint8_t responsive_motion_wait_ms(uint16_t ms) {
  while (ms--) {
    if (run_abort_check()) return 1;

    // FRS/FLS外部割り込みによる白線バックが始まったら、固定動作を上書きしない。
    if (back_active) return 1;

    if (!radio_mode && !motion_blind) {
      const EnemyProfile *p = enemy_prof();

      if (p->capture_style == CAP_STEALTH) {
        // 黒/ステルス: 1msの待ちの間に5回読んでフィルタ(stealth_sense_1ms)。
        const uint16_t m = stealth_sense_1ms();
        if (m & p->motion_react_mask) {
          motion_enemy_latch = 1;
          enemy_react_mask(m);
          return 1;
        }
        continue;   // 読み取りで約1ms経過しているので delay は不要
      }

      sensor_update();

      // どのセンサで固定動作を中断するかは敵種別プロファイルの motion_react_mask。
      if (sensor_mask & p->motion_react_mask) {
        motion_enemy_latch = 1;
        enemy_react_mask(sensor_mask);
        return 1;
      }
    }

    delay_ms(MOTION_POLL_STEP_MS);
  }
  return 0;
}

static inline void forward(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = 0;
  free_200us();
  motorA_set(1, fwd_spd_L);
  motorB_set(1, fwd_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void left(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = -STEALTH_TURN_RATE_Q4;
  free_200us();
  motorA_set(1, left_spd_L);
  motorB_set(1, left_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void right(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = STEALTH_TURN_RATE_Q4;
  free_200us();
  motorA_set(1, right_spd_L);
  motorB_set(1, right_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void back(uint16_t ms) {
  // 後退中もOSを見る。敵が見えたら固定後退をやめて向き直る。
  if (motion_latch_handle()) return;
  own_yaw_q4 = 0;
  free_200us();
  motorA_set(0, back_spd_L);
  motorB_set(0, back_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void pivot_left(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = -STEALTH_PIVOT_RATE_Q4;
  free_200us();
  motorA_set(0, pivot_spd_L);
  motorB_set(1, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void pivot_right(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = STEALTH_PIVOT_RATE_Q4;
  free_200us();
  motorA_set(1, pivot_spd_L);
  motorB_set(0, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void spin_left(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = -STEALTH_PIVOT_RATE_Q4;
  free_200us();
  motorA_set(0, pivot_spd_L);
  motorB_set(1, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void spin_right(uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = STEALTH_PIVOT_RATE_Q4;
  free_200us();
  motorA_set(1, pivot_spd_L);
  motorB_set(0, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

// 弧を描いて前進する(両輪前進・左右で速度差)。spdL=左輪, spdR=右輪。
// 左輪が速いと右へ曲がる、右輪が速いと左へ曲がる。
static inline void arc_ms(uint8_t spdL, uint8_t spdR, uint16_t ms) {
  if (motion_latch_handle()) return;
  own_yaw_q4 = 0;   // 弧の回転量は速度差しだいなので予測には使わない
  free_200us();
  motorA_set(1, spdL);
  motorB_set(1, spdR);
  responsive_motion_wait_ms(ms);
}

static inline void brake(uint16_t ms) {
  if (motion_enemy_latch && sys_state == SYS_RUN && enemy_detected_raw()) {
    enemy_react();
    return;
  }
  brake();
  responsive_motion_wait_ms(ms);
}

/* ================= FRS/FLS 前白線センサー非常バック割り込みフラグ ============ */
volatile uint8_t edge_flags = 0;      // bit0=FRS(PD2), bit1=FLS(PD3)
volatile uint8_t edge_event = 0;
volatile uint8_t back_active = 0;
volatile uint32_t back_until = 0;

/************************ 緊急停止 ******************************/
static inline void emergency_stop(void) {
  uint8_t sreg = SREG;
  cli();

  // モータは最優先で完全停止
  force_motor_stop_raw();//モーターロック
  PHASE_A_PORT &= ~(1 << PHASE_A_BIT);
  PHASE_B_PORT &= ~(1 << PHASE_B_BIT);

  // 非常バック/制御状態をリセット
  edge_flags = 0;
  edge_event = 0;
  back_active = 0;

  // safetyを取り消し、次はタクト選択からやり直す
  safety_ok = false;
  stop_requested = false;
  motion_blind = 0;
  flag_side_active = 0;

  // 自律はタクト選択(段階1)へ、ラジコンはSafety待ちへ戻す。
  sys_state = radio_mode ? SYS_WAIT_SAFETY : SYS_SELECT_ENEMY;
  pb0_start_armed = 0;
  run_first_done = radio_mode ? 1 : 0;
  rc_receiver_reset();

  // 停止理由表示：赤高速点滅。タクト操作開始で消灯へ戻す。
  stop_blink_latch = 1;
  led_set_state(LED_RED_BLINK_FAST);

  SREG = sreg;

  // 選択表示をリセット(段階1: LED1〜6消灯・7セグ消灯 / ラジコン: 7セグ4)
  mode_led_all_off();
  if (radio_mode) showDigit(4);
  else            seg_blank();
}

/************************ 白線割り込み *************************************/
  // 最初に入った白線割り込みだけ採用する。
ISR(INT2_vect) {  // FRS = 右前白線センサー(PD2)
  if (back_active) return;
  if (!(safety_ok && sys_state == SYS_RUN) || stop_requested) return;  // 非常停止中はバックしない
  if (!front_line_active(FRS_BIT)) return;  // PB2の論理反転を反映して白線か再確認

  edge_flags = (1 << 0);
  edge_event = 1;
  if (radio_mode) rc_receiver_reset();

  // FRSのみ：右前が白線。高速バック
  TCCR3A |= (1 << COM3A1) | (1 << COM3B1);
  PHASE_A_PORT &= ~(1 << PHASE_A_BIT);
  PHASE_B_PORT &= ~(1 << PHASE_B_BIT);
  OCR3A = duty_from_u8(254);
  OCR3B = duty_from_u8(254);

  back_active = 1;
  back_until = millis() + FRONT_LINE_BACK_MS;
}

ISR(INT3_vect) {  // FLS = 左前白線センサー(PD3)
  if (back_active) return;
  if (!(safety_ok && sys_state == SYS_RUN) || stop_requested) return;  // 非常停止中はバックしない
  if (!front_line_active(FLS_BIT)) return;  // PB2の論理反転を反映して白線か再確認

  edge_flags = (1 << 1);
  edge_event = 1;
  if (radio_mode) rc_receiver_reset();

  // FLSのみ：左前が白線。高速バック
  TCCR3A |= (1 << COM3A1) | (1 << COM3B1);
  PHASE_A_PORT &= ~(1 << PHASE_A_BIT);
  PHASE_B_PORT &= ~(1 << PHASE_B_BIT);
  OCR3A = duty_from_u8(254);
  OCR3B = duty_from_u8(254);

  back_active = 1;
  back_until = millis() + FRONT_LINE_BACK_MS;
}

static inline void edge_int_init(void) {
  // FRS(PD2) / FLS(PD3) 入力PUP
  DDRD &= ~((1 << FRS_BIT) | (1 << FLS_BIT));
  PORTD |= (1 << FRS_BIT) | (1 << FLS_BIT);

  // PB2 OFF: LOW=白線 → falling edge
  // PB2 ON : HIGH=白線 → rising edge
  EICRA &= ~((1 << ISC20) | (1 << ISC21) | (1 << ISC30) | (1 << ISC31));
  if (dip_line_invert) {
    EICRA |= (1 << ISC20) | (1 << ISC21) | (1 << ISC30) | (1 << ISC31); // rising
  } else {
    EICRA |= (1 << ISC21) | (1 << ISC31); // falling
  }

  EIMSK |= (1 << INT2) | (1 << INT3);
}

/*白線検知後*/
static inline void After_line_detection(void) {
  if (!back_active) return;

  // 白線復帰中は敵追尾ラッチより白線復帰を優先する。
  motion_enemy_latch_clear();

  // まだISRで高速白線バック中なら何もしない。
  uint32_t until;
  {
    const uint8_t s0 = SREG;
    cli();
    until = back_until;
    SREG = s0;
  }
  if ((int32_t)(millis() - until) < 0) return;

  // [修正] back_until(32bit)の読み出しとback_active解除を割り込み禁止で行う
  uint8_t sreg = SREG;
  cli();
  const uint8_t flags = edge_flags;
  edge_flags = 0;
  edge_event = 0;
  back_active = 0;
  SREG = sreg;

  // 高速白線バック終了。
  brake();

  if (!(safety_ok && sys_state == SYS_RUN)) return;
  if (stop_requested) return;

  // 最初に反応した前白線センサーだけで復帰方向を決める。
  // FRS = 右前白線 → 左へ両輪旋回で振り返り。
  if (flags & (1 << 0)) {
    spin_left(FRONT_LINE_TURN_MS);
    brake();
    return;
  }

  // FLS = 左前白線 → 右へ両輪旋回で振り返り。
  if (flags & (1 << 1)) {
    spin_right(FRONT_LINE_TURN_MS);
    brake();
    return;
  }
}

/***********************後ろラインセンサー**********************/
static inline uint8_t brs_on(void) {
  // PB4=ON時のPE7はRC CH_B(右モータ)なので、後方白線としては絶対に読まない。
  if (radio_mode) return 0;
  // BRS = 右後ろ白線センサー(PE7)。PB2で論理反転可能。
  const uint8_t raw_low = ((PINE & (1 << BRS_BIT)) == 0) ? 1 : 0;
  return dip_line_invert ? (raw_low ? 0 : 1) : raw_low;
}

static inline uint8_t bls_on(void) {
  // PB4=ON時のPE6はRC CH_A(左モータ)なので、後方白線としては絶対に読まない。
  if (radio_mode) return 0;
  // BLS = 左後ろ白線センサー(PE6)。PB2で論理反転可能。
  const uint8_t raw_low = ((PINE & (1 << BLS_BIT)) == 0) ? 1 : 0;
  return dip_line_invert ? (raw_low ? 0 : 1) : raw_low;
}

static inline void escape_from_brs_rear_line(void) {
  // BRS = 右後ろ白線センサー検知。
  // 後ろ側が白線にかかっているため、即前進して土俵内へ戻して停止する。
  motion_enemy_latch_clear();
  spin_left(REAR_LINE_MS);
  forward(REAR_LINE_FORWARD_MS);
  brake();
}

static inline void escape_from_bls_rear_line(void) {
  // BLS = 左後ろ白線センサー検知。
  // 後ろ側が白線にかかっているため、即前進して土俵内へ戻して停止する。
  motion_enemy_latch_clear();
  spin_right(REAR_LINE_MS);
  forward(REAR_LINE_FORWARD_MS);
  brake();
}

static inline void escape_from_both_rear_line(void) {
  // BRS/BLS両方検知。
  // 後ろ全体が白線にかかっているため、即前進して土俵内へ戻して停止する。
  motion_enemy_latch_clear();
  forward(REAR_LINE_FORWARD_MS);
  brake();
}

static inline uint8_t handle_rear_line_polling(void) {
  // PB4=ON時はPE6/PE7をRC受信機に使うため、後方白線判定を完全停止する。
  if (radio_mode) return 0;

  // 後ろ白線センサーは外部割り込みではないため、RUN中に通常ポーリングする。
  // BRSのみ / BLSのみ / 両方検知の3系統で分岐する。
  if (!(safety_ok && sys_state == SYS_RUN)) return 0;
  if (back_active) return 0;

  const uint8_t brs = brs_on();
  const uint8_t bls = bls_on();

  if (brs && bls) {
    escape_from_both_rear_line();
    return 1;
  }

  if (brs) {
    escape_from_brs_rear_line();
    return 1;
  }

  if (bls) {
    escape_from_bls_rear_line();
    return 1;
  }

  return 0;
}

/* ===================== 対物センサー入力初期化 =====================
   OSセンサーは内部PULLUP前提。LOWを検出として扱う。
*/
static inline void sensors_init(void) {
  DDRF &= ~((1 << PF0) | (1 << PF1) | (1 << PF2) | (1 << PF3) |
            (1 << PF4) | (1 << PF5) | (1 << PF6) | (1 << PF7));
  PORTF |= ((1 << PF0) | (1 << PF1) | (1 << PF2) | (1 << PF3) |
            (1 << PF4) | (1 << PF5) | (1 << PF6) | (1 << PF7));

  DDRA &= ~((1 << PA0) | (1 << PA1));
  PORTA |= ((1 << PA0) | (1 << PA1));
}

/* ===================== 軽量センサポーリング =====================
   高速判定は sensor_mask を使う。
*/

// 対物センサーを高速に読む。
// PINF/PINAをそれぞれ1回だけ読み、OS1〜OS10をbit0〜bit9へ詰める。
static inline uint16_t sensor_mask_read_fast(void) {
  // PB3 ONのときだけ対物センサを無効化する。
  // PB4=ON, PB3=OFF の「自ラジ」では将来この読出しを利用できるが、
  // 現段階の self_radio_assist_task() はこの関数を呼ばないため走行には影響しない。
  // PB4=ON, PB3=ON の「通常ラジコン」ではここで0を返す。
  if (dip_sensor_off) return 0;

  const uint8_t pf = PINF;
  const uint8_t pa = PINA;
  uint16_t m = 0;

  if ((pf & (1 << PF0)) == 0) m |= SM_OS1;
  if ((pf & (1 << PF1)) == 0) m |= SM_OS2;
  if ((pf & (1 << PF2)) == 0) m |= SM_OS3;
  if ((pf & (1 << PF3)) == 0) m |= SM_OS4;
  if ((pf & (1 << PF4)) == 0) m |= SM_OS5;
  if ((pf & (1 << PF5)) == 0) m |= SM_OS6;
  if ((pf & (1 << PF6)) == 0) m |= SM_OS7;
  if ((pf & (1 << PF7)) == 0) m |= SM_OS8;
  if ((pa & (1 << PA0)) == 0) m |= SM_OS9;
  if ((pa & (1 << PA1)) == 0) m |= SM_OS10;

  return m;
}

// 敵種別プロファイルのフィルタを通した値を sensor_mask に入れる。
// 捕捉・追撃・固定モーション・探索など、sensor_update() を使う全処理に効く。
static inline void sensor_update(void) {
  const EnemyProfile *p = enemy_prof();
  const uint16_t raw = sensor_mask_read_fast() & p->enable_mask;

  // confirm=1, hold=0 はフィルタ無し(従来と完全に同じ即時値)。
  if (p->confirm_ms <= 1 && p->hold_ms == 0) {
    sf_out = raw;
    sensor_mask = raw;
    return;
  }

  // フィルタは1msに1回だけ進める(同じms内で何度呼んでも数え過ぎない)。
  const uint16_t now = (uint16_t)millis();
  if (now == sf_last_ms) {
    sensor_mask = sf_out;
    return;
  }
  sf_last_ms = now;

  const uint8_t confirm = (p->confirm_ms == 0) ? 1 : p->confirm_ms;
  uint16_t out = 0;

  for (uint8_t i = 0; i < 10; i++) {
    const uint16_t bit = (1U << i);
    const uint8_t prev = (sf_out & bit) ? 1 : 0;

    if (raw & bit) {
      sf_off_cnt[i] = 0;
      if (sf_on_cnt[i] < 255) sf_on_cnt[i]++;
      // 確定時間に達したらON。達していなくても保持中(前回ON)ならONのまま。
      if (sf_on_cnt[i] >= confirm || prev) out |= bit;
    } else {
      sf_on_cnt[i] = 0;
      if (sf_off_cnt[i] < 255) sf_off_cnt[i]++;
      // 保持時間内なら前回の状態を維持。
      if (prev && sf_off_cnt[i] <= p->hold_ms) out |= bit;
    }
  }

  sf_out = out;
  sensor_mask = out;
}


/* ===================== 開始前センサ確認 =====================
   Safety前 / READY中のLED表示用。
   OS4/OS5/OS6 = 正面左・正面・正面右。
*/
static inline uint8_t pre_front_sensor_detected(void) {
  sensor_update();
  return ((sensor_mask & SM_FRONT) != 0);
}

// 対物センサの瞬間値で敵検出を確認する。
// 探索動作中にセンサが反応したら、次ループでα–β追尾へ入れるために使う。
// [変更] 敵種別プロファイルのフィルタを通した値で判定する。
static inline uint8_t enemy_detected_raw(void){
  sensor_update();
  return ((sensor_mask & SM_ENEMY) != 0);
}

// 敵が見つからない時の基本探索。
// search()内の forward/pivot も1msごとにOSを読む。
// 各_ms()末尾にはbrakeを入れていないため、free_200us()で電流ピークを抑える。
static inline void search(void){
  // [修正] 探索開始時に前回の敵ラッチを消す。見失い後は必ず探索から再開する。
  motion_enemy_latch_clear();

  // 各ステップ後: 途中で敵に反応した(latch=1)か、今敵が見えていれば
  // 探索を打ち切って auto_mode() へ戻し、次ループで捕捉/追撃させる。
  forward(8);
  free_200us();
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_left(25);
  free_200us();
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_right(50);
  free_200us();
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_left(25);
  free_200us();
  if (motion_should_abort() || enemy_detected_raw()) return;

  forward(8);
  free_200us();
}

/* ===================== FIRST戦術例（時間指定モーション専用） ===================== */
static inline void kunoji_right(void){
  // 右から入るくの字。固定モーション中もOSセンサ反応あり。
  right(80);
  if (motion_should_abort()) return;

  forward(120);
  if (motion_should_abort()) return;

  left(60);
  if (motion_should_abort()) return;

  forward(160);
}

static inline void kunoji_left_ms(void){
  // 左から入るくの字。kunoji_right()の左右反転。
  left(80);
  if (motion_should_abort()) return;

  forward(120);
  if (motion_should_abort()) return;

  right(60);
  if (motion_should_abort()) return;

  forward(160);
}

static inline void konoji_right(void){
  // 右側から回り込むコの字。固定モーション中もOSセンサ反応あり。
  right(100);
  if (motion_should_abort()) return;

  forward(120);
  if (motion_should_abort()) return;

  left(120);
  if (motion_should_abort()) return;

  forward(180);
}

static inline void konoji_left_ms(void){
  // 左側から回り込むコの字。konoji_right()の左右反転。
  left(100);
  if (motion_should_abort()) return;

  forward(120);
  if (motion_should_abort()) return;

  right(120);
  if (motion_should_abort()) return;

  forward(180);
}

static inline void fast_center_attack_ms(void){
  // 前進中もOSセンサを読む。正面捕捉時はenemy_react()側で前進追撃へ入る。
  forward(260);
}

static inline void shake_search_ms(void){
  // 振り探索中もOSセンサを読む。敵検知したら残りの振り動作は止める。
  pivot_left(90);
  if (motion_should_abort()) return;

  pivot_right(140);
  if (motion_should_abort()) return;

  pivot_left(70);
}
/* ===================== 自動制御 =====================
   基本方針:
     1. 白線/stop/Safetyは上位処理を優先
     2. 敵が見えたら sensor_mask だけで即反応
     3. enemy_type に応じて敵別autoへ分岐する
     4. 各auto_mode_*()は雛形として作成済み。後で中身だけ詰める
*/
// EnemyType / enemy_type は「敵種別プロファイル」の節へ移動

// 各auto関数の先頭で使う共通ガード。
static inline uint8_t auto_common_guard(void) {
  if (run_abort_check()) return 1;
  if (back_active) return 1;
  return 0;
}

// 初動が終わって敵種別 auto に入る瞬間に呼ぶ。
// 初動中は通常設定で動いていたので、敵種別用のフィルタ・追跡状態をまっさらにする。
// (自機の回転 own_yaw_q4 は直前の動きを表すので残す)
static inline void auto_phase_begin(void) {
  for (uint8_t i = 0; i < 10; i++) {
    sf_on_cnt[i] = 0;
    sf_off_cnt[i] = 0;
  }
  sf_out = 0;
  for (uint8_t i = 0; i < 9; i++) st_score[i] = 0;
  st_out = 0;
  st_pred_q4 = 0;
  st_pred_fresh = 0;
  st_adv_acc = 0;
  st_last_cmd = 0xFF;
  stealth_last_seen_ms = 0;
  flag_left_seen_ms = 0;
  flag_right_seen_ms = 0;
}

// 通常型: 30°/60°/90°から最短で正面3センサへ入れ、正面捕捉後に押す。
void auto_mode_normal(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;

    if (m & SM_FRONT) {
      forward_interception();
      return;
    }

    if (m & (SM_LEFT_NEAR | SM_RIGHT_NEAR)) {
      capture_front(m & (SM_LEFT_NEAR | SM_RIGHT_NEAR));
      return;
    }

    capture_front(m);
    return;
  }

  search();
}

// 三枚刃の展開判断用。
// OS3/OS4の左側群とOS6/OS7の右側群を同時に捕まえ、さらに正面も見えている状態。
// 今は動作分岐には使わず、後で専用処理を入れるための判断材料として残す。
static inline uint8_t blade3_wide_capture_now(uint16_t m) {
  const uint8_t left_side  = (m & (SM_OS3 | SM_OS4)) ? 1 : 0;
  const uint8_t right_side = (m & (SM_OS6 | SM_OS7)) ? 1 : 0;
  const uint8_t front      = (m & SM_FRONT) ? 1 : 0;

  return (left_side && right_side && front);
}

// 三枚刃型: [変更] 中心ロック方式。
//   1. どのセンサが反応しても、反応センサ全部の平均角度=相手の中心を出す
//      (刃が広がって OS2/OS3/OS7/OS8 など広く反応しても中心は相手の本体側になる)
//   2. 中心が正面に入るまで機体を振る(center_lock)
//   3. ロックしたら中心で舵を取りながら押す。正面帯に居続けたらコの字で回り込む
//      (blade3_forward_interception)
//   以前の「OS2/OS3→右くの字、OS7/OS8→左くの字」の分岐はやめた。
//   kunoji_*/konoji_* は Retry とコの字回り込みで引き続き使う。
void auto_mode_blade3(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;
    if (center_lock()) {
      blade3_forward_interception();
    }
    return;
  }

  search();
}

// 高速型: 大きく探しすぎない。現時点では通常捕捉へフォールバックする雛形。
void auto_mode_fast(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;
    capture_front(m);
    return;
  }

  // 後で「短い首振り＋待ち」に差し替える場所。
  search();
}

// 旗型: 内側センサ優先で本体を狙い、正面確認してから正面押し/横取り。
// 詳細は「旗対策」の節。固定モーション中は正面+30°だけで反応する(プロファイル表)。
void auto_mode_flag(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;
    flag_capture();
    return;
  }

  search();
}

// 重量型: 正面押し合いを長く続けず、当て直し・角度作りへ拡張する雛形。
void auto_mode_heavy(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;

    if (m & SM_FRONT) {
      // 後で「短く当てる→角度を作る」に差し替える場所。
      forward_interception();
      return;
    }

    capture_front(m);
    return;
  }

  search();
}

// 鏡面型(黒/ステルス): 反応速度優先。詳細は「黒/ステルス対策」の節。
//   反応あり         → stealth_capture()(見えた瞬間のセンサで即動く)
//   見失って間もない → stealth_predict_search()(最後の方向へ向き直って首振り)
//   それ以外         → 通常の search()(中の固定モーションも stealth_sense_1ms で反応)
void auto_mode_mirror(void) {
  if (auto_common_guard()) return;

  const uint16_t m = stealth_sense_1ms();

  if (m) {
    motion_enemy_latch = 0;
    stealth_capture(m);
    return;
  }

  if (stealth_last_seen_ms != 0 &&
      (uint32_t)(millis() - stealth_last_seen_ms) <= STEALTH_PREDICT_MS) {
    stealth_predict_search();
    return;
  }

  search();
}

// loop()から呼ばれる入口。SWで選んだ enemy_type に応じたautoを使う。
void auto_mode(void) {
  switch (enemy_type) {
    case ENEMY_BLADE3:
      auto_mode_blade3();
      break;

    case ENEMY_FAST:
      auto_mode_fast();
      break;

    case ENEMY_FLAG:
      auto_mode_flag();
      break;

    case ENEMY_HEAVY:
      auto_mode_heavy();
      break;

    case ENEMY_MIRROR:
      auto_mode_mirror();
      break;

    case ENEMY_NORMAL:
    default:
      auto_mode_normal();
      break;
  }
}


/* ===================== Safety前モード選択 =====================
   段階1 (SYS_SELECT_ENEMY) : 敵種別の選択
     SW1〜SW6 を長押し(700ms)で確定。対応LEDを点灯し、7セグに0を出して段階2へ。
       SW1:通常  SW2:三枚刃  SW3:高速型  SW4:旗  SW5:重量型  SW6:鏡面型
   段階2 (SYS_SELECT_ACTION): 初期動作の選択
     段階1で長押ししたSWだけで操作する(他のSWは無視)。
     短押し1回ごとに番号+1して7セグに表示。0から開始、9の次は0。
     同じSWの長押し(700ms)で確定 → safety待ちへ。
     短押しは「離した時」に判定するので、確定の長押しで番号が進むことはない。
   safety待ち / PB0待ち: 敵種別LEDを250ms周期で点滅し続ける。7セグは番号のまま。
   SW1+SW6 同時押し: 段階2 / safety待ちから段階1へ戻る。
*/
typedef void (*ModeFunc)(void);

// 敵種別関数。段階1の選択で enemy_type を切り替える。
// RUN中の実際の動作分岐は auto_mode() 側で行う。
void Anti_Normal(void) { enemy_type = ENEMY_NORMAL; }  // SW1: 通常
void Anti_Blade3(void) { enemy_type = ENEMY_BLADE3; }  // SW2: 三枚刃
void Anti_Fast(void)   { enemy_type = ENEMY_FAST;   }  // SW3: 高速型
void Anti_Flag(void)   { enemy_type = ENEMY_FLAG;   }  // SW4: 旗
void Anti_Heavy(void)  { enemy_type = ENEMY_HEAVY;  }  // SW5: 重量型
void Anti_mirror(void) { enemy_type = ENEMY_MIRROR; }  // SW6: 鏡面型

static ModeFunc enemy_funcs[6] = {
  Anti_Normal,  // SW1
  Anti_Blade3,  // SW2
  Anti_Fast,    // SW3
  Anti_Flag,    // SW4
  Anti_Heavy,   // SW5
  Anti_mirror   // SW6
};

/* ===================== 初期動作(FIRST) 雛形 =====================
   RUN開始直後に1回だけ呼ばれ、戻ったら auto_mode() に入る。
   中身は forward(ms) / left(ms) / right(ms) / back(ms) / pivot_*(ms) などの
   時間指定モーションで組む。これらは1msごとにOSセンサーを見ており、
   敵を見つけると enemy_react() で捕捉へ移る。
   複数ステップにする時は、各ステップの後に
     if (motion_should_abort()) return;
   を入れて、敵検知・白線・stop で残りの動作を打ち切ること。
*/

// 0: 待ち。何もせず auto_mode() へ(敵が来るまで探索/待機)。
void Auto_wait(void) {
  // TODO
}

// 1: 左バック。開始直後に左後方へ下がって相手の突進をかわす。
void Left_back(void) {
  // TODO 例: back(ms); if (motion_should_abort()) return; pivot_left(ms);
}

// 2: 左突撃。左斜め前へ出て相手の側面を取りに行く。
void Left_charge(void) {
  // TODO 例: left(ms); if (motion_should_abort()) return; forward(ms);
}

// 3: 左V字カーブ。左へ振ってから鋭く切り返して相手へ向かう。
void Left_V_curve(void) {
  // TODO
}

// 4: 左U字カーブ。左側から大きく回り込んで相手の側面・背面へ。
void Left_U_curve(void) {
  // TODO
}

// 5: 右バック。Left_back の左右反転。
void Right_back(void) {
  // TODO
}

// 6: 右突撃。Left_charge の左右反転。
void Right_charge(void) {
  // TODO
}

// 7: 右V字カーブ。Left_V_curve の左右反転。
void Right_V_curve(void) {
  // TODO
}

// 8: 右U字カーブ。Left_U_curve の左右反転。
void Right_U_curve(void) {
  // TODO
}

// 9: 乱舞(Rush) 高速回り込み。
//   参考動画(おまえわもうしんでいる)の黒い機体の動き(30fpsで解析):
//     動き出し〜約0.1秒  その場で相手に対して約60°ピボット
//     約0.1〜0.27秒     相手の横を全速の弧で駆け抜け、相手の後ろまで回り込む
//     約0.3秒           後ろで改めてピボットして相手に向き、背後から押し出す
//
//   0. 方向決め: センサを見て、相手が寄っていない側(余裕がある側)から回る。
//      開始前(PB0待ちのREADY中)からずっとセンサを見ておき(rush_presense_update)、
//      開始直後に RUSH_SENSE_MS だけ読み足して決める。開始してから長く見ないので出遅れない。
//        左寄りに見える(OS1〜OS4) → 右から回る
//        右寄りに見える(OS6〜OS9) → 左から回る
//        正面(OS5)だけ・左右同じ・何も見えない → RUSH_DIR_DEFAULT_LEFT の側
//   1. 外へ向く(相手に対して約60°ピボット) … 敵センサを見ない
//   2. 相手の横を弧で駆け抜ける        … 敵センサを見ない
//   3. 相手の後ろまで回り込んだら初動は終わり → enemy_type に応じた auto へ。
//      相手への向き直り・捕捉・押し(正面を捕らえ続ける間は押し続ける)・Retry は auto が行う。
//
//   1,2は motion_blind で敵センサを見ない。開始時は相手が正面に見えているので、
//   見ていると最初の1msで捕捉に入ってしまい回り込めないため。白線・stop・PB0は効く。
//   ※時間は動画のタイミングを目安にした仮の値。自機の速さ・相手との距離に合わせて実機で調整。
#define RUSH_DIR_DEFAULT_LEFT   1U    // 判断がつかない時: 1=左から / 0=右から
#define RUSH_SENSE_MS           2U    // 開始直後に読み足す時間(1ms単位)
#define RUSH_SIDE_MARGIN       32U    // 左右の差がこれ以上ある時だけ寄っていると判断
#define RUSH_OUT_DEG           60U    // 1. 外へ向く角度[deg](相手に対して)
// ピボット時間は角度と自機のピボット速度(STEALTH_PIVOT_RATE_Q4)から計算する。
// ピボット速度を実測して STEALTH_PIVOT_RATE_Q4 を直せば、ここも自動で合う。
#define RUSH_OUT_MS  ((uint16_t)((RUSH_OUT_DEG * 16U) / STEALTH_PIVOT_RATE_Q4))
#define RUSH_ARC_MS           200U    // 2. 弧で駆け抜ける時間
#define RUSH_ARC_OUTER        255U    // 2. 弧の外輪速度
#define RUSH_ARC_INNER        150U    // 2. 弧の内輪速度(小さいほど急カーブ・小回り)

// 相手がどちら側に寄っているかの記録(直近約16msの移動平均。1msごとに更新)
static uint16_t rush_left_score = 0;
static uint16_t rush_right_score = 0;

// READY中(PB0待ち)と Rush 開始直後に1msごとに呼ぶ。センサを読むだけでモーターは動かさない。
static inline void rush_presense_update(void) {
  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;
  const uint8_t l = (m & (SM_OS1 | SM_OS2 | SM_OS3 | SM_OS4)) ? 1 : 0;
  const uint8_t r = (m & (SM_OS6 | SM_OS7 | SM_OS8 | SM_OS9)) ? 1 : 0;

  // score = score*15/16 + (見えた ? 16 : 0)  → 見え続けると約256に近づく
  rush_left_score  = rush_left_score  - (rush_left_score  >> 4) + (l ? 16 : 0);
  rush_right_score = rush_right_score - (rush_right_score >> 4) + (r ? 16 : 0);
}

// 回り込む側を決める。戻り値: 1=左から回る, 0=右から回る
static inline uint8_t rush_choose_left(void) {
  for (uint8_t k = 0; k < RUSH_SENSE_MS; k++) {
    rush_presense_update();
    delay_ms(1);
  }

  if (rush_left_score  > rush_right_score + RUSH_SIDE_MARGIN) return 0;  // 相手が左寄り → 右から
  if (rush_right_score > rush_left_score  + RUSH_SIDE_MARGIN) return 1;  // 相手が右寄り → 左から
  return RUSH_DIR_DEFAULT_LEFT;
}

void Rush(void) {
  motion_enemy_latch_clear();

  // 0. 方向決め
  const uint8_t go_left = rush_choose_left();
  if (run_abort_check() || back_active) return;

  // 1,2 外回り: 敵センサを見ずに走る
  motion_blind = 1;
  if (go_left) {
    pivot_left(RUSH_OUT_MS);                                   // 左へ向く
    if (!run_abort_check() && !back_active)
      arc_ms(RUSH_ARC_OUTER, RUSH_ARC_INNER, RUSH_ARC_MS);     // 左輪が速い=右へ曲がりながら回り込む
  } else {
    pivot_right(RUSH_OUT_MS);                                  // 右へ向く
    if (!run_abort_check() && !back_active)
      arc_ms(RUSH_ARC_INNER, RUSH_ARC_OUTER, RUSH_ARC_MS);     // 右輪が速い=左へ曲がりながら回り込む
  }
  motion_blind = 0;

  // 3. 後ろまで回り込んだ → 初動終わり。ラッチを消して auto(敵種別)へ渡す。
  motion_enemy_latch_clear();
}

#define FIRST_ACTION_COUNT 10
static ModeFunc first_action_funcs[FIRST_ACTION_COUNT] = {
  Auto_wait,      // 0
  Left_back,      // 1
  Left_charge,    // 2
  Left_V_curve,   // 3
  Left_U_curve,   // 4
  Right_back,     // 5
  Right_charge,   // 6
  Right_V_curve,  // 7
  Right_U_curve,  // 8
  Rush            // 9
};

static volatile uint8_t selected_enemy = 255;   // 段階1で長押ししたSW(0〜5)
static volatile uint8_t selected_action = 0;    // 段階2の番号(0〜9)
static ModeFunc selected_first_action_func = Auto_wait;

#define LONG_PRESS_MS 700UL
#define BLINK_INTERVAL_MS 250UL
#define SW_DEBOUNCE_MS 20UL   // 段階2の短押しカウント用チャタリング除去

static inline uint8_t switch_pressed_index(uint8_t idx) {
  switch (idx) {
    case 0: return (PIND & (1 << PD5)) == 0;  // SW1
    case 1: return (PIND & (1 << PD7)) == 0;  // SW2
    case 2: return (PING & (1 << PG1)) == 0;  // SW3
    case 3: return (PINC & (1 << PC1)) == 0;  // SW4
    case 4: return (PINC & (1 << PC3)) == 0;  // SW5
    case 5: return (PINC & (1 << PC5)) == 0;  // SW6
    default: return 0;
  }
}

static inline uint8_t any_switch_pressed(void) {
  for (uint8_t i = 0; i < 6; i++) {
    if (switch_pressed_index(i)) return 1;
  }
  return 0;
}

static inline void mode_led_set(uint8_t idx, uint8_t on) {
  volatile uint8_t *port = 0;
  uint8_t bit = 0;

  switch (idx) {
    case 0: port = &PORTD; bit = PD4; break; // LED1
    case 1: port = &PORTD; bit = PD6; break; // LED2
    case 2: port = &PORTG; bit = PG0; break; // LED3
    case 3: port = &PORTC; bit = PC0; break; // LED4
    case 4: port = &PORTC; bit = PC2; break; // LED5
    case 5: port = &PORTC; bit = PC4; break; // LED6
    default: return;
  }

  if (on) *port |= (1 << bit);
  else    *port &= ~(1 << bit);
}

static inline void mode_led_all_off(void) {
  for (uint8_t i = 0; i < 6; i++) mode_led_set(i, 0);
}

static inline void mode_led_show_solid(uint8_t idx) {
  mode_led_all_off();
  if (idx < 6) mode_led_set(idx, 1);
}

// 250msごとに点灯/消灯を切り替える
static inline void mode_led_show_blink(uint8_t idx) {
  if (idx >= 6) return;
  const uint8_t on = ((millis() / BLINK_INTERVAL_MS) & 1) ? 1 : 0;
  mode_led_set(idx, on);
}

static inline uint8_t sw1_sw6_same_pressed(void) {
  return switch_pressed_index(0) && switch_pressed_index(5);
}

// 1の間は全SWが離されるまで入力を受け付けない(段階切替直後・やり直し直後)。
static uint8_t sel_wait_release = 0;

static inline void mode_selection_reset(void) {
  selected_enemy = 255;
  selected_action = 0;
  selected_first_action_func = Auto_wait;
  enemy_type = ENEMY_NORMAL;

  sys_state = SYS_SELECT_ENEMY;
  safety_ok = false;
  stop_requested = false;
  stop_blink_latch = 0;
  pb0_start_armed = 0;
  run_first_done = 0;

  mode_led_all_off();
  brake();
  seg_blank();

  sel_wait_release = 1;  // SW1+SW6を離すまで段階1の長押しを判定しない
}

static inline void mode_selection_task(void) {
  // 段階1用: SWごとの長押し判定
  static uint8_t prev_pressed[6] = {0,0,0,0,0,0};
  static uint32_t press_start_ms[6] = {0,0,0,0,0,0};
  static uint8_t long_handled[6] = {0,0,0,0,0,0};

  // 段階2用: 段階1で選んだSWだけを見て、チャタリング除去する
  static uint8_t s2_raw_prev = 0;
  static uint8_t s2_stable = 0;
  static uint32_t s2_raw_change_ms = 0;
  static uint32_t s2_press_start_ms = 0;
  static uint8_t s2_long_done = 0;

  const uint32_t now_ms = millis();
  const uint8_t any_now = any_switch_pressed();
  const uint8_t sel_now = (selected_enemy < 6) ? switch_pressed_index(selected_enemy) : 0;

  // 選択SWのデバウンス。状態が SW_DEBOUNCE_MS 続いたら確定値 s2_stable を更新する。
  if (sel_now != s2_raw_prev) {
    s2_raw_prev = sel_now;
    s2_raw_change_ms = now_ms;
  }
  uint8_t s2_press_edge = 0;
  uint8_t s2_release_edge = 0;
  if (sel_now != s2_stable && (uint32_t)(now_ms - s2_raw_change_ms) >= SW_DEBOUNCE_MS) {
    s2_stable = sel_now;
    if (s2_stable) s2_press_edge = 1;
    else           s2_release_edge = 1;
  }

  // stop/PB0 LOW後の赤高速点滅は、タクト操作開始でRGB消灯へ戻す。
  if (stop_blink_latch && any_now) {
    stop_blink_latch = 0;
    led_set_state(LED_OFF);
  }

  // 段階2 / safety待ちから段階1へ戻る。
  if ((sys_state == SYS_SELECT_ACTION || sys_state == SYS_WAIT_SAFETY) && sw1_sw6_same_pressed()) {
    mode_selection_reset();
    for (uint8_t i = 0; i < 6; i++) {
      prev_pressed[i] = 1;
      long_handled[i] = 1;
    }
    return;
  }

  // 段階切替直後・やり直し直後は、全SWが離れる(デバウンス後)まで何もしない。
  if (sel_wait_release) {
    if (!any_now && !s2_stable) {
      sel_wait_release = 0;
      for (uint8_t i = 0; i < 6; i++) {
        prev_pressed[i] = 0;
        long_handled[i] = 0;
      }
      s2_long_done = 0;
    }
    return;
  }

  /* ---------- 段階1: 敵種別を長押しで選択 ---------- */
  if (sys_state == SYS_SELECT_ENEMY) {
    brake();

    for (uint8_t i = 0; i < 6; i++) {
      const uint8_t now = switch_pressed_index(i);

      if (now && !prev_pressed[i]) {
        press_start_ms[i] = now_ms;
        long_handled[i] = 0;
      }

      if (now && !long_handled[i] && (uint32_t)(now_ms - press_start_ms[i]) >= LONG_PRESS_MS) {
        long_handled[i] = 1;
        prev_pressed[i] = now;

        selected_enemy = i;
        enemy_funcs[i]();          // enemy_type に反映
        mode_led_show_solid(i);    // 敵種別LEDを点灯

        // 段階2へ。番号0から開始。長押ししたSWを離すまでカウントしない。
        selected_action = 0;
        selected_first_action_func = first_action_funcs[0];
        showDigit(selected_action);
        sys_state = SYS_SELECT_ACTION;
        sel_wait_release = 1;
        return;
      }

      if (!now) long_handled[i] = 0;
      prev_pressed[i] = now;
    }
    return;
  }

  /* ---------- 段階2: 選んだSWの短押し回数で初期動作 0〜9 ---------- */
  if (sys_state == SYS_SELECT_ACTION) {
    brake();

    if (s2_press_edge) {
      s2_press_start_ms = now_ms;
      s2_long_done = 0;
    }

    // 長押しで確定
    if (s2_stable && !s2_long_done && (uint32_t)(now_ms - s2_press_start_ms) >= LONG_PRESS_MS) {
      s2_long_done = 1;
      selected_first_action_func = first_action_funcs[selected_action];
      showDigit(selected_action);
      sys_state = SYS_WAIT_SAFETY;   // 以降、敵種別LEDが250ms周期で点滅
      return;
    }

    // 短押し: 700ms未満で離したら番号+1 (9の次は0)
    if (s2_release_edge && !s2_long_done) {
      selected_action++;
      if (selected_action >= FIRST_ACTION_COUNT) selected_action = 0;
      showDigit(selected_action);
    }
    return;
  }

  /* ---------- safety待ち: 敵種別LEDを点滅し続ける ---------- */
  if (sys_state == SYS_WAIT_SAFETY) {
    if (selected_enemy < 6) mode_led_show_blink(selected_enemy);
  }
}

/* ===================== setup / loop ===================== */
volatile uint8_t counter = 0;
uint64_t count = 0;

void setup() {
  disable_jtag_runtime();
  io_init();
  dip_capture_boot();   // DIPは起動時に1回だけ読む(edge_int_init/rc_receiver_initより前)
  uart_init();
  pwm_init();
  edge_int_init();
  rc_receiver_init();

  pinMode(buzzerPin, OUTPUT);

  // 74HC595初期化
  PORTG &= ~(1 << SRCLR);
  PORTG |= (1 << SRCLR);
  seg_blank();  // 段階1(初期動作選択)は7セグ消灯

  // RGB配線セルフテスト: 赤→青→消灯
  led_self_test_once();

  // RGB: 起動時は消灯（共通アノード想定）
  led_set_state(LED_OFF);
  led_task();
  mode_led_all_off();

  if (radio_mode) {
    // PB4 ON: ラジコン系モード。PE6/PE7はBLS/BRSではなくRC受信機CH_A(左)/CH_B(右)。
    // タクト選択を飛ばしてSafety待ちへ。
    // PB3 OFFなら「自ラジ」。現段階は自動介入未実装なのでRC操作のみ。
    // PB3 ONなら「通常ラジコン」= RC操作のみ、対物センサOFF。
    // 7セグ4でラジコン系モードを示す。
    showDigit(4);
    sys_state = SYS_WAIT_SAFETY;
    run_first_done = 1;
  } else {
    sys_state = SYS_SELECT_ENEMY;
  }

  sei();

  // 起動音
  tone(buzzerPin, 784, 200);
  delay_ms(100);
  tone(buzzerPin, 880, 200);
  delay_ms(100);
  tone(buzzerPin, 988, 200);
  delay_ms(100);

  sensors_init();
}

void loop() {
  // UART受信の表示/音はここで処理する(ISRではフラグのみ)
  uart_feedback_task();

  if (stop_requested) {
    emergency_stop();
    return;
  }

  update_led_state_by_flow();
  // LEDはled_state enumを見て、この1か所で更新する。
  led_task();

  if (sys_state == SYS_SELECT_ENEMY || sys_state == SYS_SELECT_ACTION) {
    force_motor_stop_raw();  // モーターロック
    brake();
    mode_selection_task();
    delay_ms(1);
    return;
  }

  if (sys_state == SYS_WAIT_SAFETY) {
    force_motor_stop_raw();  // モーターロック
    brake();
    if (!radio_mode) mode_selection_task();

    if (safety_ok && !stop_requested) {
      sys_state = SYS_READY;
      pb0_start_armed = read_start_pb0() ? 0 : 1;
    }

    delay_ms(1);
    return;
  }

  if (sys_state == SYS_READY) {
    force_motor_stop_raw();  // モーターロック
    brake();

    // yoiboshi受信後(PB0待ち)も敵種別LEDの250ms点滅を続ける(ラジコン時は無し)
    if (selected_enemy < 6) mode_led_show_blink(selected_enemy);

    // Rush の方向決め用に、開始前から相手の寄りを見ておく(読むだけ)
    if (!radio_mode) rush_presense_update();

    if (!read_start_pb0()) {
      pb0_start_armed = 1;
    }

    if (pb0_start_armed && read_start_pb0()) {
      run_first_done = 0;
      sensor_filter_reset();
      sys_state = SYS_RUN;
      led_set_state(LED_BLUE);
    } else {
      delay_ms(1);
      return;
    }
  }

  if (sys_state == SYS_RUN && !read_start_pb0()) {
    emergency_stop();
    return;
  }

  After_line_detection();
  if (back_active) {
    delay_ms(1);
    return;
  }

  // PB4=OFF: BRS/BLSを後方白線としてポーリング。
  // PB4=ON : PE6/PE7はRC受信機なので、この関数は何もしない。
  if (handle_rear_line_polling()) {
    delay_ms(1);
    return;
  }

  if (sys_state == SYS_RUN) {
    led_set_state(LED_BLUE);

    if (radio_mode) {
      rc_mode_task();
      delay_ms(1);
      return;
    }

    if (!run_first_done) {
      // 初動: 敵種別の補正は使わず「通常」の設定で反応する
      selected_first_action_func();
      run_first_done = 1;
      // ここから enemy_type に応じた auto(敵種別の補正あり)
      auto_phase_begin();
    }

    auto_mode();
    delay_ms(1);
  }
}