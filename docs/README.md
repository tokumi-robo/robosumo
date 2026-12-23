# docs（回路図・設計図）

| 場所 | 中身 | 元の場所 |
|---|---|---|
| `circuit/SMMD_control_ver.3.3/` | 制御基板の KiCad プロジェクト（`SMMD_ver.2.0.kicad_pro` / `.kicad_sch` / `.kicad_pcb`、ガーバー、ライブラリ） | `E:\ロボット相撲\ロボット相撲回路\2026回路\SMMD_ control_ver.3.2\`（元の版。E ドライブに 3.3 はないので、ここの 3.3 へ上書きコピーしない） |
| `power_circuit/SMMD_power_ver.3.21/` | バッテリーからの電源分配基板の KiCad プロジェクト（回路図 `SMMD_ver.2.0.kicad_sch`）。リレー式ではなくこちらを使っている。LiPo 入力 → ヒューズ F1/F2 → TDK-Lambda DC-DC（CCG6-48-12SF ×2 で 12V、CCG6-48-5SF で 5V）→ 12V_OUT ×2 / 5V_OUT。中の `SMMD_drive_ver.3.0/` はドライブ基板の旧データ | `E:\ロボット相撲\ロボット相撲回路\2026回路\SMMD_power_ver.3.21\` |
| `drive_circuit/SMMD_drive_ver.3.2/` | ドライブ基板の KiCad プロジェクト（開発用。`SMMD_ver.3.2.kicad_pro` を開く。回路図は `SMMD_ver.3.2.kicad_sch` の1枚だけ（リレー部は削除。信号絶縁は TLP2745、絶縁側の 5V `+5V_PWR` は LiPo から基板上の DC-DC U4（TEC2-4811WI、− は `GNDPWR`）で作る。J20 の6番は未接続）、基板は `SMMD_ver.3.2.kicad_pcb`）。`未使用/` は旧データ | `SMMD_drive_ver.3.0` を改名（2026-12-23） |
| `design/宵星/宵星.step` | 機体（宵星）の3Dモデル（STEP） | `C:\Users\tokun\Desktop\宵星.step` |
| `design/宵星/宵星.~SGD` | 機体設計図（AR_CAD のバックアップ形式） | `E:\ロボット相撲\機体設計図\宵星\` |

- 回路図のコピーには KiCad の自動バックアップ（`*-backups/`）・`fp-info-cache`・ロックファイル（`*.lck`）を入れていない。
- 正本は元の場所。回路や機体を直したら、ここへコピーし直す。

## 回路図とコード（md3_program.ino）のピン照合（2026-12-21）

回路図 `SMMD_ver.2.0.kicad_sch` の U11（シンボルは AT90CAN64-16A。ATmega64 と同じ TQFP-64 のピン配置）から読んだ結果。

| ピン | 回路図のネット | コード | 結果 |
|---|---|---|---|
| PF0 / PF4 / PF7 | A1 / A5 / A8（TLP291 経由） | OS1 左90° / OS5 正面 / OS8 右90° | 一致 |
| PF1-3, PF5-6, PA0, PA1 | A2-4, A6-7, A9, A10 | 読まない（センサー外した） | 一致（配線はある） |
| **PD2** | **FLS**（J20） | **FRS 右前 / INT2** | **左右が逆** |
| **PD3** | **FRS**（J23） | **FLS 左前 / INT3** | **左右が逆** |
| PE2 / PE3 | PHASE_A1 / PWM_A1 | 左 PHASE / PWM（OC3A） | 一致 |
| PE5 / PE4 | PHASE_B1 / PWM_B1 | 右 PHASE / PWM（OC3B） | 一致 |
| PE6 / PE7 | BLS / BRS（後ろ白線コネクタ） | RC CH_A / CH_B（ラジコン時） | 一致（コネクタを流用） |
| PE0 / PE1 | NanoC6（J16 1・2番）と ISP | UART0 RX / TX | 一致 |
| PB0 | module | スタートモジュール | 一致 |
| PB2-PB5 | DIP1-4（SW7 の 4→1 番） | DIP（本体4〜1） | 一致（本体の番号が逆順） |
| PB6 / PB7 / PG3 / PG4 | 74HC595 SER / RCLK / SRCLK / ~SRCLR | 同じ | 一致 |
| PD5, PD7, PG1, PC1, PC3, PC5 | SW1-6（10kΩ） | SW1-6 | 一致 |
| PD4, PD6, PG0, PC0, PC2, PC4 | LED1-6（1kΩ） | LED1-6 | 一致 |
| PA3 / PA4 / PA5 | RLED / GLED / BLED（アノード共通 +5V） | RGB 赤 / 緑 / 青（LOWで点灯） | 一致 |
| PA6 | Buzzer（1kΩ → BZ1） | `buzzerPin = 38`（MegaCore で PA6） | 一致 |

気になる点
- **前の白線センサーの左右**: 回路図は PD2=FLS（左）、PD3=FRS（右）。コードは PD2=右、PD3=左。
  コネクタの印字どおりに挿していると、白線から戻る向きや diagnostics SW4 の表示が左右逆になる。
- ブザー BZ1 は「+」側が GND、「−」側が PA6（1kΩ経由）につながっている。圧電ブザーなら向きは関係ない。
- PB1（SCK）には LED D3 がつながっている（コードでは使わない）。
