/**
 * @file test_sprite_bg.c
 * @brief Démo mo5_sprite_bg : player sur fond coloré, déplacement clavier.
 *
 * Z/S/Q/D : déplacer le sprite.
 * C       : changer la couleur de fond.
 * X       : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_sprite_bg.h"
#include "demo_common.h"
#include "mo5_sprite_bg.h"
#include "assets/player.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

static unsigned char bg_colors[] = {
    C_GRAY, C_GREEN, C_BLACK, C_MAGENTA, C_CYAN
};
#define BG_COUNT 5

static MO5_Sprite spr_player = SPRITE_PLAYER_INIT;

void demo_sprite_bg(void)
{
    static MO5_Actor  actor;
    char          key;
    unsigned char new_x;
    unsigned char new_y;
    unsigned char max_x;
    unsigned char max_y;
    unsigned char bg_idx;
    unsigned char bg;

    bg_idx = 0;
    bg     = bg_colors[bg_idx];

    mo5_video_init(COLOR(bg, bg));

    actor.sprite  = &spr_player;
    actor.pos.x   = (SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES) / 2;
    actor.pos.y   = (SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT) / 2;
    actor.old_pos = actor.pos;

    max_x = SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES;
    max_y = SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT - 12;

    demo_print_header("DEMO SPRITE BG - FOND COLORE", C_YELLOW);
    demo_print_footer("ZSDQ=MOVE  C=COULEUR  X=QUITTER", C_WHITE);
    mo5_actor_draw_bg(&actor);

    while (1) {
        mo5_wait_vbl();

        key = mo5_getchar();
        if (key == DEMO_KEY_QUIT) return;
        if (key == 0) continue;

        new_x = actor.pos.x;
        new_y = actor.pos.y;

        if (key == 'C') {
            bg_idx = (bg_idx + 1) % BG_COUNT;
            bg     = bg_colors[bg_idx];
            mo5_actor_clear_bg(&actor);
            mo5_fill_rect(0, 6, SCREEN_WIDTH_BYTES, SCREEN_HEIGHT - 18,
                          COLOR(bg, bg));
            mo5_actor_draw_bg(&actor);
        }
        else if (key == DEMO_KEY_UP    && new_y >= 8 + 4)         new_y -= 4;
        else if (key == DEMO_KEY_DOWN  && new_y + 4 <= max_y)     new_y += 4;
        else if (key == DEMO_KEY_LEFT  && new_x > 0)              new_x--;
        else if (key == DEMO_KEY_RIGHT && new_x < max_x)          new_x++;

        mo5_actor_move_bg(&actor, new_x, new_y);
    }
}
