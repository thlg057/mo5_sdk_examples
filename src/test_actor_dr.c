/**
 * @file test_actor_dr.c
 * @brief Démo mo5_actor_dr : dirty rectangle engine, player sur décor.
 *
 * Démontre le dirty rectangle : le décor est préservé sous le sprite.
 * Le player se déplace au clavier, le décor coloré reste intact.
 *
 * Z/S/Q/D : déplacer le player.
 * X       : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_actor_dr.h"
#include "demo_common.h"
#include "mo5_actor_dr.h"
#include "assets/player.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

static void draw_background(void)
{
    unsigned char col;
    unsigned char row;
    unsigned char c;

    for (row = 0; row < 24; row++) {
        for (col = 0; col < 40; col++) {
            c = ((row + col) & 1) ? C_GREEN : C_CYAN;
            mo5_fill_rect(col, 8 + row * 7, 1, 6, COLOR(c, c));
        }
    }
}

static MO5_Sprite spr_player = SPRITE_PLAYER_INIT;

void demo_actor_dr(void)
{
    static MO5_Actor_DR actor;
    char          key;
    unsigned char new_x;
    unsigned char new_y;
    unsigned char max_x;
    unsigned char max_y;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    demo_print_header("DEMO DIRTY RECTANGLE", C_YELLOW);
    draw_background();
    demo_print_footer("ZSDQ=MOVE  X=QUITTER", C_YELLOW);

    max_x = SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES;
    max_y = SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT - 12;

    mo5_actor_dr_init(&actor,
                      &spr_player,
                      (SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES) / 2,
                      (SCREEN_HEIGHT - SPRITE_PLAYER_HEIGHT) / 2);

    while (1) {
        mo5_wait_vbl();

        key = mo5_getchar();

        if (key == DEMO_KEY_QUIT) {
            mo5_actor_dr_restore(&actor);
            return;
        }
        if (key == 0) continue;

        new_x = actor.pos.x;
        new_y = actor.pos.y;

        if      (key == DEMO_KEY_UP    && new_y >= 8 + 4)         new_y -= 4;
        else if (key == DEMO_KEY_DOWN  && new_y + 4 <= max_y)     new_y += 4;
        else if (key == DEMO_KEY_LEFT  && new_x > 0)              new_x--;
        else if (key == DEMO_KEY_RIGHT && new_x < max_x)          new_x++;

        if (new_x != actor.pos.x || new_y != actor.pos.y) {
            mo5_actor_dr_restore(&actor);
            mo5_actor_dr_move(&actor, new_x, new_y);
            mo5_actor_dr_save_draw(&actor);
        }
    }
}
