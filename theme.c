#include "term_util.h"
#include "theme.h"
#include <stdio.h>
#include <string.h>

attr_t theme_role_attrs[Role_count];

static char const *const slot_names[Theme_slot_count] = {
    "background", "f_high", "f_med", "f_low", "f_inv",
    "b_high",     "b_med",  "b_low", "b_inv",
};

typedef struct {
  char const *name;
  U32 hex[Theme_slot_count]; //keep the order correct
} Builtin_theme;

// from electron version
// default is (client.js install(): theme.default); here "classic"
// some others include "light", "apollo" etc
static Builtin_theme const builtins[] = {
    {"classic",
     {0x000000, 0xffffff, 0x777777, 0x444444, 0x000000, 0xeeeeee, 0x72dec2,
      0x444444, 0xffb545}},
    {"light",
     {0xeeeeee, 0x0a0a0a, 0x4a4a4a, 0x6a6a6a, 0x111111, 0xa1a1a1, 0xc1c1c1,
      0xffffff, 0xffb545}},
    ///TODO
};

char const theme_builtin_names[] = "classic light"; ///TODO

static Theme_rgb rgb_of_hex(U32 h) {
  return (Theme_rgb){(U8)(h >> 16), (U8)(h >> 8), (U8)h};
}

static int hexval(char c) {
  ///TODO
}

static bool parse_hex_colour(char const *s, Theme_rgb *out) {
  ///TODO
}

// find the element whose id is exactly `name` then its fill attribute
static bool svg_find_fill(char const *doc, char const *name, Theme_rgb *out) {
  ///TODO
}

void theme_roles_init_classic(void) {

  theme_role_attrs[Role_glyph] = A_normal;                             //ok
  theme_role_attrs[Role_operator] = A_normal | fg_bg(C_black, C_cyan); //ok
  theme_role_attrs[Role_input] = A_normal | Cdef_normal;               //ok
  theme_role_attrs[Role_output] = A_reverse;                           //ok
  theme_role_attrs[Role_comment] = A_dim | Cdef_normal;                //ok
  theme_role_attrs[Role_cursor] = A_bold | fg_bg(C_yellow, C_natural); //unsure
  theme_role_attrs[Role_grid] = A_bold | fg_bg(C_black, C_natural);    //ok
  theme_role_attrs[Role_locked] = A_dim | Cdef_normal;                 //ok
  theme_role_attrs[Role_unknown] = A_bold | fg_bg(C_red, C_natural);   //ok
  theme_role_attrs[Role_haste] = A_bold | fg_bg(C_cyan, C_natural);    //ok
}

char const *theme_load(char const *name_path, Theme *out) {

  for (size_t i = 0; i < sizeof builtins / sizeof builtins[0]; ++i) {
    if (strcmp(builtins[i].name, name_path) == 0) {
      for (int s = 0; s < Theme_slot_count; ++s) {
        out->slot[s] = rgb_of_hex(builtins[i].hex[s]);
      }
      return NULL;
    }
  }
  FILE *f = fopen(name_path, "rb");
  if (!f) {
    return "not a built-in theme name, and unable to open as file";
  }
  enum { Maxsize = 1 << 16 };
  static char buf[Maxsize + 1];
  size_t n = fread(buf, 1, Maxsize, f);
  fclose(f);
  buf[n] = '\0';
  for (int s = 0; s < Theme_slot_count; ++s) {
    if (!svg_find_fill(buf, slot_names[s], &out->slot[s])) {
      return "theme file is missing one of the 9 colour ids (background f_high "
             "f_med f_low f_inv b_high b_med b_low b_inv)";
    }
  }
  return NULL;
}

typedef enum { Mode_none, Mode_256, Mode_direct } Colour_mode;

enum { Theme_pair_base = 128 };

char const *theme_apply(Theme const *theme) {

  ///TODO
}

// extern char const theme_builtin[] = {"classic", NULL};
