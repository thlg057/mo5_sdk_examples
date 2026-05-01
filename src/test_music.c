/**
 * @file test_music.c
 * @brief Démo mo5_music_swi : drapeau français et La Marseillaise.
 *
 * Affiche le drapeau tricolore et joue La Marseillaise.
 * La mélodie est bloquante — appuyer sur X après la fin.
 *
 * ESPACE : jouer la mélodie.
 * X      : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_music.h"
#include "demo_common.h"
#include "mo5_music_swi.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

/* -------------------------------------------------------------------------
 * Drapeau : 3 bandes verticales — 13 + 14 + 13 = 40 octets
 * ---------------------------------------------------------------------- */

#define FLAG_BLUE_X      0
#define FLAG_BLUE_W     13
#define FLAG_WHITE_X    13
#define FLAG_WHITE_W    14
#define FLAG_RED_X      27
#define FLAG_RED_W      13

static void draw_flag(void)
{
    mo5_fill_rect(FLAG_BLUE_X,  0, FLAG_BLUE_W,  SCREEN_HEIGHT, COLOR(C_BLUE,  C_BLACK));
    mo5_fill_rect(FLAG_WHITE_X, 0, FLAG_WHITE_W, SCREEN_HEIGHT, COLOR(C_WHITE, C_BLACK));
    mo5_fill_rect(FLAG_RED_X,   0, FLAG_RED_W,   SCREEN_HEIGHT, COLOR(C_RED,   C_BLACK));
}

/* -------------------------------------------------------------------------
 * La Marseillaise — tonalité Sol majeur, octave 4
 * Couplet 1 + Refrain
 * ---------------------------------------------------------------------- */

static const MO5_Note marseillaise[] = {

    /* Allons enfants de la Patrie */
    { MO5_NOTE_DO,  MO5_DUR_NOIRE,   MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_DO,  MO5_DUR_NOIRE,   MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_DO,  MO5_DUR_NOIRE,   MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_FA,  MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_FA,  MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_SOL, MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_SOL, MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_SI,  MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_LA,  MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },
    { MO5_NOTE_FA,  MO5_DUR_BLANCHE, MO5_OCT_4, MO5_TIMBRE_NORMAL },

    { 0, 0, 0, 0 }
};

/* -------------------------------------------------------------------------
 * Démo
 * ---------------------------------------------------------------------- */

void demo_music(void)
{
    char key;

    mo5_video_init(COLOR(C_BLACK, C_WHITE));
    draw_flag();

    mo5_font6_puts(14, 90,  "LA MARSEILLAISE", C_BLUE);
    mo5_font6_puts(14, 100, "ESPACE=JOUER", C_BLUE);
    mo5_font6_puts(14, 110, "X=QUITTER", C_BLUE);

    while (1) {
        key = mo5_getchar();
        if (key == 0) continue;
        if (key == DEMO_KEY_QUIT) return;

        if (key == DEMO_KEY_FIRE) {
            mo5_font6_puts(14, 120, "EN COURS...", C_BLACK);
            mo5_swi_play_melody(marseillaise, MO5_TEMPO_ALLEGRO);
            mo5_font6_clear(14, 120, 11);
        }
    }
}
