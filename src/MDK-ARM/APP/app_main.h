/**
 * @file app_main.h
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief アプリメインのヘッダ
 * @version 0.1
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Chimipupu All Rights Reserved.
 */
#ifndef APP_MAIN_H
#define APP_MAIN_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

// -----------------------------------------------------------
// [コンパイルスイッチ]
// NOTE: UARTでのprintf()用　※ただこれはROMを7KBも食う大食い
// #define DEBUG_UART_USE
// -----------------------------------------------------------
void app_main_init(void);
void app_main(void);

#endif // APP_MAIN_H