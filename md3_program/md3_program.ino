// md3_program.ino : このファイルが制御プログラムの正本(以後の変更はすべてここへ入れる)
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
static inline void front_tracking_drive(void);
static inline void forward_interception(void);
static inline void retry_back(uint16_t ms);
static inline void Retry(uint8_t open_left);
static inline void blade3_front_reposition(uint16_t m);
static inline void blade3_forward_interception(void);
static inline uint16_t stealth_sense_1ms(void);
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
typedef void (*ModeFunc)(void);
static volatile uint8_t selected_action = 0;               // 段階2の番号(0〜9)
static ModeFunc selected_first_action_func = Auto_wait;    // その番号の初期動作
static uint8_t flag_v2_active(void);


/* ===================== ピン定義 ===================== */
int buzzerPin = 38;

#define SER   PB6
#define RCLK  PB7
#define SRCLK PG3
#define SRCLR PG4

#define BUTTON PD5

/* ===================== 対物センサー名定義 =====================
   つないでいる対物センサーは3個だけ: 左90°・正面・右90°。
   (左右60°/30°と正面左は外した。PF1/PF2/PF3/PF5/PF6 は何もつながず、入力プルアップのまま読まない)
*/
#define OS1  PF0  // 左90°(真横)
#define OS5  PF4  // 正面(1個だけ。レーザーToF)
#define OS8  PF7  // 右90°(真横)
// すべてLOW=検出。PA0/PA1(以前の OS9/OS10)も使わない(入力プルアップのまま)。
// ビットの位置は OS 番号のまま(OS1=bit0, OS5=bit4, OS8=bit7)。ループは8ビット分を回す。
#define SENSOR_COUNT 8

/* ===================== 対物センサー 高速判定ビットマスク =====================
   PF0/PF4/PF7(OS1/OS5/OS8)をPINFの1回の読み取りで sensor_mask にまとめる。
   LOW=検出。if文側は SM_FRONT / SM_LEFT / SM_RIGHT の意味名で判定する。
   正面は1個なので、正面の中で左右どちらに寄っているかは分からない(押しは直進)。
*/
#define SM_OS1   (1U << 0)  // OS1  左90°
#define SM_OS5   (1U << 4)  // OS5  正面
#define SM_OS8   (1U << 7)  // OS8  右90°

#define SM_FRONT       (SM_OS5)
#define SM_LEFT        (SM_OS1)
#define SM_RIGHT       (SM_OS8)
#define SM_SIDE        (SM_OS1 | SM_OS8)
#define SM_ENEMY       (SM_OS1 | SM_OS5 | SM_OS8)

/* ===================== 白線センサー名定義 =====================
   白線センサーは前の2個だけ(FRS/FLS、外部割り込み)。後ろの白線センサーは外した。
   内部プルアップ、LOW=白線検知として扱う(PB2で反転)。
   PE6/PE7(以前の後ろ白線)は、自律では何もつながず読まない。ラジコン系ではRC受信機に使う。
*/
#define FRS_BIT PD2  // 右前白線センサー / INT2
#define FLS_BIT PD3  // 左前白線センサー / INT3
#define FRONT_LINE_BACK_MS 100UL// 前白線センサー割り込み後高速バック時間ms
#define FRONT_LINE_TURN_MS TURN90// 前白線センサー復帰後の振り返り(90°。8セル24ms / 10セル36ms。旋回表の値)

/* 固定モーション中にOSセンサーへ反応する設定 */
#define MOTION_POLL_STEP_MS     1U
#define ENEMY_REACT_STEP_MS     12U
#define ENEMY_REACT_TURN_MS     16U
#define ENEMY_REACT_ATTACK_MS   18U
// 正面で捕らえた後は、どの敵種別も forward_interception() で白線まで押し続ける。
// 正面から外れたら(プロファイルの lost_confirm_ms)押しをやめて auto へ戻り、捕捉/探索に入る。
// ENEMY_LOST_CONFIRM_MS / CAPTURE_* / NEAR_TRIM_SLOW_SPD は敵種別プロファイル表へ移動
#define SEARCH_LIMIT 80U //探し続けると回転し続けるためタイムリミット

/* 捕捉: 真横(90°)で見えたら、正面(OS5)に入るまでピボットで回す。 */
#define FRONT_TRIM_SLOW_SPD   210U   // 斜め姿勢を作る時、片側だけ少し落とす速度

/* 通常用。正面(OS5)に居続けた時間で斜め化する。 */
#define NORMAL_FRONT_LOCK_MS           60U  // 正面で押し続けたら、この時間ごとに斜め姿勢を作る
#define NORMAL_FRONT_REPOSITION_MS     18U  // 斜め姿勢を作る時間
#define RETRY_MS         5000U  // 正面帯で押し合いが続いた時にRetryへ入る時間(白線まで押し切れなかった場合)
#define RETRY_BACK_MS           90U  // Retry前に一度バックして刃/正面を外す時間

/* 三枚刃用。正面帯に居続けたら、押し合いを避けてコの字へ逃がす。 */
#define BLADE3_ATTACK_LIMIT_MS       120U  // 三枚刃用の正面追撃上限
#define BLADE3_FRONT_LOCK_MS          40U  // 正面に居続けたら、この時間でコの字へ逃がす
#define BLADE3_RELOCK_DEG             35U  // 追撃中に中心がこれ以上ずれたら振り直す[deg]
#define BLADE3_FINAL_WINDOW_MS       800U  // コの字の後、この時間内に捕らえたら白線まで押す

/* 中心追従の舵。ずれ1°あたり内輪を何段落とすか、内輪の下限速度。 */
#define CENTER_TRIM_PER_DEG            3U
#define CENTER_TRIM_MIN_SPD          120U


/* ===================== 型の定義 =====================
   Arduino IDE は .ino の関数のプロトタイプ宣言を自動で作り、最初の関数定義の直前に差し込む。
   関数の引数や戻り値に使う型は、その位置(=ここ)より前で定義しておく必要がある。
   (ここより後で定義すると 'XXX' does not name a type のエラーになる)
*/
// 敵種別プロファイル(値の表 enemy_profiles[] と説明は「敵種別プロファイル」の節)
typedef struct {
  uint16_t enable_mask;        // 使うセンサ(外したセンサは常に「反応なし」)
  uint16_t motion_react_mask;  // 固定モーション中に中断・反応するセンサ
  uint8_t  confirm_ms;         // 反応確定時間 (1=即時)
  uint8_t  hold_ms;            // 反応保持時間 (0=保持なし)
  uint8_t  lost_confirm_ms;    // 追撃/捕捉中にこの時間見えなければ見失い
  uint8_t  capture_side_ms;    // 真横(90°)から正面へ入れる最大時間
  uint8_t  capture_style;      // CAP_STD / CAP_CENTER_LOCK / CAP_FLAG
  uint8_t  lock_tol_deg;       // 中心ロック: 許容ずれ[deg]
  uint8_t  lock_confirm_ms;    // 中心ロック: 許容内がこの時間続いたらロック
  uint8_t  lock_need_front;    // 中心ロック: 1=正面(OS5)が見えていることも条件にする
  uint16_t lock_timeout_ms;    // 中心ロック: 最大時間
  uint8_t  swing_min_spd;      // 中心ロック: ずれが小さい時の振り速度
  uint8_t  swing_max_spd;      // 中心ロック: ずれ90°の時の振り速度
} EnemyProfile;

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
  SYS_RUN,
  SYS_TEST_SENSOR,   // センサーテストモード(モーター停止のまま)
  SYS_TEST_MS        // diagnostics mode(固定動作を1回ずつ行ってmsを確かめる)
} SystemState;

static volatile SystemState sys_state = SYS_SELECT_ENEMY;
static uint8_t pb0_start_armed = 0;
static uint8_t run_first_done = 0;

static inline uint8_t read_start_pb0(void) {
  return (PINB & (1 << PB0)) ? 1 : 0;
}

/* ===================== バッテリーのセル数 =====================
   ★使うセル数の行だけ残し、もう一方をコメントアウトして書き込む。
   固定旋回表(TURN15〜TURN180)と、旗対策の動作時間(ftT)が切り替わる。
*/
//#define BATTERY_10S    // 10セル
#define BATTERY_8S       // 8セル(今はこちらで運用)

#if defined(BATTERY_10S) == defined(BATTERY_8S)
#error "BATTERY_10S と BATTERY_8S は、どちらか1つだけを有効にしてください"
#endif

/* ===================== DIP switch =====================
   内部PULLUP使用のため、DIP ON=GNDへ短絡=LOW とする。
   起動時に1回だけ読む。切り替えたら電源を入れ直す。

   PB2 = 白線センサの論理反転(前後4個とも)。どのモードとも組み合わせられる。
   PB3/PB4/PB5 = モード選択:

     PB3 PB4 PB5
     OFF OFF OFF : 通常の自律(試合用)
     OFF OFF ON  : 通常の自律・白線無効(前後の白線センサを無視する。土俵外でも止まらない)
     ON  OFF OFF : センサーテストモード(センサの確認だけ。モーターは絶対に回さない)
     ON  OFF ON  : diagnostics mode(yoiboshi → PB0 で決まった動作を1回だけして停止。固定動作のms測定用)
     OFF ON  OFF : 自ラジ(自動介入は未実装。今は通常ラジコンと同じ)
     ON  ON  OFF : 通常ラジコン(RC操作のみ。対物センサOFF)
     OFF ON  ON  : 対物センサーなしの自律
     ON  ON  ON  : 予備(間違えて動き出さないよう、センサーテストモードにする)
*/
#define DIP_MODE_PB3  0x01
#define DIP_MODE_PB4  0x02
#define DIP_MODE_PB5  0x04

#define DIP_MODE_AUTO          0
#define DIP_MODE_AUTO_NO_LINE  (DIP_MODE_PB5)
#define DIP_MODE_SENSOR_TEST   (DIP_MODE_PB3)
#define DIP_MODE_DIAGNOSTICS   (DIP_MODE_PB3 | DIP_MODE_PB5)
#define DIP_MODE_SELF_RADIO    (DIP_MODE_PB4)
#define DIP_MODE_RADIO         (DIP_MODE_PB3 | DIP_MODE_PB4)
#define DIP_MODE_AUTO_NO_OS    (DIP_MODE_PB4 | DIP_MODE_PB5)

// DIPから決まる設定。dip_capture_boot() だけが書き換える。
static uint8_t dip_line_invert = 0;  // 1=白線センサの論理を反転
static uint8_t line_enabled = 1;     // 0=白線センサを無視する
static uint8_t dip_sensor_off = 0;   // 1=対物センサを使わない
static uint8_t radio_mode = 0;       // 1=ラジコン系(自ラジ / 通常ラジコン)

// テストモード
#define TEST_NONE    0
#define TEST_SENSOR  1   // センサーテストモード
#define TEST_MS      2   // diagnostics mode
static uint8_t test_mode = TEST_NONE;

// diagnostics mode用
static volatile uint8_t ms_go_request = 0;   // yoiboshi受信 → PB0待ちへ(UART ISRが立てる)
static volatile uint8_t ms_motion_active = 0; // diagnostics mode で動作中だけ1(この間だけモーターを回せる)
static volatile uint8_t ms_stop_flag = 0;    // diagnostics modeで stop を受信した(PB0待ちの取り消し用)

