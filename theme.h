#pragma once
#include "base.h"
#include <ncurses.h>

// themes from the electron version -ish
// https://github.com/hundredrabbits/Themes

// id="<slot>" fill="#rrggbb"

typedef struct {
  U8 r, g, b;
} Theme_rgb;

typedef enum {
  Theme_slot_background,
  Theme_slot_f_high,
  Theme_slot_f_med,
  Theme_slot_f_low,
  Theme_slot_f_inv,
  Theme_slot_b_high,
  Theme_slot_b_med,
  Theme_slot_b_low,
  Theme_slot_b_inv,
  Theme_slot_count,
} Theme_slot;

typedef struct {
  Theme_rgb slot[Theme_slot_count];
} Theme;

// what roles are used by renderer

typedef enum {
  /// TODO
  Role_glyph, // the non-operator characters like numbers, bang etc
  Role_operator,
  Role_input_port,
  Role_output_port,
  Role_comment,
  Role_cursor,
  Role_grid,
  Role_unknown,
  Role_haste,
  Role_locked,
  Role_count,
} Role;

extern attr_t theme_role_attrs[Role_count]; //extern?

static attr_t role_attr(Role r) { //INLINE?
  return theme_role_attrs[r];
}

// Classic as in usual
void theme_roles_init_classic(void);

// Load // NB fptr
char const *theme_load(char const *name_path, Theme *out);

// Apply the theme (return NULL if succeed) or default to classic and ret reason
char const *theme_apply(Theme const *theme);

// List the available themes
extern char const theme_builtin[]; //extern and in .c?
