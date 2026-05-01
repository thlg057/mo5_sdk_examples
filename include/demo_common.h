/**
 * @file demo_common.h
 * @brief Constantes et helpers partagés entre toutes les démos.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Thierry Le Got
 */

#ifndef DEMO_COMMON_H
#define DEMO_COMMON_H

#include "mo5_video.h"
#include "mo5_font6.h"
#include "mo5_defs.h"

/* =========================================================================
 * TOUCHES COMMUNES
 * ========================================================================= */

/** Quitter la démo courante et revenir au menu */
#define DEMO_KEY_QUIT   'X'

/** Touches de déplacement communes aux démos sprite */
#define DEMO_KEY_UP     'Z'
#define DEMO_KEY_DOWN   'S'
#define DEMO_KEY_LEFT   'Q'
#define DEMO_KEY_RIGHT  'D'

/** Touche action / tir */
#define DEMO_KEY_FIRE   ' '

/** Ajustement valeur haut/bas */
#define DEMO_KEY_INC    'A'
#define DEMO_KEY_DEC    'W'

/* =========================================================================
 * LAYOUT ÉCRAN
 * ========================================================================= */

/** Ligne d'en-tête de la démo (ty en pixels) */
#define DEMO_HEADER_Y    0
/** Ligne des instructions (ty en pixels, en bas d'écran) */
#define DEMO_FOOTER_Y  188

/* =========================================================================
 * HELPERS
 * ========================================================================= */

/**
 * Affiche le titre de la démo en haut de l'écran.
 * @param title  Chaîne à afficher (max 38 caractères)
 * @param color  Couleur du texte (C_xxx)
 */
void demo_print_header(const char *title, unsigned char color);

/**
 * Affiche les instructions en bas de l'écran.
 * @param msg    Chaîne à afficher (max 38 caractères)
 * @param color  Couleur du texte (C_xxx)
 */
void demo_print_footer(const char *msg, unsigned char color);

#endif /* DEMO_COMMON_H */
