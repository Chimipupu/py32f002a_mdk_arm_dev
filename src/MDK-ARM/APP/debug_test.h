/**
 * @file debug_test.h
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief デバッグ関連
 * @version 0.1
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Chimipupu All Rights Reserved.
 */

#ifndef DEBUG_TEST_H
#define DEBUG_TEST_H

#include "common.h"

#if defined(DEBUG_PRINTF_USE)
#define TEST_NG     (-1)
#define TEST_OK     (0)

// -----------------------------------------------------------
// [コンパイルスイッチ]
// NOTE: テスト関連
// #define DEBUG_TEST
// -----------------------------------------------------------
void dbg_test_init(void);
void dbg_test_main(void);
#endif

#endif // DEBUG_TEST_H