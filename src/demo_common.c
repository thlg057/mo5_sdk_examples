/**
 * @file demo_common.c
 * @brief Helpers partagés entre toutes les démos.
 *
 * Active SPRITE_xxx_DEFINE_DATA avant les includes pour que les données
 * des sprites soient définies ici (une seule fois dans le projet).
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#define SPRITE_PLAYER_DEFINE_DATA
#define SPRITE_BULLET_PLAYER_DEFINE_DATA
#include "assets/player.h"
#include "assets/bullet_player.h"

#include "demo_common.h"

void demo_print_header(const char *title, unsigned char color)
{
    mo5_font6_clear(0, DEMO_HEADER_Y, 40);
    mo5_font6_puts(0, DEMO_HEADER_Y, title, color);
}

void demo_print_footer(const char *msg, unsigned char color)
{
    mo5_font6_clear(0, DEMO_FOOTER_Y, 40);
    mo5_font6_puts(0, DEMO_FOOTER_Y, msg, color);
}
