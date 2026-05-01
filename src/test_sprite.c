/**
 * @file test_sprite.c
 * @brief Démo mo5_sprite : player sur fond noir, déplacement clavier.
 *
 * Z/S/Q/D : déplacer le sprite.
 * X       : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_sprite.h"
#include "demo_common.h"
#include "mo5_sprite.h"
#include "assets/player.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

static MO5_Sprite spr_player = SPRITE_PLAYER_INIT;

void demo_sprite(void)
{
    static MO5_Actor  actor;
    char          key;
    unsigned char new_x;
    unsigned char new_y;
    unsigned char max_x;
    unsigned char max_y;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    actor.sprite  = &spr_player;
    actor.pos.x   = (SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES) / 2;
    actor.pos.y   = (SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT) / 2;
    actor.old_pos = actor.pos;

    max_x = SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES;
    max_y = SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT - 12; /* réserver footer */

    demo_print_header("DEMO SPRITE - FOND NOIR", C_YELLOW);
    demo_print_footer("Z/S/Q/D=DEPLACER  X=QUITTER", C_CYAN);
    mo5_actor_draw(&actor);

    while (1) {
        mo5_wait_vbl();

        key = mo5_getchar();
        if (key == 0) continue;
        if (key == DEMO_KEY_QUIT) return;

        new_x = actor.pos.x;
        new_y = actor.pos.y;

        if      (key == DEMO_KEY_UP    && new_y >= 8 + 4)          new_y -= 4;
        else if (key == DEMO_KEY_DOWN  && new_y + 4 <= max_y)      new_y += 4;
        else if (key == DEMO_KEY_LEFT  && new_x > 0)               new_x--;
        else if (key == DEMO_KEY_RIGHT && new_x < max_x)           new_x++;

        mo5_actor_move(&actor, new_x, new_y);
    }
}