/* ===================== RC受信機入力 =====================
   burst_taikai.ino のラジコン操作方式を基準にする。
   ラジコン系のとき、PE6/PE7(以前の後ろ白線の端子)をRC受信機入力に使う。
     PE6 = RC CH_A = 左モータを直接操作
     PE7 = RC CH_B = 右モータを直接操作

   起動後に各CHで最初に受信した有効パルスを中立値として記憶する。
   中立+SWINGより大きい = 前進、中立-SWINGより小さい = 後退、±SWING以内 = 停止。
   速度比例制御やステア/スロットルの差動ミキシングは行わず、左右独立の全速3値制御。
   INT6/INT7をany-changeで使いパルス幅を micros() [us] で測定する。
   自律ではINT6/INT7を使わず、PE6/PE7は何もつながない(入力プルアップのまま読まない)。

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

  const uint8_t mode = (dip_on(PB3) ? DIP_MODE_PB3 : 0) |
                       (dip_on(PB4) ? DIP_MODE_PB4 : 0) |
                       (dip_on(PB5) ? DIP_MODE_PB5 : 0);

  line_enabled = 1;
  dip_sensor_off = 0;
  radio_mode = 0;
  test_mode = TEST_NONE;

  switch (mode) {
    case DIP_MODE_AUTO:
      break;
    case DIP_MODE_AUTO_NO_LINE:
      line_enabled = 0;
      break;
    case DIP_MODE_AUTO_NO_OS:
      dip_sensor_off = 1;
      break;
    case DIP_MODE_SELF_RADIO:
      radio_mode = 1;
      break;
    case DIP_MODE_RADIO:
      radio_mode = 1;
      dip_sensor_off = 1;
      break;
    case DIP_MODE_DIAGNOSTICS:
      dip_sensor_off = 1;
      test_mode = TEST_MS;
      break;
    case DIP_MODE_SENSOR_TEST:
    default:                     // 予備の組み合わせもここ
      dip_sensor_off = 1;
      test_mode = TEST_SENSOR;
      break;
  }
}

// 前白線センサ(FRS/FLS)が白線を見ているか。PB2で論理反転。白線無効のモードでは常に0。
static inline uint8_t front_line_active(uint8_t bit) {
  if (!line_enabled) return 0;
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
   続けてタクトスイッチ横のLED1→LED6を120msずつ順に点け、LEDの配線も確認する。
   yoiboshi受信時: 短い高音(7セグは選択番号のまま)
   stop受信時    : 低音(7セグ・LED1〜6は消灯して段階1へ)
*/
static inline void led_self_test_once(void) {
  rgb_red();
  delay_ms(250);
  rgb_blue();
  delay_ms(250);
  rgb_off();

  // タクトスイッチ横のLED1〜6を順に1個ずつ点ける(配線確認)。
  // ここで点かないLEDは、プログラムではなくLED/抵抗/はんだの問題。
  for (uint8_t i = 0; i < 6; i++) {
    mode_led_show_solid(i);
    delay_ms(120);
  }
  mode_led_all_off();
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

  // Safety解除前は、正面の対物センサー(OS5)に反応があれば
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
  // テストモード中の受信
  //   センサテスト: stop 受信状態のまま変えない。受信音だけ鳴らす。
  //   diagnostics : yoiboshi → 選んだ動作を1回だけする要求 / stop → 通常どおりモーターロック
  if (test_mode != TEST_NONE) {
    if (strcmp(msg, "yoiboshi") == 0) {
      uart_evt_yoiboshi = 1;
      if (test_mode == TEST_MS && !ms_motion_active) ms_go_request = 1;
    } else if (strcmp(msg, "stop") == 0) {
      uart_evt_stop = 1;
      stop_requested = true;      // 動作中なら ms_run_motion() がすぐ止める
      ms_go_request = 0;
      ms_stop_flag = 1;           // PB0待ちも取り消す
    }
    return;
  }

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
  // PE6/PE7は常に入力。自律では未使用(PULLUPのまま)、
  // ラジコン系ではRC受信機出力を接続するため内部PULLUPを切る。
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

ISR(INT6_vect) {  // PE6 = RC CH_A = 左モータ (ラジコン系の時)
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

ISR(INT7_vect) {  // PE7 = RC CH_B = 右モータ (ラジコン系の時)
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

// 7セグの点灯の向き。1 = 74HC595の出力が LOW で点灯(共通アノード)。
// patterns[] や SEG_* は「1=点灯」で書いておき、送る直前にここで反転する。
// 実機(2026-12-16の動画)では LOW 点灯だった。HIGH 点灯の基板に戻す時は 0 にする。
#define SEG_ACTIVE_LOW 1

void shiftOut595(uint8_t data) {
#if SEG_ACTIVE_LOW
  data = (uint8_t)~data;
#endif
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

  // PORTC: PC0/PC2/PC4=LED4〜6(出力・消灯), PC1/PC3/PC5=SW4〜6入力(基板にプルアップ抵抗あり)
  DDRC = (1 << PC0) | (1 << PC2) | (1 << PC4);
  PORTC = 0x00;

  // PORTD: PD2/PD3=割り込み入力PUP, PD4/PD6=LED1/LED2出力, PD5/PD7=SW1/SW2入力(基板にプルアップ抵抗あり)
  DDRD = (1 << PD4) | (1 << PD6);
  PORTD = (1 << PD2) | (1 << PD3);

  // PORTE: PE2..PE5=モータ。PE6/PE7は自律なら未使用、ラジコン系ならRC受信機。
  // ここでは一旦PUP入力にし、dip_capture_boot()後のrc_receiver_init()で切替える。
  DDRE = (1 << PE2) | (1 << PE3) | (1 << PE4) | (1 << PE5);
  PORTE = (1 << PE6) | (1 << PE7);

  // PORTF: センサ入力PUP
  DDRF = 0x00;
  PORTF = 0xFF;

  // PORTG: PG0=LED3出力, PG1=SW3入力(基板にプルアップ抵抗あり), PG3/PG4=74HC595クロック類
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
  // diagnostics modeは SYS_RUN に入らないので、動作中(ms_motion_active)だけ許可する。
  return (safety_ok && !stop_requested && (sys_state == SYS_RUN || ms_motion_active));
}

// [追加] RUN中の中断判定(非常停止を含む)。
// モーション・追撃・捕捉など、RUN中の1msループはすべてこれで中断を判定する。
// PB0(スタートモジュール)がLOWになったら、その場でモーターを止めて stop_requested を立てる。
// → 各ループが即return → loop()先頭で emergency_stop() → 段階1へ戻る。
// 戻り値: 1=中断する(stop要求 / safety解除 / RUN以外), 0=続行
// diagnostics mode の動作中(ms_motion_active)も RUN 中と同じ扱いにする(試合と同じ関数をそのまま試すため)。
static inline uint8_t run_abort_check(void) {
  const uint8_t running = (sys_state == SYS_RUN || ms_motion_active) ? 1 : 0;
  if (running && !read_start_pb0()) {
    const uint8_t sreg = SREG;
    cli();
    force_motor_stop_raw();   // 白線バック中でも非常停止を優先
    stop_requested = true;
    SREG = sreg;
  }
  return (stop_requested || !safety_ok || !running);
}

#define REVERSE_FREE_US 200   // 回転方向を逆にする時にPWMを抜く時間[µs]
static inline void motorA_set(uint8_t forward, uint8_t spd) {
  // 回転方向を逆にする時だけ、その車輪のPWMを一瞬(約200µs)抜いてから切り替える。
  // 逆起電力・電流ピークを抑えるため。同じ向きの継続・停止からの起動・停止では何もしない。
  // 割り込み禁止の外で待つ(白線ISRを遅らせない)。待っている間に白線バックが始まったら下の back_active 判定で無視される。
  if (spd != 0 && !back_active && (TCCR3A & (1 << COM3A1)) &&
      (((PHASE_A_PORT & (1 << PHASE_A_BIT)) ? 1 : 0) != (forward ? 1 : 0)) &&
      motor_drive_allowed()) {
    const uint8_t sreg0 = SREG;
    cli();
    TCCR3A &= ~(1 << COM3A1);
    OCR3A = 0;
    SREG = sreg0;
    _delay_us(REVERSE_FREE_US);
  }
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
  // 回転方向を逆にする時だけ、その車輪のPWMを一瞬(約200µs)抜いてから切り替える。
  // 逆起電力・電流ピークを抑えるため。同じ向きの継続・停止からの起動・停止では何もしない。
  // 割り込み禁止の外で待つ(白線ISRを遅らせない)。待っている間に白線バックが始まったら下の back_active 判定で無視される。
  if (spd != 0 && !back_active && (TCCR3A & (1 << COM3B1)) &&
      (((PHASE_B_PORT & (1 << PHASE_B_BIT)) ? 1 : 0) != (forward ? 1 : 0)) &&
      motor_drive_allowed()) {
    const uint8_t sreg0 = SREG;
    cli();
    TCCR3A &= ~(1 << COM3B1);
    OCR3B = 0;
    SREG = sreg0;
    _delay_us(REVERSE_FREE_US);
  }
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

// sensor_mask は高速判定用。OS1=bit0(左90°) / OS5=bit4(正面) / OS8=bit7(右90°)。
static volatile uint16_t sensor_mask = 0;

// 固定モーション中に敵検知した場合、直後の brake() で追尾を潰さないためのラッチ。
static volatile uint8_t motion_enemy_latch = 0;

// 1の間、固定モーション(forward/left/right...)は敵センサで中断しない。
// 旗の横取り(くの字の外回り部分)で、見えている相手に引き戻されないようにする。
// 白線・stop・PB0は通常どおり効く。
static uint8_t motion_blind = 0;

// Retry の予約。押しの中で4秒押し合いになったら、ここに(空き側+1)を入れて押しを抜ける。
// 実行は auto_mode() の入口(一番外側)で行う。押しの中からその場で Retry を呼ぶと、
// Retry中の再捕捉→押し→Retry… と関数の呼び出しが深くなり続けてスタックを使い切るため。
// 0=予約なし, 1=右側が空き(右からくの字), 2=左側が空き(左からくの字)
static uint8_t retry_pending = 0;

// Rush(9)・U字カーブ(4/8)で三枚刃を選んでいた時、回り込み直後に1回だけ立てる。
// auto_mode()の入口で center_lock()+forward_interception()(中心=正面が見えるまで振って直進で押す)を
// 1回だけ行わせるための予約。この間は三枚刃のコの字判定は行わない。(旗は ft_loop() が向き直る)
static uint8_t rush_reacquire_pending = 0;

// 旗対策(ft_*)。旗(SW4)を選ぶと、初動から最後まで「旗マシン対策」の節の ft_* で動く。
static uint8_t ft_opening_active = 0;  // 旗で既存の初動(1,3,5,7,9)を実行中
static uint8_t ft_open_hit = 0;        // その最中に敵を捉えた → 残りの初動を打ち切って ft_loop() へ
static uint8_t ft_line_evt = 0;        // loop()側で白線処理をした → ft_loop() が仕切り直す
static uint8_t ft_search_active = 0;   // 旗で見失って探索 search() を実行中(センサ1・5・8のどれかが反応したら打ち切る)

// Rush の外回り中の見失い監視。外回りは敵センサで動作を変えない(motion_blind)が、
// 反応があるかだけは見ておき、RUSH_LOST_MS の間どのセンサも反応しなければ打ち切って探索へ移る。
#define RUSH_LOST_MS 1000U
static uint8_t rush_watch = 0;          // 1=監視中(外回りの間だけ)
static uint8_t rush_lost = 0;           // 1=見失って打ち切った
static uint32_t rush_last_seen_ms = 0;  // 最後にどれかのセンサが反応した時刻(開始時は外回りを始めた時刻)

// 前の白線でバックし終わった時刻(0=なし)。鏡面型の動き回る探索で、端から離れる向きを変えるのに使う。
static uint32_t front_line_done_ms = 0;

// 三枚刃: コの字で回り込んだ直後の「最終の捕捉」受付時間。この間に捕らえたら白線まで押す。
static uint32_t blade3_final_until = 0;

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

/* ===================== バッテリーのセル数と固定旋回時間 =====================
   セル数で電圧が変わり、同じ時間でも回る角度が変わるので、旋回時間をセル数ごとに持つ。
   セル数は先頭近くの BATTERY_10S / BATTERY_8S のコメントアウトで決める。
   動作では角度の名前で書く → セル数に応じたmsになる。
     例: pivot_right(TURN180);  → 8セルなら pivot_right(48)、10セルなら pivot_right(56)
   角度と時間の換算はしない。回す角度はこの表の固定値(15/30/45/90/180°)を使う。
   表にない角度は足して作る(例: 60° = TURN45 + TURN15)。
   ※C/C++の名前は数字で始められないので、8sTurn15 は TURN8S_15 のように書く。
   ※msは仮の値。動作テストで調整する。
*/
// 8セル 固定旋回[ms]
#define TURN8S_15     4
#define TURN8S_30     8
#define TURN8S_45    12
#define TURN8S_90    24
#define TURN8S_180   48

// 10セル 固定旋回[ms]
#define TURN10S_15    2
#define TURN10S_30    5
#define TURN10S_45   16
#define TURN10S_90   36
#define TURN10S_180  56

// BATTERY_8S / BATTERY_10S に応じて TURN15〜TURN180 が切り替わる
#ifdef BATTERY_8S
#define TURN15   TURN8S_15
#define TURN30   TURN8S_30
#define TURN45   TURN8S_45
#define TURN90   TURN8S_90
#define TURN180  TURN8S_180
#else
#define TURN15   TURN10S_15
#define TURN30   TURN10S_30
#define TURN45   TURN10S_45
#define TURN90   TURN10S_90
#define TURN180  TURN10S_180
#endif


// 固定モーション中にOSセンサーを見つけたら、残りの固定動作を実質キャンセルして追尾側へ寄せる。

/* ===================== RC mode ===================== */
/*
  自ラジ将来拡張用の雛形。

  自ラジのときだけ rc_mode_task() から呼ばれる。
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

  // 自ラジの時だけ呼ぶ。
  // 現段階では雛形が0を返すため、通常RCと同じ動作になる。
  // 通常ラジコン(対物センサOFF)では雛形自体を呼ばない。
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

// 両輪のPWMを一瞬抜く(今は動作関数からは呼ばない。逆転時は motorA/B_set が各輪ごとに行う)。A3921ではPWMH=LOW相当。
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
  if (retry_pending) return 1;   // Retry予約中は固定動作をせず auto へ戻る
  if (ft_open_hit) return 1;     // 旗: 初動中に敵を捉えたので残りの初動はしない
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
  if (retry_pending) return 1;   // Retry予約中は残りの固定動作をやめて auto へ戻る
  if (ft_open_hit) return 1;     // 旗: 初動中に敵を捉えた → ft_loop() へ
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
                         例: SM_FRONT で真横(90°)の反応では止めない。
   捕捉(capture_front):
     capture_side_ms / lost_confirm_ms
   捕捉方式 capture_style:
     CAP_STD         : 従来の capture_front()
     CAP_CENTER_LOCK : 中心ロック(三枚刃)
     CAP_FLAG        : 旗(ft_loop() が動かすので、捕捉の入口では何もしない)
     CAP_STEALTH     : 黒/ステルス対策(1msの中で5回読み、2回当たった時点で即動く。横は正面が捉えるまで回す)
   中心ロック(CAP_CENTER_LOCK の種別だけ):
     正面(OS5)が見えていれば中心=0°、見えなければ反応しているセンサの角度の平均を「敵の中心」とし、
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

#define SM_ALL (SM_ENEMY)

#define CAP_STD          0
#define CAP_CENTER_LOCK  1
#define CAP_FLAG         2
#define CAP_STEALTH      3

// EnemyProfile 型の定義は、ファイル先頭の「型の定義」の節へ移動(Arduino IDE のプロトタイプ自動生成対策)

// 列: enable, motion_react, confirm, hold, lost, cap_side,
//     capture_style, tol, lock_confirm, need_front, lock_timeout, swing_min, swing_max
// cap_side = 真横(90°)から正面へ入れるピボットの上限[ms]。90°は8セルで TURN90=24ms なので、余裕をみて80ms。
static const EnemyProfile enemy_profiles[6] = {
  /* 0 通常   */ { SM_ALL, SM_ENEMY, 1, 0,  8, 80, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 1 三枚刃 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 80, CAP_CENTER_LOCK, 10, 3, 0, 150, 120, 220 },
  /* 2 高速型 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 80, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 3 旗     */ { SM_ALL, SM_FRONT, 1, 0,  8, 80, CAP_FLAG,        10, 3, 0, 150, 120, 220 },
  /* 4 重量型 */ { SM_ALL, SM_ENEMY, 1, 0,  8, 80, CAP_STD,         10, 3, 0, 150, 120, 220 },
  /* 5 鏡面型 */ { SM_ALL, SM_FRONT, 1, 0,100, 80, CAP_STEALTH,     20, 3, 0,  60, 120, 180 },
  // 旗の行は ft_*(旗マシン対策)が自分でセンサーを読むので、ほぼ使わない。
  // 鏡面型=黒くて反応しにくく、かつ速い相手用。「追わずに迎え撃つ」設定。
  //   motion_react = SM_FRONT : 固定動作を中断するのは正面だけ。
  //     真横(90°)の一瞬の反応で動作を崩されない(速い相手は向き直る間に居なくなるため)。
  //   lost = 100ms : 接触すると黒い面はさらに見えなくなるので、見えなくても押し続ける。
  //     相対2m/sなら100msで約20cm。土俵半径77cmに対して許容範囲。
  //   lock_tol = 20° / lock_timeout = 60ms : 細かく合わせず、短く向き直るだけ。
  //     80cmで捉えてから接触までが相対2m/sで約400ms。150ms振ると4割を向き直りに使う。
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
   左がマイナス、右がプラス[deg]。センサーは OS1=-90° / OS5=0° / OS8=+90° の3個だけ。
   平均の値は 0, ±45(真横+正面), ±90 のどれかになる(左右の真横が両方なら0)。
   外したセンサーのビットは立たないので、表の0は使われない。
*/
static const int8_t os_angle_deg[SENSOR_COUNT] = {
  -90,  // OS1 左90°
    0,  // (外した)
    0,  // (外した)
    0,  // (外した)
    0,  // OS5 正面
    0,  // (外した)
    0,  // (外した)
   90   // OS8 右90°
};

// 反応しているセンサーの角度の平均を返す。span_out には最左〜最右の幅[deg]。
// 反応なしなら0を返し、*count_out=0。
static inline int8_t enemy_center_deg(uint16_t m, uint8_t *span_out, uint8_t *count_out) {
  int16_t sum = 0;
  uint8_t cnt = 0;
  int8_t lo = 127, hi = -128;

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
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
static uint8_t  st_score[SENSOR_COUNT];     // ステルス用フィルタのスコア(ビット位置ごと)
static uint16_t st_out = 0;                 // ステルス用フィルタの出力

// 探索の最初に向く方向の記憶。center_lock()と同じ「反応しているセンサ全部の
// 角度を平均して中心を出す」考え方を使い、直前にどちらへ見えていたかを覚えておく。
// 鏡面型も同じ記憶を使う(st_note_side()で更新)。
static int8_t  last_center_deg = 0;
static uint32_t last_center_seen_ms = 0;
#define SEARCH_RECALL_MS  400U   // 見失ってからこの時間以内なら、まずその方向を向いてから探す
#define SEARCH_RECALL_DEG  15U   // このずれ以上ある時だけ向き直る(正面付近は向き直らない)

static inline void sensor_filter_reset(void) {
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    sf_on_cnt[i] = 0;
    sf_off_cnt[i] = 0;
  }
  sf_out = 0;
  sf_last_ms = (uint16_t)millis();
  last_center_deg = 0;
  last_center_seen_ms = 0;
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) st_score[i] = 0;
  st_out = 0;
}

/****************************敵反応関数*******************************/
// 正面(OS5)で捕らえている間の押し。正面は1個で左右の寄りは分からないので、両輪最大の直進。
static inline void front_tracking_drive(void) {
  motorA_set(1, fwd_spd_L);
  motorB_set(1, fwd_spd_R);
}

// 通常用: 正面帯が続いた時に、短時間だけ斜め姿勢を作って真正面押しを避ける。
// 三枚刃用のような大きいコの字ではなく、軽い斜め押しに留める。
// 正面は1個で寄りが分からないので、斜めにする向きは毎回左右交互。
static inline void normal_front_reposition(void) {
  static uint8_t center_side = 0;

  const uint8_t make_left = center_side;
  center_side ^= 1;

  for (uint8_t t = 0; t < NORMAL_FRONT_REPOSITION_MS; t++) {
    if (run_abort_check()) return;
    if (back_active) return;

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
  motorA_set(0, back_spd_L);
  motorB_set(0, back_spd_R);

  while (ms--) {
    if (run_abort_check()) return;
    if (back_active) return;
    delay_ms(1);
  }
}

// Retry。
// 正面押し合いが長く続いたら、一度バックして、空き側からくの字で入り直す(空き側の決め方は forward_interception())。
// open_left=1: 左側が空き → 左からくの字 / open_left=0: 右側が空き → 右からくの字。
static inline void Retry(uint8_t open_left) {
  retry_pending = 0;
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

// 正面で捕らえた後の押し。どの敵種別の auto もここで白線まで押し続ける(共通)。
//   正面(OS5)で捕らえている間: 直進で白線まで押す(時間の上限なし)
//   正面から外れた: 一瞬の途切れ(lost_confirm_ms 未満)は直進で待つ。
//                   それ以上外れたら押しをやめて auto へ戻る
//                   → 横に見えていれば捕捉、見えなければ探索(敵種別ごとの auto)。
//   終わり: 前の白線(割り込みでバック開始) / stop・PB0 / 正面から外れた / Retry予約
//   Retry: 白線まで押し切れず、正面の押し合いが RETRY_MS(5秒)続いたら、
//          空き側を記録して抜ける → auto_mode() で Retry。
//          空き側 = 押し合いの間に真横(90°)の反応が少なかった側。同じなら前回と反対側(左右交互)。
//   通常系(CAP_STD)は、正面帯に居続けたら短く斜め姿勢を作る(真正面押しを避ける)。
//   鏡面型(CAP_STEALTH)は、センサを stealth_sense_1ms() で読む(1ms内5回読み・早期確定)。
static inline void forward_interception(void) {
  if (!(safety_ok && sys_state == SYS_RUN)) return;

  const EnemyProfile *p = enemy_prof();
  const uint8_t stealth    = (p->capture_style == CAP_STEALTH) ? 1 : 0;
  const uint8_t reposition = (p->capture_style == CAP_STD) ? 1 : 0;

  static uint8_t retry_alt_left = 0;   // 左右の反応が同じだった時に交互にするための記憶

  uint8_t  front_lock_ms = 0;
  uint8_t  push_locked = 0;       // 正面で押し合い中
  uint32_t push_start_ms = 0;     // 押し合いが始まった時刻(Retry判定は実時間で)
  uint16_t left_seen_count = 0;   // 押し合い中に左90°が反応した回数
  uint16_t right_seen_count = 0;  // 押し合い中に右90°が反応した回数
  uint32_t last_front_ms = millis();

  if (retry_pending) return;      // Retry予約中は押さずに auto へ戻る


  for (;;) {
    if (run_abort_check()) return;
    if (back_active) return;              // 前の白線 → ISRがバック開始済み

    uint16_t m;
    if (stealth) {
      m = stealth_sense_1ms() & SM_ENEMY; // 約1msかかる(これが1msの待ちを兼ねる)
    } else {
      sensor_update();
      m = sensor_mask & SM_ENEMY;
    }
    const uint32_t now = millis();

    if (m & SM_FRONT) {
      last_front_ms = now;

      // 正面帯で押し合っている時間と、左右の真横センサの反応量を蓄積する。
      if (!push_locked) {
        push_locked = 1;
        push_start_ms = now;
      }
      if ((m & SM_LEFT)  && left_seen_count  < 60000U) left_seen_count++;
      if ((m & SM_RIGHT) && right_seen_count < 60000U) right_seen_count++;

      if ((uint32_t)(now - push_start_ms) >= RETRY_MS) {
        // 真横の反応が少ない側が空いている。同じなら左右交互。
        uint8_t open_left;
        if (left_seen_count < right_seen_count)      open_left = 1;
        else if (right_seen_count < left_seen_count) open_left = 0;
        else { open_left = retry_alt_left; retry_alt_left ^= 1; }
        retry_pending = open_left ? 2 : 1;
        motorA_set(1, 0);
        motorB_set(1, 0);
        return;
      }

      if (reposition) {
        if (front_lock_ms < 255) front_lock_ms++;
        if (front_lock_ms >= NORMAL_FRONT_LOCK_MS) {
          normal_front_reposition();   // 短く斜め姿勢(18ms)。終わったら押しを続ける
          front_lock_ms = 0;
          continue;
        }
      }

      front_tracking_drive();
    } else {
      front_lock_ms = 0;

      // 正面から外れた → 押しをやめて auto へ(捕捉/探索)
      if ((uint32_t)(now - last_front_ms) >= p->lost_confirm_ms) return;

      // 一瞬の途切れの間は直進で待つ
      motorA_set(1, fwd_spd_L);
      motorB_set(1, fwd_spd_R);
    }

    if (!stealth) delay_ms(1);
  }
}



// 三枚刃用: 正面帯が続いた時に、コの字で回り込む。
// 真横の片側に刃が見えていれば、その反対側(空き側)から回る。分からなければ左右交互。
static inline void blade3_front_reposition(uint16_t m) {
  static uint8_t center_side = 0;

  // コの字で回り込んだ後に捕らえたら、それが最終の捕捉 → 白線まで押す(forward_interception)。
  blade3_final_until = millis() + BLADE3_FINAL_WINDOW_MS;

  if ((m & SM_LEFT) && !(m & SM_RIGHT)) {
    konoji_right();      // 左に刃 → 右から回る
  } else if ((m & SM_RIGHT) && !(m & SM_LEFT)) {
    konoji_left_ms();    // 右に刃 → 左から回る
  } else {
    // 正面だけ(または両側)。判断しにくいので左右交互に崩す。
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
//   3個のセンサーの中心角度で舵を取って押す(正面だけ=0°、正面+真横=±45°)。
//   中心が BLADE3_RELOCK_DEG より大きくずれたら(真横に刃が見えた)抜けて、auto_mode で振り直す。
// 正面(OS5)に BLADE3_FRONT_LOCK_MS(40ms)居続けたら、コの字で回り込む。
static inline void blade3_forward_interception(void) {
  if (!(safety_ok && sys_state == SYS_RUN)) return;

  uint8_t lost_ms = 0;
  uint8_t front_lock_ms = 0;

  for (uint16_t t = 0; t < BLADE3_ATTACK_LIMIT_MS; t++) {
    if (run_abort_check()) return;
    if (back_active) return;

    sensor_update();
    const uint16_t m = sensor_mask & SM_ENEMY;

    if (!m) {
      front_lock_ms = 0;
      if (++lost_ms >= enemy_prof()->lost_confirm_ms) return;
      delay_ms(1);
      continue;
    }
    lost_ms = 0;

    // 正面(OS5)が見えている間は本体が正面にいるとみなし、真横の反応(広がった刃)では曲げない。
    const int8_t center = (m & SM_FRONT) ? 0 : enemy_center_deg(m, 0, 0);
    if (abs_deg(center) > BLADE3_RELOCK_DEG) return;  // 真横だけになった → 振り直し

    if (m & SM_FRONT) {
      if (front_lock_ms < 255) front_lock_ms++;

      if (front_lock_ms >= BLADE3_FRONT_LOCK_MS) {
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

// 中心ロック。正面(OS5)が見えるまで、真横で見えた方へピボットで機体を振る。
// 正面が見えていれば中心=0°(真横の反応は刃・旗として無視)。左右の真横が両方なら間=0°。
// ずれが大きいほど速く振る。
// 上限は lock_timeout_ms(今は150ms)。見失い(lost_confirm_ms)でも終わる → ぐるぐる回らない。
// 鏡面型(CAP_STEALTH)は stealth_sense_1ms()(1ms内5回読み・早期確定)で読む。
// 時間はすべて実時間(millis)で数える(鏡面型は1周が1msより短いことがあるため)。
// 戻り値: 1=ロック完了, 0=見失い/タイムアウト/中断
static inline uint8_t center_lock(void) {
  const EnemyProfile *p = enemy_prof();
  const uint8_t stealth = (p->capture_style == CAP_STEALTH) ? 1 : 0;
  const uint32_t start = millis();
  uint32_t last_seen = start;
  uint32_t lock_start = 0;
  uint8_t locking = 0;

  while ((uint32_t)(millis() - start) < p->lock_timeout_ms) {
    if (run_abort_check()) return 0;
    if (back_active) return 0;

    uint16_t m;
    if (stealth) {
      m = stealth_sense_1ms() & SM_ENEMY;   // 約1ms(これが待ちを兼ねる)
    } else {
      sensor_update();
      m = sensor_mask & SM_ENEMY;
    }
    const uint32_t now = millis();

    if (!m) {
      locking = 0;
      if ((uint32_t)(now - last_seen) >= p->lost_confirm_ms) {
        motorA_set(1, 0);
        motorB_set(1, 0);
        return 0;
      }
      if (!stealth) delay_ms(1);
      continue;
    }
    last_seen = now;

    const int8_t center = (m & SM_FRONT) ? 0 : enemy_center_deg(m, 0, 0);
    const uint8_t err = abs_deg(center);
    const uint8_t front_ok = (!p->lock_need_front || (m & SM_FRONT)) ? 1 : 0;

    if (err <= p->lock_tol_deg && front_ok) {
      // 正面に入った。振りを止めて、確定時間だけ待つ。
      motorA_set(1, 0);
      motorB_set(1, 0);
      if (!locking) { locking = 1; lock_start = now; }
      if ((uint32_t)(now - lock_start) >= p->lock_confirm_ms) return 1;
    } else {
      locking = 0;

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

    if (!stealth) delay_ms(1);
  }

  return 0;
}

// 三枚刃: コの字の回り込み後の最終捕捉を受け付けている間は1
static inline uint8_t blade3_final_armed(void) {
  return (blade3_final_until != 0 && (int32_t)(millis() - blade3_final_until) < 0) ? 1 : 0;
}

// 三枚刃の中心ロック後の攻め。
// コの字の後(最終の捕捉)なら白線まで押す。それ以外は中心追従→正面に居続けたらコの字。
static inline void blade3_attack_after_lock(void) {
  if (blade3_final_armed()) {
    blade3_final_until = 0;
    forward_interception();
  } else {
    blade3_forward_interception();
  }
}

/* ===================== 旗マシン対策 (flag_tactics.ino から統合) =====================
   敵種別で旗(SW4)を選ぶと、初動から最後までこの節の ft_* で動く。
   (以前の flag_capture() 方式は30°/60°センサー前提だったので、センサーを3個にした時に削除した)

   旗を選んだ時の戦略番号(7セグ):
     0 Auto_wait     : R★Ace用。センサーで位置を見て、狙う角を自動で決めて速攻
     2 Left_charge   : 左の角を狙って速攻（角は自分で指定、状況が変われば自動で修正）
     6 Right_charge  : 右の角を狙って速攻
     4 Left_U_curve  : 共通の初動（左へ振り出し、右へ弧を描いて横から攻める）。旗はスタート時に本体の中心へ向き直り、
                       回り込んだ後は ft_loop() の FS_FACE が本体の中心へ補正する
     8 Right_U_curve : 同上の左右反転
     3 Left_dodge    : クロッカス用。スタートで左前へかわし、通り過ぎた相手の方へ向き直る
     7 Right_dodge   : クロッカス用。スタートで右前へかわし、通り過ぎた相手の方へ向き直る
     1 Left_hold     : NORISK用。左前へかわし、その後は追わずにその場で向きを合わせて迎え撃つ
     5 Right_hold    : NORISK用。右前へかわし、その後は追わずにその場で向きを合わせて迎え撃つ
     9               : 既存の初動（Rush）を使い、終わったら自動へ

   流れ:
     loop() → 初動: flag_run_opening() / その後: auto_mode_flag() が毎ループ ft_loop() を1回呼ぶ。
     ft_loop() は待ちを入れずにすぐ戻るので、白線・stop・PB0 は loop() 側の既存処理がそのまま効く。

   センサー番号の対応(ft_* の中の番号 = OS番号):
     1:左90° ← OS1   5:正面 ← OS5   8:右90° ← OS8
     (2・3・4・6・7 は外したので常にOFF)
   正面判定: 「5がON＝正面に相手」として押しに入る。
   旗の釣り判定（初動後のAutoのみ）: 押している最中に真横（1か8）の片側だけが反応したら、
             正面は旗で本体は横にいると判断し、バックしながら本体へ向き直り（くの字）、
             逆サイドから入り直す。両側が同時に反応したときは旗が本体の左右に張り出して
             いるだけ（本体は正面）とみなして押し続ける。
             ※白線以外でバックするのはこの動作だけ（5秒のRetryは旗では使わない）。後ろの白線センサーは
               ないので、バックは FT_BAIT_BACK_MS で必ず止めて本体へ切り込む
   振り向き（FS_TURN_TO）: 真横に反応した側へ、その場で90°だけ回る。
             時間は固定旋回表の TURN90、速さは FT_TURN_SPEED。
   見失った時: 向き直り（FS_FACE）でセンサ(1・5・8)のどれにも反応がなければ、auto_mode_flag() が
             他の敵種別と同じ探索 search() に入る。どれかが反応したら探索を打ち切って ft_loop() へ戻る。
             （FS_FACE のゆっくり旋回と FS_STEP は、反応はあるがまだ確定していない短い間だけ働く）
*/

// ---- この機体との接続部 ----
// 1 = 旗(SW4)を選んだ時に ft_* で動く
static inline uint8_t flag_v2_active(void) {
  return (enemy_type == ENEMY_FLAG && !radio_mode) ? 1 : 0;
}

// bit1〜bit8 = センサー1〜8 がON(つないでいるのは 1・5・8 だけ)
uint16_t ft_readOpp() {
  return (uint16_t)((sensor_mask_read_fast() & SM_ENEMY) << 1);   // センサー番号 = OS番号
}

// 白線のバック中、または loop() 側で白線処理をした直後か。
bool ft_lineDetected() { return back_active || ft_line_evt; }

// バックと振り返りそのものは ISR・After_line_detection() が行うので、
// ここでは「処理済み」にするだけ。この後 ft_loop() が仕切り直す。
void ft_whiteLineAction() { ft_line_evt = 0; }

// -255〜255。正転⇔逆転が切り替わる時のPWM抜きは motorA_set()/motorB_set() が行う。
void ft_motor(int l, int r) {
  motorA_set((l >= 0) ? 1 : 0, (uint8_t)constrain(abs(l), 0, 255));
  motorB_set((r >= 0) ? 1 : 0, (uint8_t)constrain(abs(r), 0, 255));
}

// セル数は BATTERY_10S / BATTERY_8S で決める
#ifdef BATTERY_8S
bool ft_is10Cell() { return false; }
#else
bool ft_is10Cell() { return true; }
#endif

// ---- パラメータ（8セル基準・すべて要実測）----
const int      FT_FULL          = 255;
const int      FT_SPIN          = 170;  // 砲台旋回の速さ
const int8_t   FT_RACE_DEF_SIDE = 1;    // Auto_wait で相手が中央のときに狙う角 1=右 -1=左
const uint16_t FT_RACE_OFS_MS   = 100;  // 角へ振る時間
const uint16_t FT_RACE_TURN_MS  = 300;  // 正面にいないとき向き直る上限
const uint16_t FT_RACE_DASH_MS  = 600;  // 何も捉えずに速攻を続ける上限
// ---- かわす（Left_dodge / Right_dodge）: スタート直後に全速で突っ込んでくる相手（クロッカス）用 ----
// 突っ込んでくる線から斜め前へ外れ、通り過ぎた相手の横/後ろへ向き直る。
// かわしている間は敵センサで動きを変えない（最初は正面に相手がいるので、見ると押しに入ってしまう）。
const uint16_t FT_DODGE_OUT_MS    = 200;  // 斜め前へ外れる時間（仮）
const int8_t   FT_DODGE_OUT_INNER = 10;   // 外れる時の内輪[%]（小さいほど真横寄り）（仮）
const uint16_t FT_PUSH_LOCK_MS  = 300;  // 正面が消えても横を無視して押し続ける時間
const uint16_t FT_LOST_MS       = 200;  // 見失い判定
const uint16_t FT_WAIT_MAX_MS   = 3000; // にらみ合いの上限
const uint16_t FT_STEP_MS       = 250;  // 上限後に詰める時間

// ---- 本体の中心（旗に惑わされない）----
// 正面(5)が見えていれば正面=0°。見えていなければ真横の側(-90°/+90°)。
// 左右の真横が両方なら、両側の旗の間=正面(0°)に本体がいるとみなす。
const uint8_t  FT_CENTER_STRAIGHT_DEG = 15;   // 中心がこの角度以内なら回らずに前へ出る
const int      FT_PROBE_SPEED   = 200;  // 両側の旗の真ん中へ前進して正面センサで本体を探す速さ
const uint16_t FT_PROBE_MS      = 300;  // その前進の上限時間
const uint8_t  FT_WIDE_CONF_TK  = 4;    // 真横(1/8)だけで向き直る時は、この tick 数続くまで待つ
                                        // （真横は即反応の設定なので、旗のはためきの一瞬では振り向かないため）

// ---- 振り向き（TURN_TO）: その場で90°回る ----
// 時間はこの機体の固定旋回表の TURN90(8セル/10セルで自動切替)。値を直す時は固定旋回表の方を直す
const int      FT_TURN_SPEED    = 255;  // 振り向き旋回の速さ
const uint16_t FT_BAIT_FRONT_MS = 40;   // 釣り判定: 正面で捉えてから判定を始めるまで
const uint8_t  FT_BAIT_SIDE_TK  = 15;   // 釣り判定: 真横が続くtick数（15tick=30ms）
const uint16_t FT_BAIT_BACK_MS  = 150;  // くの字の1画目: バックしながら向き直る時間
const int8_t   FT_BAIT_BACK_IN  = 30;   // バック時の内輪[%]（小さいほど鋭く向き直る）
const uint16_t FT_BAIT_IN_MS    = 300;  // くの字の2画目: 本体へ切り込む上限時間
const int8_t   FT_BAIT_IN_INNER = 40;   // 切り込みの内輪[%]
const uint16_t FT_BAIT_COOL_MS  = 500;  // 一度やったら次の釣り判定まで空ける時間

// 確認tick数（1tick=2ms）。0=即時。2・3・4・6・7 は外したセンサー（常にOFF）
//                        -   1  2  3  4  5  6  7  8
const uint8_t FT_TH[9] = {0, 0, 0, 0, 0, 3, 0, 0, 0};

// ---- 状態 ----
const uint8_t FS_RACE_TURN = 0, FS_DASH = 1, /* 2,3: 未使用(旧U_curve) */
              FS_TURN_TO = 4, FS_PUSH = 5, FS_FACE = 6, FS_STEP = 7,
              FS_BAIT_BACK = 8, FS_BAIT_IN = 9, /* 10: 未使用(旧 後ろ白線から戻す) */ FS_DODGE_OUT = 11,
              FS_PROBE = 12;

uint8_t  ftSt;
uint32_t ftStT, ftTickT, ftSweepAt, ftLastAny;
uint16_t ftRaw;
uint8_t  ftConf[9], ftSweepPos[2];
uint32_t ftLastOn[9], ftSweepT[2];
int8_t   ftLastSide = 1, ftSweepDir = 0;
int8_t   ftManualAim = 0;   // 0=自動 / -1,1=指定した角
int8_t   ftAimDir = 0;      // 速攻の最初に振る向き（0=振らない）
bool     ftInAuto = false;  // 初動が終わってAutoに入ったか
uint32_t ftPushSince, ftBaitAt;
int8_t   ftBaitDir = 1;     // 本体がいる側（-1=左 1=右）
int8_t   ftTurnDir = 1;     // 振り向きで回る向き
uint16_t ftTurnMs  = 0;     // 振り向きで回る時間（90°ぶん）
int8_t   ftDodgeDir = -1;   // かわす向き（-1=左 1=右）
int8_t   ftBodyDeg = 0;     // 最後に割り出した本体の中心[deg]（左-/右+）
uint32_t ftBodyAt  = 0;     // それを割り出した時刻（0=まだ）
bool     ftHold = false;    // 迎え撃つ（NORISK用）: 見失っても探索で動き回らず、その場で回って探す

// ---- 小物 ----
uint16_t ftT(uint16_t ms) { return ft_is10Cell() ? (uint16_t)((uint32_t)ms * 8 / 10) : ms; }
void     ftGo(uint8_t s) { ftSt = s; ftStT = millis(); }
void     ftGoPush() { ftGo(FS_PUSH); ftPushSince = millis(); }
uint32_t ftEl() { return millis() - ftStT; }
bool ftRawOn(uint8_t i) { return ftRaw & (1u << i); }
bool ftStable(uint8_t i) { return FT_TH[i] == 0 ? ftRawOn(i) : ftConf[i] >= FT_TH[i]; }
bool ftHeld(uint8_t i, uint16_t ms) { return millis() - ftLastOn[i] < ms; }
bool ftFront() { return ftStable(5); }            // 5＝正面に相手
bool ftFrontRaw() { return ftRawOn(5); }
bool ftSweeping() { return ftSweepDir != 0 && millis() - ftSweepAt < 150; }
bool ftSideThreat() { return ftRawOn(1) || ftRawOn(8); }       // 真横は即反応
// 押し中に真横の片側だけが続けて反応 → その側に本体（正面は旗）。両側なら0
int8_t ftBaitSide() {
  bool l = ftConf[1] >= FT_BAIT_SIDE_TK, r = ftConf[8] >= FT_BAIT_SIDE_TK;
  if (l && !r) return -1;
  if (r && !l) return 1;
  return 0;
}

// 片側の真横(1 / 8)が反応しているか 1:あり 0:なし
uint8_t ftPos(int8_t side) {
  return ftStable(side < 0 ? 1 : 8) ? 1 : 0;
}

// ---- 本体の中心[deg]（左-/右+）。見えていなければ false ----
//   正面(5)=0。見えなければ真横の側(-90/+90)。左右両方なら間の 0
bool ftCenter(int8_t *deg) {
  bool l = ftStable(1), r = ftStable(8);
  if (ftStable(5))  *deg = 0;      // 正面に本体（真横の反応は旗）
  else if (l && r)  *deg = 0;      // 両側の旗の真ん中
  else if (l)       *deg = -90;
  else if (r)       *deg = 90;
  else return false;
  ftBodyDeg = *deg; ftBodyAt = millis();
  return true;
}

// 中心の側へ振り向く（90°。固定旋回表の時間）
void ftGoTurnDeg(int8_t deg) {
  ftGoTurn(deg < 0 ? -1 : 1);
}

// ---- センサー読み（持続時間フィルタ）----
void ftSense() {
  ftRaw = ft_readOpp();
  uint32_t now = millis();
  for (uint8_t i = 1; i <= 8; i++) if (ftRawOn(i)) ftLastOn[i] = now;
  if (now - ftTickT < 2) return;
  ftTickT = now;
  for (uint8_t i = 1; i <= 8; i++) {
    if (ftRawOn(i)) { if (ftConf[i] < 40) ftConf[i]++; }
    else ftConf[i] = ftConf[i] > 2 ? ftConf[i] - 2 : 0;   // 消えるのは速く
  }
}

// ---- 外側への流れ（逃げ・回り込み）と最後に見えた側 ----
void ftTrack() {
  uint32_t now = millis();
  int8_t c;
  ftCenter(&c);                          // 本体の中心を毎回更新しておく（ftBodyDeg / ftBodyAt）
  if (ftFront()) {
    ftLastAny = now;
    for (uint8_t s = 0; s < 2; s++) { ftSweepPos[s] = 0; ftSweepT[s] = now; }
  }
  for (uint8_t s = 0; s < 2; s++) {
    int8_t  side = (s == 0) ? -1 : 1;
    uint8_t pos  = ftPos(side);
    if (!pos) continue;
    ftLastSide = side;
    ftLastAny  = now;
    if (pos > ftSweepPos[s] && now - ftSweepT[s] < 200) { ftSweepDir = side; ftSweepAt = now; }
    ftSweepPos[s] = pos;
    ftSweepT[s]   = now;
  }
}

// ---- 駆動 ----
void ftArc(int8_t dir, int8_t inner) {   // 前進旋回。inner=内輪[%]（負で信地寄り）
  int in = (long)FT_FULL * inner / 100;
  if (dir < 0) ft_motor(in, FT_FULL); else ft_motor(FT_FULL, in);
}
void ftSpin(int8_t dir, int sp) { if (dir < 0) ft_motor(-sp, sp); else ft_motor(sp, -sp); }
void ftBackArc(int8_t dir, int8_t inner) {   // 後退しながら機首を dir 側へ振る
  int in = (long)FT_FULL * inner / 100;
  if (dir > 0) ft_motor(-in, -FT_FULL); else ft_motor(-FT_FULL, -in);
}
void ftStraightBias() {                  // 押し: 正面は1個なので全速の直進（真横の反応＝旗では曲げない）
  ft_motor(FT_FULL, FT_FULL);
}

// ---- 速攻の開始（Auto_wait / Left_charge / Right_charge 共通）----
// 自動の角選び:
//   5(正面)がON : 相手はほぼ真正面 → FT_RACE_DEF_SIDE の角へ少し振る
//   5がOFF      : 真横(1/8)に見えていればその側へ向き直り、5が捉えた瞬間に直進 → 手前の角
// 角を指定した場合（charge）は、捉えたあと指定の角へ少し振る
void ftStartRace(int8_t manual) {
  ftManualAim = manual;
  if (ftFrontRaw()) {
    ftAimDir = manual ? manual : FT_RACE_DEF_SIDE;
    ftGo(FS_DASH);
  } else if (ftRawOn(1)) { ftLastSide = -1; ftGo(FS_RACE_TURN); }   // 左90°
  else if   (ftRawOn(8)) { ftLastSide =  1; ftGo(FS_RACE_TURN); }   // 右90°
  else { ftAimDir = manual; ftGo(FS_DASH); }                       // 何も見えない
}

// ---- 振り向きの開始: 真横に反応した側へ90°回る ----
void ftGoTurn(int8_t d) {                  // d 側へ 90° 回る
  ftTurnDir = d;
  ftTurnMs  = TURN90;
  ftGo(FS_TURN_TO);
}
void ftGoTurnTo() {
  ftGoTurn(ftSweeping() ? ftSweepDir : ftLastSide);
}

// ---- 公開関数 ----
void ft_enterFight() { ftInAuto = true; ftLastAny = millis(); ftGo(FS_FACE); }

bool ft_begin(uint8_t no) {
  for (uint8_t i = 0; i < 9; i++) { ftConf[i] = 0; ftLastOn[i] = 0; }
  ftSweepDir = 0; ftSweepPos[0] = ftSweepPos[1] = 0;
  ftLastAny = millis();
  ftInAuto = false; ftBaitAt = millis() - FT_BAIT_COOL_MS;
  ftHold = false;
  ftRaw = ft_readOpp();
  switch (no) {
    case 0: ftStartRace(0);  return true;   // Auto_wait（R★Ace・角は自動）
    case 2: ftStartRace(-1); return true;   // Left_charge（左の角）
    case 6: ftStartRace(1);  return true;   // Right_charge（右の角）
    case 3: ftDodgeDir = -1; ftLastSide =  1; ftGo(FS_DODGE_OUT); return true;   // Left_dodge（クロッカス）
    case 7: ftDodgeDir =  1; ftLastSide = -1; ftGo(FS_DODGE_OUT); return true;   // Right_dodge（クロッカス）
    // NORISK: スタートで突っ込み、その後は相手の周りや土俵のふちを速く回る。
    // 初動はかわすのと同じ。その後は追いかけず、その場で向きを合わせて正面に来たら押す。
    case 1: ftHold = true; ftDodgeDir = -1; ftLastSide =  1; ftGo(FS_DODGE_OUT); return true; // Left_hold（NORISK）
    case 5: ftHold = true; ftDodgeDir =  1; ftLastSide = -1; ftGo(FS_DODGE_OUT); return true; // Right_hold（NORISK）
  }
  return false;                             // 4/8(U_curve)・9(Rush) は共通の初動へ
}

// 既存の初動の最中に毎回呼ぶ。true なら初動を打ち切って ft_loop() へ
bool ft_openingPoll() {
  ftSense();
  ftTrack();
  if (ftFront())      { ftGoPush();      return true; }  // 正面に捉えたら押しへ
  if (ftSideThreat()) { ftGoTurnTo(); return true; }  // 真横に来たら向き直りへ
  return false;
}

void ft_loop() {
  ftSense();
  ftTrack();
  if (ft_lineDetected()) { ft_whiteLineAction(); ft_enterFight(); return; }
  uint32_t now = millis();

  switch (ftSt) {
    case FS_RACE_TURN:                    // 正面にいなければ、5が捉えるまで向き直る
      ftArc(ftLastSide, -40);
      if (ftFrontRaw() || ftEl() > ftT(FT_RACE_TURN_MS)) { ftAimDir = ftManualAim; ftGo(FS_DASH); }
      break;

    case FS_DASH:                         // 速攻。角へ振る間だけは振りを優先
      if (ftAimDir && ftEl() < ftT(FT_RACE_OFS_MS)) { ftArc(ftAimDir, 85); if (ftSideThreat()) ftGoTurnTo(); break; }
      ft_motor(FT_FULL, FT_FULL);
      if (ftFront())                           ftGoPush();
      else if (ftSweeping() || ftSideThreat()) ftGoTurnTo();   // 動き出した→自動で修正
      else if (ftEl() > ftT(FT_RACE_DASH_MS))  ft_enterFight();
      break;

    case FS_DODGE_OUT:                    // かわす: 斜め前へ外れる（敵センサは見ない）
      ftArc(ftDodgeDir, FT_DODGE_OUT_INNER);
      if (ftEl() > ftT(FT_DODGE_OUT_MS)) {
        // 相手はかわした側の反対を通り過ぎる。見えていればその位置へ、見えなければ90°向き直る
        ftLastSide = -ftDodgeDir;
        if (ftFront())              ftGoPush();
        else if (ftPos(ftDodgeDir)) ft_enterFight();   // かわした側に見えている → 自動で向き直る
        else                        ftGoTurn(-ftDodgeDir);   // 通り過ぎた側へ90°
      }
      break;

    case FS_TURN_TO:                    // その場で90°回る。終わったら正面を確認
      if (ftEl() < ftTurnMs) { ftSpin(ftTurnDir, FT_TURN_SPEED); break; }
      if (ftFront()) ftGoPush();
      else           ft_enterFight();     // 捉えていなければAutoで向きを合わせ直す
      break;

    case FS_PUSH: {                       // 5で捉えている間は全速で押す（1・8は無視）
      int8_t bs = ftBaitSide();
      if (ftInAuto && bs && ftFront() && now - ftPushSince > FT_BAIT_FRONT_MS
          && now - ftBaitAt > FT_BAIT_COOL_MS) {           // 旗に釣られた → くの字で入り直す
        ftBaitDir = bs; ftBaitAt = now; ftGo(FS_BAIT_BACK); break;
      }
      ftStraightBias();
      if (ftFront()) ftStT = now;         // 捉えている間はロック延長
      else if (ftEl() > FT_PUSH_LOCK_MS) { if (ftSweeping()) ftGoTurnTo(); else ft_enterFight(); }
      break;
    }

    case FS_BAIT_BACK:                    // くの字1画目: バックしながら本体側へ機首を振る
      ftBackArc(ftBaitDir, FT_BAIT_BACK_IN);
      if (ftEl() > ftT(FT_BAIT_BACK_MS)) ftGo(FS_BAIT_IN);
      break;

    case FS_BAIT_IN: {                    // くの字2画目: 本体へ切り込む（真横に残っていれば鋭く）
      bool stillSide = ftRawOn(ftBaitDir < 0 ? 1 : 8);
      ftArc(ftBaitDir, stillSide ? 0 : FT_BAIT_IN_INNER);
      if (ftFront())                          ftGoPush();
      else if (ftEl() > ftT(FT_BAIT_IN_MS))   ft_enterFight();
      break;
    }

    case FS_FACE: {                       // 自動: 大きく動かず正面を向け続ける
      if (ftFront()) { ftGoPush(); break; }
      int8_t c;
      if (ftCenter(&c)) {                      // 本体の中心へ向く
        uint8_t a = (uint8_t)(c < 0 ? -c : c);
        if (a >= 75 && ftConf[c < 0 ? 1 : 8] < FT_WIDE_CONF_TK) break;   // 真横だけ → 少し待って確かめる
        if (a <= FT_CENTER_STRAIGHT_DEG) ftGo(FS_PROBE);   // 両側の旗の真ん中=正面 → 前へ出て本体を探す
        else                             ftGoTurnDeg(c);   // 真横の側へ90°回る
        break;
      }
      int8_t d = ftLastSide;
      ftSpin(d, FT_SPIN * 2 / 3);             // 何も見えない間だけ、最後に見えた側へゆっくり探す
      if (now - ftLastAny > FT_WAIT_MAX_MS) ftGo(FS_STEP);
      break;
    }

    case FS_PROBE: {                      // 両側の旗の真ん中へまっすぐ出る。正面が捉えたら押す
      ft_motor(FT_PROBE_SPEED, FT_PROBE_SPEED);
      int8_t c;
      if (ftFront()) { ftGoPush(); break; }
      bool ok = ftCenter(&c);
      if (!ok || (uint8_t)(c < 0 ? -c : c) > FT_CENTER_STRAIGHT_DEG || ftEl() > ftT(FT_PROBE_MS)) ft_enterFight();
      break;
    }

    case FS_STEP:                         // にらみ合いが長いとき最後に見えた側へ短く詰める
      ftArc(ftLastSide, 60);
      if (ftFront())                      ftGoPush();
      else if (ftEl() > ftT(FT_STEP_MS))  ft_enterFight();
      break;
  }
}

// 旗の初動。RUN開始直後に1回だけ loop() から呼ぶ。
// 0〜3,5〜7 は ft_begin() が準備だけして戻り、動きは ft_loop() が進める。
// 4/8(U_curve)・9(Rush) は共通の初動を実行する。その最中は responsive_motion_wait_ms() が
// ft_openingPoll() を呼び、敵を捉えたら ft_open_hit=1 にして残りの動作を打ち切る。
static inline void flag_run_opening(void) {
  ft_open_hit = 0;
  ft_line_evt = 0;
  if (ft_begin(selected_action)) return;

  ft_opening_active = 1;
  selected_first_action_func();
  ft_opening_active = 0;

  if (!ft_open_hit) ft_enterFight();   // 最後まで終わった → 自動へ
  ft_open_hit = 0;
}

/* ===================== 黒/ステルス対策 (鏡面型) =====================
   黒い機体は光を吸収するので、センサは角・縁・ステルスの効いていない部分に
   短い時間だけ反応する。その短い反応を逃さず、見えたらすぐ動くことを優先する。

   1. 判定の基本周期は1ms(センサ自体の応答が約1msのため)。
      1msの間に200us間隔で5回読み、同じセンサが STEALTH_MIN_SUBHITS 回(2回)当たった
      時点で1msの終わりを待たずに確定して即動く(早期確定)。
      → 反応が始まってから約0.2〜0.4msで動き出す。数usのノイズは1回しか当たらないので捨てる。
   2. 正面(OS5)で捉えたら → 共通の押し(白線まで・Retryあり)
   3. 真横(90°)で見えたら → 他の敵種別と同じ center_lock() で、正面に入るまで振る。
      ただし鏡面型は上限60msで打ち切る(追わずに「向き直る程度」にとどめる)。
   4. 何も見えない時は追いかけず、その場で迎え撃つ(stealth_guard_search)。
      速い相手は放っておいても向こうから来るので、動き回って横や背中をさらすより、
      相手の方を向いて待つ方が有利。近づくほど黒い面でも反応しやすくなる。
*/
#define STEALTH_SUBSAMPLES         5U   // 1msの中で読む回数
#define STEALTH_SUB_US           200U   // 読む間隔[us] (5回×200us = 1ms)
#define STEALTH_MIN_SUBHITS        2U   // 1ms内で同じセンサがこの回数当たったら確定(1〜3)
#define STEALTH_SCORE_MAX         24U   // 判定用スコア上限
#define STEALTH_SCORE_ATTACK      24U   // 確定したらスコアに加算(ON以上=即ON)
#define STEALTH_SCORE_DECAY        4U   // 反応なしの1msで減算(24/4 = 約6ms保持)
#define STEALTH_SCORE_ON          12U   // この値以上でON

// 1ms内カウント。可変シフト(1U<<i)はAVRで遅いので、ビットをずらしながら数える。
// 戻り値: この読み取りで STEALTH_MIN_SUBHITS に達したセンサ
static inline uint16_t st_count_hits(uint16_t raw, uint8_t *cnt) {
  uint16_t conf = 0;
  uint16_t b = 1;
  for (uint8_t i = 0; i < SENSOR_COUNT; i++, b <<= 1) {
    if ((raw & b) && ++cnt[i] >= STEALTH_MIN_SUBHITS) conf |= b;
  }
  return conf;
}

// 200us周期を micros() の締め切りで守る(処理時間の分だけ周期が延びないように)。
static inline void st_wait_until(uint32_t *next_us) {
  *next_us += STEALTH_SUB_US;
  uint32_t now = micros();
  if ((int32_t)(now - *next_us) > (int32_t)STEALTH_SUB_US) {
    *next_us = now;           // 大きく遅れた(割り込み等)ら仕切り直す
    return;
  }
  while ((int32_t)(micros() - *next_us) < 0) { }
}

// 反応した側を記録する(見失い後に回す向き用)
// 鏡面型の反応を、他の敵種別と同じ「反応しているセンサ全部の角度を平均した方向」として記憶する。
// (鏡面型は stealth_sense_1ms() で読み、sensor_update() を通らないため、ここで記録する)
static inline void st_note_side(uint16_t m) {
  const uint32_t t = millis();
  last_center_seen_ms = t ? t : 1;
  last_center_deg = enemy_center_deg(m, 0, 0);
}

// 固定モーション中・auto入口・押し・回転用。最大1msかけて5回読む。
// 同じセンサが2回当たった時点で1msの終わりを待たずに返す(早期確定)。
static inline uint16_t stealth_sense_1ms(void) {
  uint8_t cnt[SENSOR_COUNT] = {0,0,0,0,0,0,0,0};
  const uint16_t en = enemy_prof()->enable_mask & SM_ENEMY;
  uint32_t next_us = micros();

  for (uint8_t k = 0; k < STEALTH_SUBSAMPLES; k++) {
    const uint16_t raw = sensor_mask_read_fast() & en;
    const uint16_t conf = raw ? st_count_hits(raw, cnt) : 0;

    if (conf) {
      // 早期確定: 確定したセンサは即ON
      uint16_t b = 1;
      for (uint8_t i = 0; i < SENSOR_COUNT; i++, b <<= 1) {
        if (conf & b) st_score[i] = STEALTH_SCORE_MAX;
      }
      st_out |= conf;
      st_note_side(conf);
      sensor_mask = st_out;
      return conf;   // 今確定したセンサだけを返す(保持中の古い反応は混ぜない)
    }

    st_wait_until(&next_us);
  }

  // 1msの間どれも確定しなかった: スコアを下げる(途切れの橋渡し)
  uint16_t b = 1;
  for (uint8_t i = 0; i < SENSOR_COUNT; i++, b <<= 1) {
    uint8_t sc = st_score[i];
    sc = (sc > STEALTH_SCORE_DECAY) ? (uint8_t)(sc - STEALTH_SCORE_DECAY) : 0;
    st_score[i] = sc;
    if (sc == 0) st_out &= ~b;
  }
  sensor_mask = st_out;
  return st_out;       // 保持中の反応
}

// 黒/ステルス対策の捕捉。first は反応した瞬間のセンサ値(読み直さずに即動く)。
// 戻り値: 1=正面で捉えて押した, 0=捉えられなかった(→ auto_mode_mirror の探索へ)
static inline uint8_t stealth_capture(uint16_t first) {
  first &= SM_ENEMY;
  if (!first) return 0;
  st_note_side(first);

  const uint8_t l = (first & SM_LEFT) ? 1 : 0;
  const uint8_t r = (first & SM_RIGHT) ? 1 : 0;

  // 正面、または左右両側 → そのまま押す
  if ((first & SM_FRONT) || (l && r)) {
    forward_interception();
    return 1;
  }

  // 横 → 平均化で中心を出して正面へ(鏡面型は上限60ms。追わずに向き直る程度)
  if (center_lock()) {
    forward_interception();
    return 1;
  }
  return 0;
}

// 真横(90°)で見えた敵を、その側へピボットで回して正面(OS5)へ入れる。
// 正面に入った瞬間、forward_interception()へ接続する。
// 左右の真横が両方見えた時は、相手は正面の先にいるとみなしてそのまま押す。
// 戻り値: 1=何らかの捕捉/攻撃処理を実行した、0=敵なし。
static inline uint8_t capture_front(uint16_t first_mask) {
  if (!(safety_ok && sys_state == SYS_RUN)) return 1;
  if (first_mask == 0) return 0;

  const EnemyProfile *p = enemy_prof();
  const uint16_t limit_ms = p->capture_side_ms;

  if ((first_mask & SM_FRONT) || ((first_mask & SM_LEFT) && (first_mask & SM_RIGHT))) {
    forward_interception();
    return 1;
  }

  if (first_mask & SM_LEFT) {
    // 左90°: その場で左へピボットして正面へ入れる。
    motorA_set(0, pivot_spd_L);
    motorB_set(1, pivot_spd_R);
  } else if (first_mask & SM_RIGHT) {
    // 右90°: その場で右へピボットして正面へ入れる。
    motorA_set(1, pivot_spd_L);
    motorB_set(0, pivot_spd_R);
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
//   CAP_FLAG(旗)          : 何もしない(旗は ft_loop() が動かす)。
//   CAP_STD               : 従来どおり capture_front()。
// first_mask: 検出した瞬間のセンサ値。読み直すと短い反応(黒い相手)が消えていることがあるので、
// 検出した値そのままで反応を始める。
static inline void enemy_react_mask(uint16_t first_mask) {
  const uint16_t m = first_mask & SM_ENEMY;
  if (!m) return;

  switch (enemy_prof()->capture_style) {
    case CAP_CENTER_LOCK:
      if (center_lock()) {
        if (enemy_type == ENEMY_BLADE3) blade3_attack_after_lock();
        else                            forward_interception();
      }
      return;

    case CAP_FLAG:
      // 旗は ft_loop() が自分でセンサーを見て動くので、ここでは何もしない。
      return;

    case CAP_STEALTH:
      stealth_capture(m);   // 捉えられなければ auto_mode_mirror() の動き回る探索へ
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

// back() 用: 1の間は「真横(90°)で見えた敵」では固定動作を中断せず、
// 最初に見えた時の反応(motion_side_mask)だけ覚えておく。正面(OS5)が見えた時は今までどおり中断して反応する。
static uint8_t  motion_side_defer = 0;
static uint16_t motion_side_mask  = 0;

// 固定動作中の待ち時間を、1ms単位のセンサ監視付き待ちにする。
// 戻り値: 1=敵/白線/停止要求で固定動作を中断, 0=予定時間完了
static inline uint8_t responsive_motion_wait_ms(uint16_t ms) {
  while (ms--) {
    if (run_abort_check()) return 1;

    // FRS/FLS外部割り込みによる白線バックが始まったら、固定動作を上書きしない。
    if (back_active) return 1;

    // Rush の外回り中: 反応の有無だけを見る。1秒見失ったら打ち切る。
    if (rush_watch) {
      const uint32_t now = millis();
      if (sensor_mask_read_fast() & SM_ENEMY) rush_last_seen_ms = now;
      else if ((uint32_t)(now - rush_last_seen_ms) >= RUSH_LOST_MS) {
        rush_lost = 1;
        return 1;
      }
    }

    if (flag_v2_active()) {
      // 旗: 既存の捕捉(enemy_react)には入らない。初動中だけ ft_openingPoll() で敵を見る。
      // 白線復帰の短い旋回/前進では敵を見ず、終わったら ft_loop() に任せる。
      if (ft_opening_active && !motion_blind && ft_openingPoll()) {
        ft_open_hit = 1;
        return 1;
      }
      // 探索中: センサ(1・5・8)のどれかが反応したら探索をやめて ft_loop() に任せる
      if (ft_search_active && ft_readOpp()) {
        motion_enemy_latch = 1;
        return 1;
      }
    } else if (!radio_mode && !motion_blind) {
      const EnemyProfile *p = enemy_prof();

      if (p->capture_style == CAP_STEALTH) {
        // 黒/ステルス: 1msの待ちの間に5回読んでフィルタ(stealth_sense_1ms)。
        const uint16_t m = stealth_sense_1ms();
        const uint16_t hit = m & p->motion_react_mask;
        if (hit) {
          if (motion_side_defer && !(hit & SM_FRONT)) {
            if (!motion_side_mask) motion_side_mask = hit;   // 正面以外: 後退は続け、最初の反応だけ覚える
          } else {
            motion_enemy_latch = 1;
            enemy_react_mask(m);
            return 1;
          }
        }
        continue;   // 読み取りで約1ms経過しているので delay は不要
      }

      sensor_update();

      // どのセンサで固定動作を中断するかは敵種別プロファイルの motion_react_mask。
      const uint16_t hit = sensor_mask & p->motion_react_mask;
      if (hit) {
        if (motion_side_defer && !(hit & SM_FRONT)) {
          if (!motion_side_mask) motion_side_mask = hit;     // 正面以外: 後退は続け、最初の反応だけ覚える
        } else {
          motion_enemy_latch = 1;
          enemy_react_mask(sensor_mask);
          return 1;
        }
      }
    }

    delay_ms(MOTION_POLL_STEP_MS);
  }
  return 0;
}

static inline void forward(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(1, fwd_spd_L);
  motorB_set(1, fwd_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void left(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(1, left_spd_L);
  motorB_set(1, left_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void right(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(1, right_spd_L);
  motorB_set(1, right_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void back(uint16_t ms) {
  // 後退中もOSを見る。
  //   正面(OS5)に見えた → 今までどおり後退をやめて、すぐ捕捉・押しへ。
  //   真横(90°)に見えた → 後退は最後まで続け、終わった直後にその敵へ向き直る。
  if (motion_latch_handle()) return;
  motorA_set(0, back_spd_L);
  motorB_set(0, back_spd_R);

  motion_side_mask  = 0;
  motion_side_defer = 1;
  const uint8_t aborted = responsive_motion_wait_ms(ms);
  motion_side_defer = 0;

  const uint16_t seen = motion_side_mask;
  motion_side_mask = 0;
  if (!aborted && seen) {
    enemy_react_mask(seen);  // 見えた方向へ向き直って捕捉する(敵種別ごとの反応)
  }
}

static inline void pivot_left(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(0, pivot_spd_L);
  motorB_set(1, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void pivot_right(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(1, pivot_spd_L);
  motorB_set(0, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void spin_left(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(0, pivot_spd_L);
  motorB_set(1, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

static inline void spin_right(uint16_t ms) {
  if (motion_latch_handle()) return;
  motorA_set(1, pivot_spd_L);
  motorB_set(0, pivot_spd_R);
  responsive_motion_wait_ms(ms);
}

// 弧を描いて前進する(両輪前進・左右で速度差)。spdL=左輪, spdR=右輪。
// 左輪が速いと右へ曲がる、右輪が速いと左へ曲がる。
static inline void arc_ms(uint8_t spdL, uint8_t spdR, uint16_t ms) {
  if (motion_latch_handle()) return;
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
  ft_opening_active = 0;
  ft_open_hit = 0;
  ft_line_evt = 0;
  ft_search_active = 0;
  rush_watch = 0;
  rush_lost = 0;
  retry_pending = 0;
  rush_reacquire_pending = 0;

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
  {
    const uint32_t t = millis();
    front_line_done_ms = t ? t : 1;
  }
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
// PINFを1回だけ読み、OS1/OS5/OS8 を bit0/bit4/bit7 へ詰める(LOW=検出)。外したセンサーのピンは読まない。
static inline uint16_t sensor_mask_read_fast(void) {
  // 対物センサを使わないモードでは常に「反応なし」を返す。
  // 「自ラジ」では将来この読出しを利用できるが、
  // 現段階の self_radio_assist_task() はこの関数を呼ばないため走行には影響しない。
  // 「通常ラジコン」ではここで0を返す。
  if (dip_sensor_off) return 0;

  const uint8_t pf = PINF;
  uint16_t m = 0;

  if ((pf & (1 << OS1)) == 0) m |= SM_OS1;   // 左90°
  if ((pf & (1 << OS5)) == 0) m |= SM_OS5;   // 正面
  if ((pf & (1 << OS8)) == 0) m |= SM_OS8;   // 右90°

  return m;
}

// 敵種別プロファイルのフィルタを通した値を sensor_mask に入れる。
// 捕捉・追撃・固定モーション・探索など、sensor_update() を使う全処理に効く。
static inline void sensor_update(void) {
  const EnemyProfile *p = enemy_prof();
  const uint16_t raw = sensor_mask_read_fast() & p->enable_mask;

  // 少しでも反応があれば、その時の中心角度と時刻を覚えておく(探索の初期方向用)。
  if (raw & SM_ENEMY) {
    uint32_t t = millis();
    last_center_seen_ms = t ? t : 1;
    last_center_deg = enemy_center_deg(raw & SM_ENEMY, 0, 0);
  }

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

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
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
   OS5 = 正面。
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
// 各_ms()末尾にはbrakeを入れていない。向きが変わる所の電流ピークは motorA_set()/motorB_set() が抑える。
static inline void search(void){
  // [修正] 探索開始時に前回の敵ラッチを消す。見失い後は必ず探索から再開する。
  motion_enemy_latch_clear();

  // [追加] 直前に少しでも見えていた方向があれば、まずそちらへ向いてから探す。
  // center_lock()と同じ「反応しているセンサ全部の角度を平均する」考え方を、
  // 探索の最初の一振りにも使う。何もなければ今まで通りの固定パターンへ。
  if (last_center_seen_ms != 0 &&
      (uint32_t)(millis() - last_center_seen_ms) <= SEARCH_RECALL_MS &&
      abs_deg(last_center_deg) >= SEARCH_RECALL_DEG) {
    // 真横(90°)だけで見えていたら90°、正面+真横(45°)なら45°向く
    const uint8_t t = (abs_deg(last_center_deg) >= 68) ? TURN90 : TURN45;
    if (last_center_deg < 0) pivot_left(t); else pivot_right(t);
    last_center_seen_ms = 0;   // 1回向いたら使い切る(その場に留まり続けないため)
    if (motion_should_abort() || enemy_detected_raw()) return;
  }

  // 各ステップ後: 途中で敵に反応した(latch=1)か、今敵が見えていれば
  // 探索を打ち切って auto_mode() へ戻し、次ループで捕捉/追撃させる。
  forward(8);
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_left(25);
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_right(50);
  if (motion_should_abort() || enemy_detected_raw()) return;

  pivot_left(25);
  if (motion_should_abort() || enemy_detected_raw()) return;

  forward(8);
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
static inline void auto_phase_begin(void) {
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    sf_on_cnt[i] = 0;
    sf_off_cnt[i] = 0;
  }
  sf_out = 0;
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) st_score[i] = 0;
  st_out = 0;
  last_center_deg = 0;
  last_center_seen_ms = 0;
  blade3_final_until = 0;
}

// 通常型: 真横(90°)ならその側へ回して正面(OS5)へ入れ、正面捕捉後に押す。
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

    capture_front(m);
    return;
  }

  search();
}

// 三枚刃型: 中心ロック方式。
//   1. 正面(OS5)が見えていれば本体は正面。真横の反応は広がった刃とみなして曲げない
//   2. 真横だけなら、その側へ正面に入るまで機体を振る(center_lock)
//   3. ロックしたら押す。正面帯に居続けたらコの字で回り込む(blade3_forward_interception)
//   kunoji_*/konoji_* は Retry とコの字回り込みで引き続き使う。
void auto_mode_blade3(void) {
  if (auto_common_guard()) return;

  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;

  if (m) {
    motion_enemy_latch = 0;
    if (center_lock()) {
      blade3_attack_after_lock();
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

// 旗型: 「旗マシン対策」の節の ft_loop() で動く。
void auto_mode_flag(void) {
  if (auto_common_guard()) return;

  if (flag_v2_active()) {
    // 向き直り(FS_FACE)の時にセンサ(1・5・8)のどれにも反応がない = 見失った
    // → 他の敵種別と同じ探索 search() に入る。どれかが反応した時点で打ち切り、
    //   次のループから ft_loop() が向き直り/押しを行う。
    // ただし迎え撃つ（ftHold, NORISK用）の時は探索せず、ft_loop() の FS_FACE がその場で回って探す。
    if (ftSt == FS_FACE && !ftHold && ft_readOpp() == 0) {
      ft_search_active = 1;
      search();
      ft_search_active = 0;
      motion_enemy_latch_clear();
      ftLastAny = millis();
      return;
    }
    ft_loop();
    return;
  }

  search();   // (ラジコン系では auto に来ないので、ここには来ない)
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

/* ---- 鏡面型の探索: 迎え撃つ ----
   黒くて速い相手が前提。追いかけると不利になる:
     ・黒いので反応は角や縁に当たった一瞬だけ。その一瞬から向き直る間に相手は移動している
     ・動き回ると横や背中をさらす。センサは前方180°しかないので、そこから当てられると見えない
   そこで動き回らず、相手の方を向いて待つ。速い相手は向こうから来るので、
   近づくほど黒い面でも反応しやすくなり、こちらは正面で受けられる。
     1. 直前に少しでも見えた方向(平均角度の記憶, 0.4秒以内・15°以上)があれば、まずそちらへ向く(真横なら90°、正面+真横なら45°)。
     2. 前の白線から戻った直後は、端から離れるように TURN180 で向きを変える。
     3. その場でゆっくり左右に振りながら、止まって見るのを繰り返す(前には出ない)。
     4. 何度振っても見つからない時だけ、TURN180 で後ろを確認する
        (センサは前方180°しかないため)。
   どの動作中も stealth_sense_1ms() で読み、反応したら stealth_capture() へ入る。
   ※数値は仮。実機で調整する。
*/
#define GUARD_LINE_RECENT_MS 300U   // 白線から戻ってこの時間以内なら、端から離れる向きに変える
#define GUARD_SWEEP_SPD     140U   // 左右に振る速度(ゆっくり。見落としを減らす)
#define GUARD_SWEEP_MS       70U   // 片側に振る時間
#define GUARD_WATCH_MS       60U   // 振った後、止まって見る時間
#define GUARD_TURN_AFTER      6U   // この回数振って見つからなければ後ろを確認する

static uint8_t guard_left = 0;     // 次に左へ振るか
static uint8_t guard_sweeps = 0;   // 何も見つからずに振った回数

// その場で指定の速度・時間だけ振る(ピボット)。固定モーションと同じく1msごとにセンサを見る。
static inline void guard_pivot(uint8_t to_left, uint16_t ms) {
  if (motion_latch_handle()) return;
  if (to_left) {
    motorA_set(0, GUARD_SWEEP_SPD);
    motorB_set(1, GUARD_SWEEP_SPD);
  } else {
    motorA_set(1, GUARD_SWEEP_SPD);
    motorB_set(0, GUARD_SWEEP_SPD);
  }
  responsive_motion_wait_ms(ms);
}

static inline void stealth_guard_search(void) {
  motion_enemy_latch_clear();

  // 1. 直前に見えた方向へ向く
  if (last_center_seen_ms != 0 &&
      (uint32_t)(millis() - last_center_seen_ms) <= SEARCH_RECALL_MS &&
      abs_deg(last_center_deg) >= SEARCH_RECALL_DEG) {
    const uint8_t to_left = (last_center_deg < 0) ? 1 : 0;
    const uint8_t t = (abs_deg(last_center_deg) >= 68) ? TURN90 : TURN45;   // 真横なら90°
    last_center_seen_ms = 0;   // 1回使ったら消す
    guard_sweeps = 0;
    if (to_left) pivot_left(t); else pivot_right(t);
    return;
  }

  // 2. 白線から戻った直後は、端から離れる向きに変える
  if (front_line_done_ms != 0 &&
      (uint32_t)(millis() - front_line_done_ms) <= GUARD_LINE_RECENT_MS) {
    front_line_done_ms = 0;
    guard_sweeps = 0;
    if (guard_left) pivot_left(TURN180); else pivot_right(TURN180);
    return;
  }

  // 4. 何度振っても見つからない → 後ろを確認する
  if (guard_sweeps >= GUARD_TURN_AFTER) {
    guard_sweeps = 0;
    if (guard_left) pivot_left(TURN180); else pivot_right(TURN180);
    return;
  }

  // 3. その場でゆっくり左右に振り、止まって見る(前には出ない)
  guard_pivot(guard_left, GUARD_SWEEP_MS);
  guard_left ^= 1;
  guard_sweeps++;
  if (motion_should_abort()) return;
  brake(GUARD_WATCH_MS);
}

// 鏡面型(黒/ステルス): 追わずに迎え撃つ。詳細は「黒/ステルス対策」の節。
//   反応あり   → stealth_capture()(正面なら押す / 横なら短く向き直ってから押す)
//   反応なし   → stealth_guard_search()(その場で振りながら待つ)
void auto_mode_mirror(void) {
  if (auto_common_guard()) return;

  const uint16_t m = stealth_sense_1ms();

  if (m) {
    motion_enemy_latch = 0;
    guard_sweeps = 0;
    if (stealth_capture(m)) return;
  }

  stealth_guard_search();
}

// loop()から呼ばれる入口。SWで選んだ enemy_type に応じたautoを使う。
void auto_mode(void) {
  // 押しの中で予約された Retry をここ(一番外側)で実行する。全敵種別共通。
  if (retry_pending) {
    const uint8_t open_left = (retry_pending == 2) ? 1 : 0;
    Retry(open_left);
    return;
  }

  // Rush(9)・U字カーブ(4/8)で三枚刃を選んでいた時、回り込み直後の1回だけここで処理する。
  // 見つからなければ何もせず戻る → 次のループから通常の敵種別ごとのauto(探索/捕捉)。
  if (rush_reacquire_pending) {
    rush_reacquire_pending = 0;
    if (center_lock()) forward_interception();
    return;
  }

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

// 1/5 左右バックの向きと後退時間。仮の値(実機で調整)。
#define SIDE_BACK_TURN_MS  TURN45   // 向く角度(旋回表。10/8セルで自動切替)
#define SIDE_BACK_MS       200U     // 後退の時間。8セル基準(10セルは ftT() で0.8倍)

// 1: 左バック。開始直後に左後方へ下がって相手の突進をかわす。
//   その場で右へ45°向いて(pivot_right)から、まっすぐ back() で下がる → 機体は左後方へ動く。
//   back() なので、正面(OS5)に見えたら後退をやめて捕捉、真横で見えたら後退後に向き直る。
void Left_back(void) {
  pivot_right(SIDE_BACK_TURN_MS);
  if (motion_should_abort()) return;   // 敵・白線・stop なら残りを打ち切る
  back(ftT(SIDE_BACK_MS));
}

// 2/6 左右突撃の向きと前進時間。仮の値(実機で調整)。
#define CHARGE_TURN_MS  TURN45   // 向く角度(旋回表。10/8セルで自動切替)
#define CHARGE_MS       200U     // 前進の時間。8セル基準(10セルは ftT() で0.8倍)

// 2: 左突撃。その場で左へ向いて(pivot_left)から前進し、相手の側面を取りに行く。
void Left_charge(void) {
  pivot_left(CHARGE_TURN_MS);
  if (motion_should_abort()) return;   // 敵・白線・stop なら残りを打ち切る
  forward(ftT(CHARGE_MS));
}

// 3/7 V字カーブの前進時間。8セル基準(10セルは ftT() で0.8倍)。仮の値(実機で調整)。
#define VC_OUT_MS  150U   // 1本目: 斜めへ出る前進
#define VC_IN_MS   200U   // 2本目: 切り返して相手へ向かう前進

// 3: 左V字カーブ。左へ45°向いて前進 → 右へ90°切り返して前進 → auto_mode() へ。
//   各段の間で motion_should_abort() を見て、敵・白線・stop なら残りを打ち切る。
void Left_V_curve(void) {
  pivot_left(TURN45);
  if (motion_should_abort()) return;
  forward(ftT(VC_OUT_MS));
  if (motion_should_abort()) return;
  pivot_right(TURN90);
  if (motion_should_abort()) return;
  forward(ftT(VC_IN_MS));
}

/* ---- U字カーブ(4: Left_U_curve / 8: Right_U_curve) 横から攻める ----
   全機種共通:
     名前の側へ振り出す(UC_OUT_MS) → 反対側へ弧を描いて相手の横へ回り込む(UC_ARC_MS)。
     スタートで向かい合っていても押しに入らない(弧を走り終えるまで敵センサで動きを変えない。白線・stop・PB0は効く)。
   三枚刃・旗だけ、さらに:
     ・スタート時: 本体の中心を割り出し、中心が正面から UC_ALIGN_MIN_DEG より外れていれば、
       まず中心へ向き直ってから振り出す(刃や旗の先ではなく、本体を基準に回り込む)。
         正面(OS5)が見えていれば正面(向き直らない)。見えなければ真横の側(90°)、
         左右の真横が両方なら間(正面)。三枚刃・旗とも同じ。
     ・回り込んだ後: 本体の中心へ補正する。
         三枚刃 = auto_mode() の入口で1回だけ center_lock()(中心へ向く)→ 押す
         旗     = ft_loop() の向き直り(FS_FACE)が ftCenter() で中心へ向く
   通常などの機体は初動だけ(回り込んだら各 auto に任せる)。
   時間は8セル基準。10セルは ftT() で0.8倍。すべて仮の値。
*/
#define UC_OUT_MS         150U   // 振り出す時間
#define UC_OUT_OUTER      255U   // 振り出しの外輪
#define UC_OUT_INNER      128U   // 振り出しの内輪(約50%)
#define UC_ARC_MS         450U   // 反対側へ回り込む弧の時間
#define UC_ARC_OUTER      255U   // 弧の外輪
#define UC_ARC_INNER      115U   // 弧の内輪(約45%。小さいほど小回り)
#define UC_ALIGN_MIN_DEG   15    // スタート時の中心がこれより外れていたら向き直る

// 三枚刃・旗の本体の中心[deg](左-/右+)。見えなければ0を返す。
//   正面(OS5)が見えていれば 0(真横の反応は刃・旗とみなす)。
//   見えなければ真横の側(-90 / +90)。左右両方なら間の 0。
static int8_t uc_start_center = 0;   // スタート時に割り出した中心(確認用)
static inline uint8_t uc_body_center(int8_t *deg) {
  const uint16_t m = sensor_mask_read_fast() & SM_ENEMY;
  if (!m) return 0;
  *deg = (m & SM_FRONT) ? 0 : enemy_center_deg(m, 0, 0);
  return 1;
}

// out = -1: 左へ振り出して右へ回り込む(Left_U_curve) / 1: 右へ振り出して左へ(Right_U_curve)
static inline void u_curve(int8_t out) {
  const uint8_t use_center = (enemy_type == ENEMY_BLADE3 || enemy_type == ENEMY_FLAG) ? 1 : 0;
  motion_enemy_latch_clear();
  motion_blind = 1;   // 向かい合っていても押しに入らない(全機種共通)

  // 三枚刃・旗: スタート時に本体の中心へ向き直る
  uc_start_center = 0;
  if (use_center) {
    int8_t c;
    if (uc_body_center(&c)) {
      uc_start_center = c;
      const uint8_t a = abs_deg(c);
      if (a > UC_ALIGN_MIN_DEG) {
        const uint8_t t = TURN90;   // 中心は真横(90°)だけ(正面は向き直り不要、両側は0°)
        if (c < 0) pivot_left(t); else pivot_right(t);
      }
    }
  }

  // 振り出し → 反対側へ回り込む
  if (!run_abort_check() && !back_active) {
    if (out < 0) arc_ms(UC_OUT_INNER, UC_OUT_OUTER, ftT(UC_OUT_MS));   // 左輪を遅く=左へ
    else         arc_ms(UC_OUT_OUTER, UC_OUT_INNER, ftT(UC_OUT_MS));   // 右輪を遅く=右へ
  }
  if (!run_abort_check() && !back_active) {
    if (out < 0) arc_ms(UC_ARC_OUTER, UC_ARC_INNER, ftT(UC_ARC_MS));   // 右へ曲がりながら回り込む
    else         arc_ms(UC_ARC_INNER, UC_ARC_OUTER, ftT(UC_ARC_MS));   // 左へ曲がりながら回り込む
  }
  motion_blind = 0;
  motion_enemy_latch_clear();
  if (run_abort_check() || back_active) return;

  // 回り込んだ後の補正(三枚刃・旗)
  if (flag_v2_active()) {
    ftLastSide = (int8_t)-out;          // 弧の内側=相手のいる側から探す。中心へは FS_FACE が向く
  } else if (use_center) {
    rush_reacquire_pending = 1;         // auto_mode() の入口で中心を割り出して向き直り、押す
  }
}

// 4: 左U字カーブ。左へ振り出し、右へ弧を描いて相手の横へ。
void Left_U_curve(void) {
  u_curve(-1);
}

// 5: 右バック。Left_back の左右反転(左へ45°向いてから back() → 右後方へ下がる)。
void Right_back(void) {
  pivot_left(SIDE_BACK_TURN_MS);
  if (motion_should_abort()) return;
  back(ftT(SIDE_BACK_MS));
}

// 6: 右突撃。Left_charge の左右反転(pivot_right → 前進)。
void Right_charge(void) {
  pivot_right(CHARGE_TURN_MS);
  if (motion_should_abort()) return;
  forward(ftT(CHARGE_MS));
}

// 7: 右V字カーブ。Left_V_curve の左右反転(右へ45°→前進→左へ90°→前進)。
void Right_V_curve(void) {
  pivot_right(TURN45);
  if (motion_should_abort()) return;
  forward(ftT(VC_OUT_MS));
  if (motion_should_abort()) return;
  pivot_left(TURN90);
  if (motion_should_abort()) return;
  forward(ftT(VC_IN_MS));
}

// 8: 右U字カーブ。Left_U_curve の左右反転。
void Right_U_curve(void) {
  u_curve(1);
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
//        左90°(OS1)に見える → 右から回る
//        右90°(OS8)に見える → 左から回る
//        正面(OS5)だけ・左右両方・何も見えない → RUSH_DIR_DEFAULT_LEFT の側
//   角度は固定旋回表(TURN*)のピボット、距離は前進の時間で決める(左から回る場合。右からは左右反転):
//   1. 外へ向く    pivot_left(RUSH_OUT_TURN = TURN45)          … 敵センサを見ない
//   2. 外へ出る    forward(RUSH_OUT_MS)                        … 敵センサを見ない
//   3. 平行に戻す  pivot_right(RUSH_SIDE_TURN = TURN45)         … 敵センサを見ない
//                  (向きはスタート時と同じ。相手の左横を通る線に乗る)
//   4. 横を抜ける  forward(RUSH_PASS_MS)                       … 敵センサを見ない
//      1〜4の間は真横・正面センサが反応しても無視する(motion_blindで全センサ無視)。
//   5. 相手へ向く  pivot_right(RUSH_FACE_TURN = TURN90+TURN45 = 135°)
//                  ここからは敵センサを見る。正面に入ったらすぐ押し、真横なら捕捉へ(回り切る前でも)。
//   6. 初動は終わり → enemy_type に応じた auto へ。
//      通常・高速型・重量型・鏡面型: 各autoの捕捉(探索/追撃)にそのまま任せる。
//      三枚刃: 回り込み直後の1回だけ、中心を割り出し(center_lock: 正面が見えるまで真横の側へ振る)、
//        正面に入ったら真っ直ぐ押す(forward_interception)。三枚刃のコの字判定は、この1回には使わない。
//      旗: ft_loop() の向き直り(FS_FACE)から始める。
//      相手への向き直り・捕捉・押し(正面を捕らえ続ける間は押し続ける)・Retry は auto が行う。
//
//   1〜4は motion_blind で敵センサを見ない。開始時は相手が正面に見えているので、
//   見ていると最初の1msで捕捉に入ってしまい回り込めないため。白線・stop・PB0は効く。
//   ただし反応の有無だけは見ていて、RUSH_LOST_MS(1秒)どのセンサも反応しなければ打ち切って探索へ移る。
//   ※1〜4は 8セルで 12 + 100 + 12 + 200 = 324ms なので、普通は1秒に達する前に走り終わる。
//   ※前進の時間は8セル基準(10セルは ftT() で0.8倍)。旋回は旋回表(8/10セルで自動切替)。
//   ※値はすべて仮。測り方: 診断モード SW6 で Rush を1回だけ動かし、
//     ・1〜3 の後に相手の真横の線に乗っているか → RUSH_OUT_MS / RUSH_OUT_TURN
//     ・4 の後に相手の後ろまで抜けているか     → RUSH_PASS_MS
//     ・5 の後に相手の方を向いているか         → RUSH_FACE_TURN
//     を見て直す。
#define RUSH_DIR_DEFAULT_LEFT   1U    // 判断がつかない時: 1=左から / 0=右から
#define RUSH_SENSE_MS           2U    // 開始直後に読み足す時間(1ms単位)
#define RUSH_SIDE_MARGIN       32U    // 左右の差がこれ以上ある時だけ寄っていると判断
// 角度(旋回表) と 前進の時間(8セル基準)。すべて仮の値。
#define RUSH_OUT_TURN    TURN45             // 1. 外へ向く角度
#define RUSH_OUT_MS      100U               // 2. 外へ出る前進の時間
#define RUSH_SIDE_TURN   TURN45             // 3. 平行に戻す角度(1と同じにするとスタート時の向きに戻る)
#define RUSH_PASS_MS     200U               // 4. 相手の横を抜ける前進の時間
#define RUSH_FACE_TURN   (TURN90 + TURN45)  // 5. 相手へ向き直る角度(135°)

// 相手がどちら側に寄っているかの記録(直近約16msの移動平均。1msごとに更新)
static uint16_t rush_left_score = 0;
static uint16_t rush_right_score = 0;

// READY中(PB0待ち)と Rush 開始直後に1msごとに呼ぶ。センサを読むだけでモーターは動かさない。
static inline void rush_presense_update(void) {
  sensor_update();
  const uint16_t m = sensor_mask & SM_ENEMY;
  const uint8_t l = (m & SM_LEFT) ? 1 : 0;    // 左90°
  const uint8_t r = (m & SM_RIGHT) ? 1 : 0;   // 右90°(正面は真ん中なので数えない)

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

  // 1〜4 外回り: 敵センサでは動作を変えずに走る(見失いだけ監視。対物センサOFFのモードでは監視しない)
  // 各段の後で、白線・stop・PB0・見失いなら残りをやめる。
  motion_blind = 1;
  rush_lost = 0;
  rush_last_seen_ms = millis();
  rush_watch = dip_sensor_off ? 0 : 1;
  uint8_t ok = 1;
  #define RUSH_STEP(call) do { if (ok) { call; if (run_abort_check() || back_active || rush_lost) ok = 0; } } while (0)
  if (go_left) {
    RUSH_STEP(pivot_left(RUSH_OUT_TURN));     // 1. 左へ向く
    RUSH_STEP(forward(ftT(RUSH_OUT_MS)));     // 2. 左前へ出る
    RUSH_STEP(pivot_right(RUSH_SIDE_TURN));   // 3. スタートと同じ向きに戻す
    RUSH_STEP(forward(ftT(RUSH_PASS_MS)));    // 4. 相手の左横を抜ける
  } else {
    RUSH_STEP(pivot_right(RUSH_OUT_TURN));    // 1. 右へ向く
    RUSH_STEP(forward(ftT(RUSH_OUT_MS)));     // 2. 右前へ出る
    RUSH_STEP(pivot_left(RUSH_SIDE_TURN));    // 3. スタートと同じ向きに戻す
    RUSH_STEP(forward(ftT(RUSH_PASS_MS)));    // 4. 相手の右横を抜ける
  }
  #undef RUSH_STEP
  motion_blind = 0;
  rush_watch = 0;
  motion_enemy_latch_clear();

  // 5. 相手へ向き直る(ここからは敵センサを見る。正面に入ったら回り切る前でも押しへ)
  if (ok) {
    if (go_left) pivot_right(RUSH_FACE_TURN);   // 左から回った → 相手は右後ろ
    else         pivot_left(RUSH_FACE_TURN);    // 右から回った → 相手は左後ろ
  }
  if (run_abort_check() || back_active) return;

  // 外回り中に1秒見失った → 止めて初動を終える。auto は敵が見えていなければ探索から始まる。
  if (rush_lost) {
    rush_lost = 0;
    motion_enemy_latch_clear();
    brake();
    return;
  }

  // 6. 回り込んで向き直った → 初動終わり。
  // 三枚刃は、回り込み直後の1回だけ「中心を割り出し真っ直ぐ押す」を
  // auto_mode()の入口で行わせる(三枚刃のコの字判定は最初は行わない)。
  // それ以外の敵種別は、通常どおり各auto(探索/捕捉)に任せる。
  // 旗は ft_enterFight() が向き直りから始めるので予約しない。
  if (flag_v2_active()) {
    ftLastSide = go_left ? 1 : -1;   // 向き直った側=相手のいる側から探す
  } else if (enemy_type == ENEMY_BLADE3) {
    rush_reacquire_pending = 1;
  }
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
// selected_action / selected_first_action_func の宣言は先頭の「先に参照するグローバル変数」の節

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

    // 押している間は、そのSWのLEDを点灯して反応を見せる。
    // 0.7秒押し続けると確定(LEDは点灯のまま・7セグに「0」)。途中で離すと消える。
    uint8_t pressing = 0xFF;
    for (uint8_t i = 0; i < 6; i++) {
      if (prev_pressed[i] && !long_handled[i]) { pressing = i; break; }
    }
    if (pressing < 6) mode_led_show_solid(pressing);
    else              mode_led_all_off();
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

/* ===================== テストモード =====================
   DIPでセンサーテストモード / diagnostics mode を選んで起動した時の処理(割り当ては「DIP switch」の節)。
   センサーテストモードはモーターを絶対に回さない。diagnostics mode は yoiboshi → PB0 の1回だけ回す。
     - 起動時から「stop を受信したのと同じ状態」(stop_requested=1, safety_ok=0)にしておく。
       motor_drive_allowed() が0になるので、モーター指令は全部無視される。
     - 状態も SYS_RUN に進まないので、白線ISRのバックも動かない。
     - yoiboshi/stop を受信しても安全系の状態は変えない(受信音だけ鳴る)。

   センサーテストモード:
     対物センサは基板上のLEDで確認する。
     白線は反応したセンサの位置を7セグの縦棒で表示する(7セグの上=ロボットの前 として):
           ___
          |   |      左前 = f(左上の縦棒)   右前 = b(右上の縦棒)
           ---       ← 中央の横棒 g はテストモード中の目印(常時点灯)
          |   |      左後ろ = e(左下の縦棒) 右後ろ = c(右下の縦棒)
           ---
     一瞬の反応も見えるように、反応が消えても TEST_LINE_HOLD_MS は点灯を残す。
     タクトスイッチは、押している間だけそのSWの横のLED(LED1〜6)が点く(スイッチ入力の確認用)。
     ※7セグの取付向きが違う場合は SEG_LINE_* の割り当てを入れ替える。

   diagnostics mode: 下の「diagnostics mode」の節を参照。
*/
// 7セグの各セグメント(patterns[] と同じ並び: bit0=a ... bit6=g)
#define SEG_A 0x01  // 上の横棒
#define SEG_B 0x02  // 右上の縦棒
#define SEG_C 0x04  // 右下の縦棒
#define SEG_D 0x08  // 下の横棒
#define SEG_E 0x10  // 左下の縦棒
#define SEG_F 0x20  // 左上の縦棒
#define SEG_G 0x40  // 中央の横棒

#define SEG_LINE_FR   SEG_B   // 右前  FRS(PD2)
#define SEG_LINE_FL   SEG_F   // 左前  FLS(PD3)
#define SEG_TEST_MARK SEG_G   // センサーテストモードの目印
#define SEG_MS_MARK   (SEG_A | SEG_D)  // diagnostics modeの目印

#define TEST_LINE_HOLD_MS 100U

static inline void sensor_test_task(void) {
  static uint32_t seen_ms[2] = {0, 0};   // 最後に反応した時刻 (右前,左前)
  static const uint8_t seg_of[2] = { SEG_LINE_FR, SEG_LINE_FL };
  static uint8_t last_seg = 0xFF;

  const uint32_t now = millis();
  const uint8_t on[2] = {
    front_line_active(FRS_BIT),   // 右前
    front_line_active(FLS_BIT)    // 左前
  };

  uint8_t seg = SEG_TEST_MARK;
  for (uint8_t i = 0; i < 2; i++) {
    if (on[i]) seen_ms[i] = now ? now : 1;
    if (seen_ms[i] != 0 && (uint32_t)(now - seen_ms[i]) < TEST_LINE_HOLD_MS) seg |= seg_of[i];
  }

  if (seg != last_seg) {          // 変わった時だけ書く
    shiftOut595(seg);
    last_seg = seg;
  }

  // タクトスイッチ: 押している間だけ、そのSWの横のLED(LED1〜6)を点ける(長押し判定なし・そのままの読み取り)。
  // 押しても点かないSWは、スイッチ/配線/はんだの問題(LED自体は起動時の順次点灯で確認できる)。
  for (uint8_t i = 0; i < 6; i++) mode_led_set(i, switch_pressed_index(i));

  delay_ms(1);
}

/* ===================== diagnostics mode =====================
   試合で使う固定動作を1つずつ試して、msの値を決めるためのモード。
   通常のタクト操作(敵種別/初動の選択)は使わない。

   1. SWを1回押して動作を選ぶ(7セグにSWの番号 1〜6 を表示し、そのSWのLEDを点灯。未選択の時は上下の横棒・LED消灯)
        SW1: 右へ両輪旋回 TURN15(15°)を1回だけ → 停止
        SW2: 左へ両輪旋回 TURN15(15°)を1回だけ → 停止
        SW3: 前進 2ms だけ → 停止
        SW4: 白線テスト。ゆっくり前進(DIAG_LINE_SPD)し、前の白線センサー(FRS/FLS)が反応したら即停止。
             結果を7セグに出す(次にSWを押すまで残す。7セグの上=ロボットの前):
               左前(FLS)で検知 = 上の横棒 + 左上の縦棒
               右前(FRS)で検知 = 上の横棒 + 右上の縦棒
               両方同時       = 上の横棒 + 左右上の縦棒
               DIAG_LINE_MAX_MS(3秒)見つからない = 中央の横棒だけ(止まる)
             試合の白線処理(全速バック+振り返り)はしない。止まるだけ。PB2(白線の論理反転)は効く。
        SW5: くの字 kunoji_right() を1回 → 停止
        SW6: Rush() を1回 → 停止
        同じSWを何度押しても選択は変わらない。
   2. 通常の試合と同じ流れで動かす(ロック解除は yoiboshi、開始は PB0。これ以外では絶対に動かない)
        yoiboshi 受信 → PB0(スタートモジュール)待ち(RGB赤高速点滅。この間は選び直せない)
        → PB0 が LOW→HIGH になったら、選んだ動作を1回だけ行う(RGB青)
   3. 終わったら必ず停止して「stop受信と同じ状態」に戻る(RGB消灯)。
        もう一度 yoiboshi → PB0 で同じ動作をする。
   4. stop 受信、または動作中(1秒の停止中も含む)に PB0 が LOW → その場でモーターロックして残りは行わない。

   試合と同じ関数・同じ速度・同じmsで動く。旋回の時間は固定旋回表(TURN15)の値なので、
   測って角度が合わなければ表のmsを直す。
   対物センサには反応しない(途中で捕捉に入らない)。そのため Rush は常に RUSH_DIR_DEFAULT_LEFT の側から回る。
   白線は SW4 の白線テストの時だけ見る。SW1〜3・SW5・SW6 は白線を見ないので、土俵や机から落ちない広い場所で試すこと。
*/
#define DIAG_LINE_SPD      120U   // SW4: 白線テストの前進速度(ゆっくり。止まった時のはみ出しを小さく)
#define DIAG_LINE_MAX_MS  3000U   // SW4: この時間白線が見つからなければ止める

static uint8_t diag_sel = 0;        // 選んだ動作 = SWの番号(1〜6)。0=未選択
static uint8_t diag_line_seg = 0;   // SW4 の結果の7セグ表示(0=まだ結果なし)

// 選んだ動作を 7セグ(SWの番号) と そのSWのLED(LED1〜6)で表示する。未選択なら全LED消灯。
// SW4 の白線テストの結果があれば、番号の代わりに結果を出す。
static inline void ms_show_selection(void) {
  if (diag_sel == 0) {
    shiftOut595(SEG_MS_MARK);
    mode_led_all_off();
  } else {
    if (diag_sel == 4 && diag_line_seg) shiftOut595(diag_line_seg);
    else                                showDigit(diag_sel);
    mode_led_show_solid((uint8_t)(diag_sel - 1));
  }
}

/* ---- SW1〜SW6 の単押し ---- */
static inline void ms_switch_task(void) {
  static uint8_t raw_prev[6] = { 0, 0, 0, 0, 0, 0 };
  static uint8_t stable[6]   = { 0, 0, 0, 0, 0, 0 };
  static uint32_t change_ms[6] = { 0, 0, 0, 0, 0, 0 };
  const uint32_t now = millis();

  for (uint8_t k = 0; k < 6; k++) {
    const uint8_t raw = switch_pressed_index(k);
    if (raw != raw_prev[k]) { raw_prev[k] = raw; change_ms[k] = now; }
    if (raw == stable[k] || (uint32_t)(now - change_ms[k]) < SW_DEBOUNCE_MS) continue;
    stable[k] = raw;
    if (!raw) continue;                    // 押した瞬間だけ

    diag_sel = (uint8_t)(k + 1);
    diag_line_seg = 0;                     // 押し直したら前の白線テストの結果は消す
    ms_show_selection();
  }
}

// stop を受信していたら1を返してフラグを消す
static inline uint8_t ms_stop_seen(void) {
  uint8_t f;
  const uint8_t sreg = SREG;
  cli();
  f = ms_stop_flag;
  ms_stop_flag = 0;
  SREG = sreg;
  return f;
}

/* ---- yoiboshi → PB0 で1回動作 ---- */
// SW1/SW2: TURN15 を1回だけ両輪旋回して止める。
static inline void diag_turn_once(uint8_t to_right) {
  if (to_right) pivot_right(TURN15);
  else          pivot_left(TURN15);
  brake();
}

// SW4: 白線テスト。ゆっくり前進して、前の白線センサーが反応したら即停止し、結果を diag_line_seg に残す。
// 1msごとに見る。stop / PB0 LOW でもその場で止まる(結果は残さない)。
static inline void diag_line_test(void) {
  diag_line_seg = 0;
  motorA_set(1, DIAG_LINE_SPD);
  motorB_set(1, DIAG_LINE_SPD);

  for (uint16_t t = 0; t < DIAG_LINE_MAX_MS; t++) {
    const uint8_t r = front_line_active(FRS_BIT);   // 右前
    const uint8_t l = front_line_active(FLS_BIT);   // 左前
    if (r || l) {
      force_motor_stop_raw();                       // 検知したら即停止
      diag_line_seg = (uint8_t)(SEG_A | (l ? SEG_LINE_FL : 0) | (r ? SEG_LINE_FR : 0));
      return;
    }
    if (run_abort_check()) return;
    delay_ms(1);
  }

  force_motor_stop_raw();
  diag_line_seg = SEG_G;                            // 見つからなかった
}

static inline void ms_run_motion(void) {
  led_set_state(LED_BLUE);
  led_task();

  // 通常どおり yoiboshi で安全解除。動作中だけモーターを回せる。
  uint8_t sreg = SREG;
  cli();
  safety_ok = true;
  stop_requested = false;
  ms_stop_flag = 0;
  ms_motion_active = 1;
  SREG = sreg;

  motion_enemy_latch_clear();
  switch (diag_sel) {
    case 1: diag_turn_once(1);     break;
    case 2: diag_turn_once(0);     break;
    case 3: forward(2);            break;
    case 4: diag_line_test();      break;
    case 5: kunoji_right();        break;
    case 6: Rush();                break;
    default: break;
  }

  // どの動作も、途中で打ち切られた時も、必ずここを通って止まる(モーターロック)。
  // 再び「stop受信と同じ状態」に戻す。
  sreg = SREG;
  cli();
  force_motor_stop_raw();
  ms_motion_active = 0;
  stop_requested = true;
  safety_ok = false;
  ms_go_request = 0;
  SREG = sreg;

  // 試した関数が残した予約などを消す
  motion_enemy_latch_clear();
  motion_blind = 0;
  rush_watch = 0;
  rush_lost = 0;
  retry_pending = 0;
  rush_reacquire_pending = 0;

  led_set_state(LED_OFF);
  ms_show_selection();
}

static inline void ms_test_task(void) {
  static uint8_t started = 0;
  static uint8_t waiting_pb0 = 0;   // yoiboshi受信後、PB0待ち
  static uint8_t pb0_armed = 0;     // PB0がLOWになったのを見た(LOW→HIGHで開始)

  if (!started) {
    ms_show_selection();
    led_set_state(LED_OFF);
    started = 1;
  }

  // yoiboshi 受信 → PB0待ちへ(動作を選んでいなければ何もしない)
  if (ms_go_request) {
    ms_go_request = 0;
    if (diag_sel != 0 && !waiting_pb0) {
      (void)ms_stop_seen();   // 待つ前に受けていた古い stop は捨てる
      waiting_pb0 = 1;
      pb0_armed = 0;
      led_set_state(LED_RED_BLINK_FAST);
    }
  }

  if (waiting_pb0) {
    // stop 受信で PB0待ちを取り消す
    if (ms_stop_seen()) {
      waiting_pb0 = 0;
      led_set_state(LED_OFF);
    } else {
      // 通常の試合と同じ: PB0 が一度 LOW になってから HIGH になったら開始
      if (!read_start_pb0()) pb0_armed = 1;
      if (pb0_armed && read_start_pb0()) {
        waiting_pb0 = 0;
        ms_run_motion();
      }
    }
  } else {
    ms_switch_task();        // PB0待ちの間は動作を変えられない(通常の試合と同じ)
  }

  led_task();
  delay_ms(1);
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

  if (test_mode == TEST_SENSOR) {
    // センサーテストモード: stop受信と同じ状態から始める(モーター指令は全部無視される)。
    // 白線は7セグの縦棒で表示。
    stop_requested = true;
    safety_ok = false;
    sys_state = SYS_TEST_SENSOR;
    shiftOut595(SEG_TEST_MARK);
  } else if (test_mode == TEST_MS) {
    // diagnostics mode: stop受信と同じ状態から始める(yoiboshi → PB0 で1回動作)
    stop_requested = true;
    safety_ok = false;
    sys_state = SYS_TEST_MS;
    shiftOut595(SEG_MS_MARK);
  } else if (radio_mode) {
    // ラジコン系モード。PE6/PE7はRC受信機CH_A(左)/CH_B(右)。
    // タクト選択を飛ばしてSafety待ちへ。
    // 「自ラジ」は現段階は自動介入未実装なのでRC操作のみ。
    // 「通常ラジコン」はRC操作のみ、対物センサOFF。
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

  // テストモードはここで完結させる(stop処理や選択・走行には一切進まない)
  if (sys_state == SYS_TEST_SENSOR) {
    sensor_test_task();
    return;
  }
  if (sys_state == SYS_TEST_MS) {
    ms_test_task();
    return;
  }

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
    ft_line_evt = 1;       // 旗(ft_loop)用: 復帰後に仕切り直す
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
      // 旗だけは戦略番号ごとの専用の初動(ft_begin)を使う
      if (flag_v2_active()) flag_run_opening();
      else                  selected_first_action_func();
      run_first_done = 1;
      // ここから enemy_type に応じた auto(敵種別の補正あり)
      auto_phase_begin();
    }

    auto_mode();
    if (!flag_v2_active()) delay_ms(1);   // 旗の ft_loop() は2ms刻みを自分で数えるので待たない
  }
}