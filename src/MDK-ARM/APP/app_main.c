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

static void dbg_cmd_exec(uint8_t *p_buf);
#endif // DEBUG_UART_USE

// -----------------------------------------------------------

#ifdef DEBUG_UART_USE
static void cmd_help(uint8_t *p_arg)
{
    uint8_t i;

    DBG_PRINTF("PY32F002A Develop F/W Ver 0.1_2026/12/11\r\n");
    DBG_PRINTF("Chimipupu(https://github.com/Chimipupu)\r\n");
    DBG_PRINTF("Copyright (c) 2026 Chimipupu All Rights Reserved.\r\n");
    DBG_PRINTF("Clock: %d MHz\r\n", SystemCoreClock / 1000000);
    DBG_PRINTF("Flash: 32KB, SRAM: 4KB\r\n");

    DBG_PRINTF("Cmd(%d): ", g_dbg_cmd_tbl_size);

    for(i = 0; i < g_dbg_cmd_tbl_size; i++)
    {
        DBG_PRINTF("%s ", g_dbg_cmd_tbl[i].p_cmd_str);
    }

    DBG_PRINTF("\r\n", i, g_dbg_cmd_tbl[i].p_cmd_str);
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
    dbg_test();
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
            DBG_PRINTF("[DEBUG] cmd: %s\r\n", p_cmd);
            DBG_PRINTF("[DEBUG] arg: %s\r\n", p_arg ? p_arg : "None");

            // コマンド実行
            if(p_arg == NULL) {
                g_dbg_cmd_tbl[i].p_callback(NULL);
            } else {
                g_dbg_cmd_tbl[i].p_callback((uint8_t *)p_arg);
            }
            DBG_PRINTF("\n> ");
            return;
        }
    }

    DBG_PRINTF("?\r\n");
    DBG_PRINTF("> ");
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
#ifdef DEBUG_UART_USE
    static uint8_t s_cmd_work_buf[UART_BUF_SIZE];
    bool is_cmd_ready;

    is_cmd_ready = false;
    if (g_uart_rx_done_flg != false) {
        NVIC_DisableIRQ(USART1_IRQn);
        memcpy(s_cmd_work_buf, (const void *)g_uart_rx_buf, UART_BUF_SIZE);
        memset((void *)g_uart_rx_buf, 0x00, UART_BUF_SIZE);
        g_idx_uart_rx_buf = 0U;
        g_uart_rx_done_flg = false;
        is_cmd_ready = true;
        NVIC_EnableIRQ(USART1_IRQn);
    }

    if (is_cmd_ready != false) {
        dbg_cmd_exec(&s_cmd_work_buf[0]);
    }
#endif // DEBUG_UART_USE

    // ステートマシーン メイン
    sm_main();
}
// -----------------------------------------------------------