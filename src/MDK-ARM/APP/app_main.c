/**
 * @file app_main.c
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief アプリメイン
 * @version 0.1
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Chimipupu All Rights Reserved.
 */

#include "app_main.h"

// -----------------------------------------------------------
// C Std library
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>

// PUYA SDK
#include "py32f0xx_ll_usart.h"
#include "py32f0xx_it.h"

// My App
#include "main.h"
#include "common.h"
#include "i2c_s_reg.h"
#include "state_machine.h"
#include "debug_test.h"

// -----------------------------------------------------------
extern uint32_t SystemCoreClock;
extern bool g_uart_rx_done_flg;
extern volatile uint8_t g_uart_rx_buf[];
extern volatile uint32_t g_idx_uart_rx_buf;

#ifdef DEBUG_UART_USE
typedef void (*p_cbk)(uint8_t *p_arg);
typedef struct {
    char *p_cmd_str;
    p_cbk p_callback;
} dbg_cmd_t;

static void cmd_help(uint8_t *p_arg);
static void cmd_rst(uint8_t *p_arg);
static void cmd_cls(uint8_t *p_arg);
static void cmd_dbg(uint8_t *p_arg);
static void cmd_reg(uint8_t *p_arg);

const dbg_cmd_t g_dbg_cmd_tbl[] = {
    { "help", cmd_help },
    { "rst",  cmd_rst},
    { "cls",  cmd_cls },
    { "dbg",  cmd_dbg },
    { "reg",  cmd_reg },
};
const uint8_t g_dbg_cmd_tbl_size = sizeof(g_dbg_cmd_tbl) / sizeof(dbg_cmd_t);
const uint8_t g_pw_tbl[] = {0x21, 0x50, 0x57, 0x3F};

static void dbg_cmd_exec(uint8_t *p_buf);
#endif // DEBUG_UART_USE

// -----------------------------------------------------------

#ifdef DEBUG_UART_USE
static void cmd_help(uint8_t *p_arg)
{
    uint8_t i;

    DBG_PRINTF("PY32F002A Develop F/W Ver 0.1\r\n");
    DBG_PRINTF("Chimipupu(https://github.com/Chimipupu)\r\n");
    DBG_PRINTF("Copyright (c) 2025 Chimipupu All Rights Reserved.\r\n");
    DBG_PRINTF("[DEBUG] Clock: %d MHz\r\n", SystemCoreClock / 1000000);
    DBG_PRINTF("[DEBUG] Flash: 16(32) KB, SRAM: 3(4) KB\r\n");
    DBG_PRINTF("Available Commands: %d\r\n", g_dbg_cmd_tbl_size);

    for(i = 0; i < g_dbg_cmd_tbl_size; i++)
    {
        DBG_PRINTF("No.%d: %s\r\n", i, g_dbg_cmd_tbl[i].p_cmd_str);
    }
}

static void cmd_rst(uint8_t *p_arg)
{
    DBG_PRINTF("[DEBUG] System Reset\r\n");
    NVIC_SystemReset();
}

static void cmd_cls(uint8_t *p_arg)
{
    // ANSIエスケープシーケンスで画面クリア
    DBG_PRINTF("\033[2J\033[H");
}

static void cmd_dbg(uint8_t *p_arg)
{
    DBG_PRINTF("[DEBUG] DBG Command\r\n");
    // TODO:
}

static void cmd_reg(uint8_t *p_arg)
{
    DBG_PRINTF("[DEBUG] REG Command\r\n");
    // TODO:
}

static void dbg_cmd_exec(uint8_t *p_buf)
{
    uint8_t i;
    char *p_cmd;
    char *p_arg;

    if (p_buf == NULL || *p_buf == '\0') {
        return;
    }

    p_cmd = (char *)p_buf;
    p_arg = strchr(p_cmd, ' ');

    if (p_arg != NULL) {
        *p_arg = '\0';
        p_arg++;

        while (*p_arg == ' ') {
            p_arg++;
        }
    } else {
        p_arg = NULL;
    }

    // テーブルと照合
    for(i = 0; i < g_dbg_cmd_tbl_size; i++)
    {
        if (strcmp(p_cmd, (char *)g_dbg_cmd_tbl[i].p_cmd_str) == 0)
        {
            // DBG_PRINTF("[DEBUG] cmd: %s\r\n", p_cmd);
            // DBG_PRINTF("[DEBUG] arg: %s\r\n", p_arg ? p_arg : "None");

            // コマンド実行
            if(p_arg == NULL) {
                g_dbg_cmd_tbl[i].p_callback(NULL);
            } else {
                g_dbg_cmd_tbl[i].p_callback((uint8_t *)p_arg);
            }
            DBG_PRINTF("\n> ");
            break;
        }
    }
}
#endif // DEBUG_UART_USE

// -----------------------------------------------------------

/**
 * @brief アプリメイン初期化
 */
void app_main_init(void)
{
    // I2Cスレーブレジスタ初期化
    i2c_s_reg_init();

    // ステートマシーン初期化
    sm_init();

#ifdef DEBUG_TEST
    dbg_test_init();
#endif // DEBUG_TEST
}

/**
 * @brief アプリメイン
 */
void app_main(void)
{
    static bool s_pw_auth_flg = false;

#ifdef DEBUG_TEST
    dbg_test_main();
#endif // DEBUG_TEST

#if 0
    // コマンド処理
    if(g_uart_rx_done_flg == true)
    {
        // password認証チェック
        if(s_pw_auth_flg == false)
        {
            if (strncmp((char *)&g_uart_rx_buf[0], (char *)g_pw_tbl, sizeof(g_pw_tbl)) == 0)
            {
                s_pw_auth_flg = true;
                DBG_PRINTF("[DEBUG] Password Auth Success!\r\n");
                DBG_PRINTF("\n> ");
            }
            else
            {
                memset((uint8_t *)&g_uart_rx_buf[0], 0x00, UART_BUF_SIZE);
                g_idx_uart_rx_buf = 0;
                g_uart_rx_done_flg = false;
                return;
            }
        } else {
            dbg_cmd_exec((uint8_t *)&g_uart_rx_buf[0]);
            memset((uint8_t *)&g_uart_rx_buf[0], 0x00, UART_BUF_SIZE);
            g_idx_uart_rx_buf = 0;
            g_uart_rx_done_flg = false;
        }
    }
#endif // DEBUG_UART_USE

    // ステートマシーン メイン
    sm_main();
}