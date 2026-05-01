/**
 * @file test_video.c
 * @brief Démo mo5_video : palette 16 couleurs et fill_rect.
 *
 * Affiche les 16 couleurs en rectangles.
 * A/W : changer la couleur de fond global.
 * C   : clear screen.
 * X   : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_video.h"
#include "demo_common.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

/* Noms des 16 couleurs pour l'affichage */
static const char *color_names[] = {
    "BLACK  ", "RED    ", "GREEN  ", "YELLOW ",
    "BLUE   ", "MAGENTA", "CYAN   ", "WHITE  ",
    "GRAY   ", "L.RED  ", "L.GREEN", "L.YELL ",
    "L.BLUE ", "PURPLE ", "L.CYAN ", "ORANGE "
};

void demo_video(void)
{
    unsigned char bg;
    unsigned char i;
    unsigned char col;
    unsigned char row;
    char key;
    unsigned char redraw;

    bg     = C_BLACK;
    redraw = 1;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    while (1) {

        if (redraw) {
            mo5_clear_screen(COLOR(bg, bg));

            /* Afficher 16 rectangles de couleur — 4 colonnes x 4 lignes */
            for (i = 0; i < 16; i++) {
                col = (i & 3) * 10;        /* 4 colonnes : 0,10,20,30 octets */
                row = (i >> 2) * 36 + 12;  /* 4 lignes : démarrage à 12px */
                mo5_fill_rect(col, row, 9, 30, COLOR(i, i));
                mo5_font6_puts(col, row + 30, color_names[i], C_WHITE);
            }

            demo_print_header("DEMO VIDEO - PALETTE 16 COULEURS", C_YELLOW);
            demo_print_footer("A=FOND+ W=FOND- C=CLEAR X=QUITTER", C_CYAN);
            redraw = 0;
        }

        key = mo5_getchar();
        if (key == 0) continue;

        if      (key == DEMO_KEY_QUIT) return;
        else if (key == 'C') {
            redraw = 1;
        }
        else if (key == DEMO_KEY_INC) {
            bg = (bg + 1) & 0x0F;
            redraw = 1;
        }
        else if (key == DEMO_KEY_DEC) {
            bg = (bg == 0) ? 15 : bg - 1;
            redraw = 1;
        }
    }
}
