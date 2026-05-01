/**
 * @file test_audio.c
 * @brief Démo mo5_audio : buzzer, beeps prédéfinis et beep custom.
 *
 * 1 : beep court (ok).
 * 2 : beep erreur.
 * 3 : beep validation.
 * A : half_period + (son plus grave).
 * W : half_period - (son plus aigu).
 * S : jouer le beep custom.
 * X : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_audio.h"
#include "demo_common.h"
#include "mo5_audio.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

#define PERIOD_MIN   4
#define PERIOD_MAX   200
#define PERIOD_STEP  8

/* Affiche la valeur du half_period courant */
static void draw_period(unsigned char period)
{
    unsigned char buf[4];
    unsigned char p;

    /* Conversion sans division ni modulo — soustraction itérative */
    buf[3] = '\0';

    /* Centaines */
    buf[0] = '0';
    p = period;
    while (p >= 100) { buf[0]++; p -= 100; }

    /* Dizaines */
    buf[1] = '0';
    while (p >= 10)  { buf[1]++; p -= 10;  }

    /* Unités */
    buf[2] = '0' + p;

    mo5_fill_rect(22, 120, 6, 6, COLOR(C_BLACK, C_BLACK));
    mo5_font6_puts(22, 120, (const char*)buf, C_YELLOW);
}

void demo_audio(void)
{
    unsigned char period;
    char          key;

    period = 30;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    demo_print_header("DEMO AUDIO - BUZZER", C_YELLOW);

    mo5_font6_puts(0,  20, "1 = BEEP COURT  (OK)", C_GREEN);
    mo5_font6_puts(0,  40, "2 = BEEP ERREUR", C_RED);
    mo5_font6_puts(0,  60, "3 = BEEP VALIDATION", C_CYAN);
    mo5_font6_puts(0,  90, "CUSTOM BEEP :", C_WHITE);
    mo5_font6_puts(0, 108, "A=GRAVE  W=AIGU", C_WHITE);
    mo5_font6_puts(0, 120, "PERIODE:", C_WHITE);
    mo5_font6_puts(0, 138, "S = JOUER LE SON CUSTOM", C_MAGENTA);

    draw_period(period);

    demo_print_footer("X=QUITTER", C_CYAN);

    while (1) {
        key = mo5_getchar();
        if (key == 0) continue;
        if (key == DEMO_KEY_QUIT) return;

        if (key == '1') {
            mo5_beep_short();
        }
        else if (key == '2') {
            mo5_beep_error();
        }
        else if (key == '3') {
            mo5_beep_ok();
        }
        else if (key == DEMO_KEY_INC) {
            if (period <= PERIOD_MAX - PERIOD_STEP)
                period += PERIOD_STEP;
            draw_period(period);
        }
        else if (key == DEMO_KEY_DEC) {
            if (period >= PERIOD_MIN + PERIOD_STEP)
                period -= PERIOD_STEP;
            draw_period(period);
        }
        else if (key == 'S') {
            mo5_beep(period, 80);
        }
    }
}
