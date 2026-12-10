/**
 * @file debug_test.c
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief デバッグ関連
 * @version 0.1
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Chimipupu All Rights Reserved.
 */

#include "debug_test.h"

#if defined(DEBUG_PRINTF_USE)
// -----------------------------------------------------------
// C Std library
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

// PUYA SDK
// #include "py32f0xx_ll_dma.h"

// My App
#include "main.h"
#include "common.h"
#include "app_main.h"

// -----------------------------------------------------------
#define LOOPS           10
#define TOTAL_DIGITS    (LOOPS * 4)
#define PI_BUF_SIZE     ((TOTAL_DIGITS * 10) / 3 + 2)

static const int32_t s_width = 80;
static const int32_t s_height = 40;
static const int32_t s_max_iter = 100;
// -----------------------------------------------------------
typedef int8_t (*p_func)(void);

typedef struct {
    char *p_test_name;
    p_func p_test_func;
} dbg_test_t;

static int8_t math_test(void);

const dbg_test_t g_dbg_test_tbl[] = {
    { "Math", math_test },
};
const uint8_t g_dbg_test_tbl_size = sizeof(g_dbg_test_tbl) / sizeof(dbg_test_t);

static void calc_pi_spigot(void);
// -----------------------------------------------------------
/**
 * @brief 円周率の計算(スピゴット・アルゴリズム)
 * @note 整数のみで円周率の各桁を順番に計算
 */
static void calc_pi_spigot(void)
{
    volatile int pi[PI_BUF_SIZE];
    volatile int i, k;
    volatile int b, d;
    volatile int c = 0;

    DBG_PRINTF("PI = ");

    for (i = 0; i < PI_BUF_SIZE; i++)
    {
        pi[i] = 2000;
    }

    for (k = 0; k < LOOPS; k++)
    {
        d = 0;
        i = PI_BUF_SIZE - 1;

        while (i >= 0)
        {
            d += pi[i] * 10000;
            b = 2 * i + 1;
            pi[i] = d % b;
            d /= b;
            if (i > 0) {
                d *= i;
            }
            i--;
        }

        int val = c + d / 10000;
        if (k == 0) {
            DBG_PRINTF("%d.%03d", val / 1000, val % 1000);
        } else {
            DBG_PRINTF("%04d", val);
        }
        c = d % 10000;
    }
    DBG_PRINTF("...\r\n");
}

static bool _is_mandelbrot(double c_re, double c_im, int32_t max_iter)
{
    double z_re;
    double z_im;
    double z_re_sq;
    double z_im_sq;
    int32_t iter;
    bool is_escaped;
    bool is_inside;

    z_re = 0.0;
    z_im = 0.0;
    iter = 0;
    is_escaped = false;

    while ((iter < max_iter) && (!is_escaped)) {
        z_re_sq = z_re * z_re;
        z_im_sq = z_im * z_im;

        if ((z_re_sq + z_im_sq) > 4.0) {
            is_escaped = true;
        } else {
            z_im = (2.0 * z_re * z_im) + c_im;
            z_re = z_re_sq - z_im_sq + c_re;
            iter++;
        }
    }

    is_inside = !is_escaped;
    return is_inside;
}

static void _render_mandelbrot(void)
{
    int32_t x;
    int32_t y;
    double re_min;
    double re_max;
    double im_min;
    double im_max;
    double c_re;
    double c_im;
    bool is_inside;
    char ch;

    re_min = -2.0;
    re_max = 1.0;
    im_min = -1.2;
    im_max = 1.2;

    for (y = 0; y < s_height; y++)
    {
        c_im = im_min + (((double)y / (double)(s_height - 1)) * (im_max - im_min));

        for (x = 0; x < s_width; x++)
        {
            c_re = re_min + (((double)x / (double)(s_width - 1)) * (re_max - re_min));
            is_inside = _is_mandelbrot(c_re, c_im, s_max_iter);

            if (is_inside) {
                ch = '#';
            } else {
                ch = ' ';
            }

            DBG_PRINTF("%c", ch);
        }

        DBG_PRINTF("\n");
    }
}

static int8_t math_test(void)
{
    // 円周率を計算(スピゴット・アルゴリズム)
    // NOTE: LOOPS = 10だと「3.141592653589793238462643383279502884197...」と表示されるはず
    calc_pi_spigot();

    // ASCIIアートでマンデルブロ集合を描画
    _render_mandelbrot();

    return TEST_OK;
}

// -----------------------------------------------------------
// [API]

void dbg_test_init(void)
{
    // TODO
}

void dbg_test(void)
{
#if 1
    calc_pi_spigot();

    // ASCIIアートでマンデルブロ集合を描画
    _render_mandelbrot();
#else
    int8_t ret;
    static uint8_t s_test = 0;

    if (g_dbg_test_tbl[s_test].p_test_name != NULL) {
        ret = g_dbg_test_tbl[s_test].p_test_func();
        s_test = (s_test + 1) % g_dbg_test_tbl_size;
    }
#endif
}
#endif
// -----------------------------------------------------------