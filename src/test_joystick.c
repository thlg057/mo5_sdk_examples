/**
 * @file test_joystick.c
 * @brief Démo mo5_joystick : player sprite_bg fond noir, 4 bullets au fire.
 *
 * Joystick 1 : déplacer le player.
 * Fire       : lancer un bullet (jusqu'à 4 actifs simultanément).
 * X clavier  : quitter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#include "test_joystick.h"
#include "demo_common.h"
#include "mo5_joystick.h"
#include "assets/player.h"
#include "assets/bullet_player.h"
#include "mo5_sprite_bg.h"
#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

#define BULLET_SPEED  2
#define MAX_BULLETS   4
#define STATUS_X      0
#define STATUS_Y     170

static void draw_joy_status(void)
{
    mo5_font6_clear(STATUS_X, STATUS_Y, 40);

    if (MO5_JOY1_UP_HELD())    mo5_font6_puts(0, STATUS_Y, "H",    C_GREEN);
    if (MO5_JOY1_DOWN_HELD())  mo5_font6_puts(2, STATUS_Y, "B",    C_GREEN);
    if (MO5_JOY1_LEFT_HELD())  mo5_font6_puts(4, STATUS_Y, "G",    C_GREEN);
    if (MO5_JOY1_RIGHT_HELD()) mo5_font6_puts(6, STATUS_Y, "D",    C_GREEN);
    if (MO5_JOY1_FIRE_HELD())  mo5_font6_puts(8, STATUS_Y, "FIRE", C_RED);
}

static MO5_Sprite spr_player = SPRITE_PLAYER_INIT;
static MO5_Sprite spr_bullet = SPRITE_BULLET_PLAYER_INIT;

void demo_joystick(void)
{
    static MO5_Actor  player;
    static MO5_Actor  bullets[MAX_BULLETS];
    unsigned char bullet_active[MAX_BULLETS];
    unsigned char new_x;
    unsigned char new_y;
    unsigned char max_x;
    unsigned char max_y;
    unsigned char i;
    char          key;

    bullet_active[0] = 0;
    bullet_active[1] = 0;
    bullet_active[2] = 0;
    bullet_active[3] = 0;

    mo5_video_init(COLOR(C_BLACK, C_BLACK));

    mo5_joystick_init();

    player.sprite  = &spr_player;
    player.pos.x   = (SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES) / 2;
    player.pos.y   = 100;
    player.old_pos = player.pos;

    for (i = 0; i < MAX_BULLETS; i++) {
        bullets[i].sprite  = &spr_bullet;
        bullets[i].pos.x   = 0;
        bullets[i].pos.y   = 0;
        bullets[i].old_pos = bullets[i].pos;
    }

    max_x = SCREEN_WIDTH_BYTES - SPRITE_PLAYER_WIDTH_BYTES;
    max_y = 155 - SPRITE_PLAYER_HEIGHT;

    demo_print_header("DEMO JOYSTICK 1", C_YELLOW);
    demo_print_footer("JOY=MOVE  FIRE=TIR  X=QUITTER", C_CYAN);
    mo5_font6_puts(0, 162, "H=HAUT B=BAS G=GAUCHE D=DROITE", C_WHITE);
    mo5_font6_puts(STATUS_X, STATUS_Y, "...", C_GRAY);

    mo5_actor_draw_bg(&player);

    while (1) {
        mo5_wait_vbl();
        mo5_joystick_update();

        key = mo5_getchar();
        if (key == DEMO_KEY_QUIT) return;

        /* Déplacement player */
        new_x = player.pos.x;
        new_y = player.pos.y;

        if (MO5_JOY1_UP_HELD()    && new_y >= 8 + 4)         new_y -= 4;
        if (MO5_JOY1_DOWN_HELD()  && new_y + 4 <= max_y)     new_y += 4;
        if (MO5_JOY1_LEFT_HELD()  && new_x > 0)              new_x--;
        if (MO5_JOY1_RIGHT_HELD() && new_x < max_x)          new_x++;

        mo5_actor_move_bg(&player, new_x, new_y);

        /* Lancer bullet sur fire — trouver le premier slot libre */
        if (MO5_JOY1_FIRE_PRESSED()) {
            for (i = 0; i < MAX_BULLETS; i++) {
                if (!bullet_active[i]) {
                    bullet_active[i]   = 1;
                    bullets[i].pos.x   = player.pos.x + 1;
                    bullets[i].pos.y   = player.pos.y - 8;
                    bullets[i].old_pos = bullets[i].pos;
                    mo5_actor_draw_bg(&bullets[i]);
                    break;
                }
            }
        }

        /* Déplacer tous les bullets actifs vers le haut */
        for (i = 0; i < MAX_BULLETS; i++) {
            if (bullet_active[i]) {
                if (bullets[i].pos.y < BULLET_SPEED + 8) {
                    mo5_actor_clear_bg(&bullets[i]);
                    bullet_active[i] = 0;
                } else {
                    mo5_actor_move_bg(&bullets[i],
                                      bullets[i].pos.x,
                                      bullets[i].pos.y - BULLET_SPEED);
                }
            }
        }

        draw_joy_status();
    }
}
