/**
 * @file main.c
 * @brief Menu principal du programme de démonstration du SDK MO5.
 *
 * Chaque démo est lancée depuis ce menu.
 * Appuyer sur X dans une démo pour revenir ici.
 * Le programme tourne en boucle infinie (pas de quitter).
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"
#include "demo_common.h"

#include "test_video.h"
#include "test_sprite.h"
#include "test_sprite_bg.h"
#include "test_sprite_form.h"
#include "test_font6.h"
#include "test_audio.h"
#include "test_joystick.h"
#include "test_music.h"
#include "test_actor_dr.h"

/* =========================================================================
 * MENU
 * ========================================================================= */

static void draw_menu(void)
{
    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    mo5_font6_puts(8,   0, "SDK MO5 - DEMOS", C_YELLOW);
    mo5_font6_puts(0,  20, "1 - VIDEO     PALETTE 16 COULEURS", C_CYAN);
    mo5_font6_puts(0,  36, "2 - ACTOR DR  DIRTY RECTANGLE",     C_CYAN);
    mo5_font6_puts(0,  52, "3 - SPRITE BG FOND COLORE",         C_CYAN);
    mo5_font6_puts(0,  68, "4 - SPRITE    FORM MONOCHROME",     C_CYAN);
    mo5_font6_puts(0,  84, "5 - FONT6     TEXTE GRAPHIQUE",     C_CYAN);
    mo5_font6_puts(0, 100, "6 - AUDIO     BUZZER ET BEEPS",     C_CYAN);
    mo5_font6_puts(0, 116, "7 - JOYSTICK  PLAYER ET BULLETS",   C_CYAN);
    mo5_font6_puts(0, 132, "8 - MUSIC     LA MARSEILLAISE",     C_CYAN);

    mo5_font6_puts(0, 160, "CHOISIR 1 A 8", C_WHITE);
    mo5_font6_puts(0, 176, "X DANS UNE DEMO = RETOUR MENU", C_GRAY);
}

/* =========================================================================
 * MAIN
 * ========================================================================= */

int main(void)
{
    char key;

    while (1) {
        draw_menu();

        key = 0;
        while (key < '1' || key > '8') {
            key = mo5_getchar();
        }


        if      (key == '1') demo_video();
        else if (key == '2') demo_actor_dr();
        else if (key == '3') demo_sprite_bg();
        else if (key == '4') demo_sprite_form();
        else if (key == '5') demo_font6();
        else if (key == '6') demo_audio();
        else if (key == '7') demo_joystick();
        else if (key == '8') demo_music();
    }

    return 0;
}
