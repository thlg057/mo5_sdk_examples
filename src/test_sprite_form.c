/**
 * @file test_sprite_form.c
 * @brief Démo mo5_sprite_form : player monochrome, déplacement clavier.
 *
 * Z/S/Q/D : déplacer le sprite.
 * X       : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_sprite_form.h"
#include "demo_common.h"
#include "mo5_sprite_form.h"
#include "assets/player.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

#define MOVE_STEP 4

static MO5_Sprite spr_player = SPRITE_PLAYER_INIT;

void demo_sprite_form(void)
{
    static MO5_Actor  actor;
    char          key;
    unsigned char new_x;
    unsigned char new_y;
    unsigned char max_x;
    unsigned char max_y;

    mo5_video_init(COLOR(C_BLACK, C_WHITE));

    actor.sprite  = &spr_player;
    actor.pos.x   = (SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES) / 2;
    actor.pos.y   = (SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT) / 2;
    actor.old_pos = actor.pos;

    max_x = SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES;
    max_y = SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT - 12;

    demo_print_header("DEMO SPRITE FORM - MONOCHROME", C_YELLOW);
    demo_print_footer("ZSDQ=DEPLACER  X=QUITTER", C_YELLOW);
    mo5_actor_draw_form(&actor);

    while (1) {
        mo5_wait_vbl();

        key = mo5_getchar();
        if (key == DEMO_KEY_QUIT) return;
        if (key == 0) continue;

        new_x = actor.pos.x;
        new_y = actor.pos.y;

        if      (key == DEMO_KEY_UP    && new_y >= MOVE_STEP + 8) new_y -= MOVE_STEP;
        else if (key == DEMO_KEY_DOWN  && new_y + MOVE_STEP <= max_y) new_y += MOVE_STEP;
        else if (key == DEMO_KEY_LEFT  && new_x > 0)               new_x--;
        else if (key == DEMO_KEY_RIGHT && new_x < max_x)           new_x++;

        mo5_actor_move_form(&actor, new_x, new_y);
    }
}
