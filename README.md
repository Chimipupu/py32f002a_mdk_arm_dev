# 1石12円 ARMマイコン PY32F002A 評価F/W開発

1石12円の世界最安級?なARMマイコン PY32F002Aの評価F/W個人開発リポジトリ

<div align="center">
  <img src="/doc/py32f002a_bread_board.png" hight = 200>
</div>

## 逆スペック詐欺

> [!CAUTION]
> ⚠️このF/Wは、PY32F002Aには未搭載のはずの機能の多くが動作している(※)<br>
> ※[PY32F002AF15P6](https://www.py32.org/en/mcu/PY32F002Axx.html)🔗はシリコンがROM 32KB、RAM 4KBの[PY32F030](https://www.py32.org/en/mcu/PY32F030xx.html#introduction)🔗の可能性がある<br>

| 項目 | PUYA公表スペック<br>[PY32F002AF15P6](https://www.py32.org/en/mcu/PY32F002Axx.html)🔗 | 実際のスペック<br>[PY32F002AF15P6](https://www.py32.org/en/mcu/PY32F002Axx.html)🔗|
| ---- | ---- | ---- |
| CPU | ARM Cortex-M0+ | ARM Cortex-M0+ |
| ROM | 20KB | **32KB** |
| RAM | 3KB | **4KB** |
| Clock | @24MHzまで<br>・HSI ... 24MHz<br>・PLL ... (N/A)<br>・LSI ... 32KHz | **@48MHzまで**<br>・HSI ... 24MHz<br> **・PLL ... 2逓倍固定<br>・LSI ... 32.768KHz** |
| GPIO | x18本 | x18本 |
| DMA | なし | **x3本** |
| タイマー | タイマー x3本<br>・16bit高機能タイマー TIM1<br>・16bit汎用タイマー TIM3<br>・低電力タイマー LPTIM | タイマー x6本<br>・ 16bit高機能タイマー TIM1<br>・16bit汎用タイマー TIM3,**TIM14,TIM16,TIM17**<br>・低電力タイマー LPTIM |
| RTC | (N/A) | **x1本** |
| I2C | x1本 | x1本 |
| SPI | x1本 | **x2本** |
| UART | x1本 | **x2本** |
| ADC | 12bit x8本 | **12bit x10本** |
| コンパレータ | x2本 | x2本 |

## 開発環境

- IDE
  - [ARM μVison V5.43.1.0](https://www.mounriver.com/download)🔗
- SDK
  - [PUYA純正のLLドライバ](https://github.com/OpenPuya/PY32F0xx_Firmware)🔗
- コンパイラ
  - ArmClang V6.24
- 最適化
  - 通常 ... `-Oz` (サイズ優先の最適化)
  - デバッグ中 ... `-O0` (最適化なし)

### デバッガ

<div align="center">
  <img width="400" src="/doc/py32f002a_pin_info.png">
</div>

| CMSYS-DAP | PY32F002A|
|---|---|
| SWDIO | SWD (PD2)|
| SWCLK | SWC (PA3)|
| GND | GND |

| CMSYS-DAP | PY32F002A|
|---|---|
| RX | UART TX (PA2)|
| TX | UART RX (PA3)|
| GND | GND |
