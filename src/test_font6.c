/**
 * @file test_font6.c
 * @brief Démo mo5_font6 : affichage texte, couleurs, positions.
 *
 * Affiche un texte sur toutes les lignes avec toutes les couleurs.
 * A : couleur suivante.
 * W : couleur précédente.
 * C : effacer et redessiner.
 * X : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_font6.h"
#include "demo_common.h"
#include "mo5_font6.h"
#include "mo5_video.h"
#include "mo5_defs.h"

/* Textes d'exemple sur plusieurs lignes */
static const char *lines[] = {
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789 !.:=-_*/\\",
    "MO5 SDK - FONT6 8X6 PIXELS",
    "VITESSE   LISIBILITE   STYLE",
    "SCORE 000000   VIES 3",
    "GAME OVER - PRESS FIRE",
    "NIVEAU 01   TEMPS 99",
    "CHAMPION DU MONDE !",
    "THOMSON MO5 - 1984",
    "CMOC C89 - 6809 1MHZ"
};
#define LINE_COUNT 10

void demo_font6(void)
{
    unsigned char color;
    unsigned char i;
    unsigned char ty;
    char          key;
    unsigned char redraw;

    color  = C_WHITE;
    redraw = 1;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    while (1) {

        if (redraw) {
            mo5_clear_screen(COLOR(C_BLACK, C_BLACK));
            demo_print_header("DEMO FONT6 - TEXTE GRAPHIQUE", C_YELLOW);

            ty = 12;
            for (i = 0; i < LINE_COUNT; i++) {
                mo5_font6_puts(0, ty, lines[i], (color + i) & 0x0F);
                ty += 16;
            }

            demo_print_footer("A=COULEUR+  W=COULEUR-  C=REDRAW  X=QUIT",
                              C_CYAN);
            redraw = 0;
        }

        key = mo5_getchar();
        if (key == 0) continue;
        if (key == DEMO_KEY_QUIT) return;

        if (key == DEMO_KEY_INC) {
            color = (color + 1) & 0x0F;
            if (color == C_BLACK) color = 1;
            redraw = 1;
        }
        else if (key == DEMO_KEY_DEC) {
            color = (color <= 1) ? 15 : color - 1;
            redraw = 1;
        }
        else if (key == 'C') {
            redraw = 1;
        }
    }
}
