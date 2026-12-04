#include "term_util.h"
#include "theme.h"
#include <stdio.h>
#include <string.h>

attr_t theme_role_attrs[Role_count];
/*
//use instead of the hex?
static char const *const slot_names[Theme_slot_count] = {
    [Theme_slot_background] = "background",
    [Theme_slot_f_high]     = "f_high",
    [Theme_slot_f_med]      = "f_med",
    [Theme_slot_f_low]      = "f_low",
    [Theme_slot_f_inv]      = "f_inv",
    [Theme_slot_b_high]     = "b_high",
    [Theme_slot_b_med]      = "b_med",
    [Theme_slot_b_low]      = "b_low",
    [Theme_slot_b_inv]      = "b_inv",
};
*/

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
    ///TODO //need more!
};

extern char const theme_builtin_names[] =
    "classic light"; ///TODO //more more more!!! //extern?

static Theme_rgb rgb_of_hex(U32 h) {
  return (Theme_rgb){(U8)(h >> 16), (U8)(h >> 8), (U8)h};
}

// SVG parsing etc , id="slot", read fill="#rgb"
static int hexval(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }

  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }

  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }

  return -1;
}

// parse "#rrggbb" or "#rgb" or else return false on bad input
static bool parse_hex_colour(char const *s, Theme_rgb *out) {
  if (*s != '#') {
    return false;
  }

  ++s;
  int d[6];
  int n = 0;

  // while (n < 6 && hexval(s[n]) >= 0) {
  // d[n] = hexval(s[n]);
  // ++n;
  // }
  while (n < 6 && (d[n] = hexval(s[n])) >= 0) {
    ++n;
  }

  if (n == 6) {
    out->r = (U8)(d[0] << 4 | d[1]);
    out->g = (U8)(d[2] << 4 | d[3]);
    out->b = (U8)(d[4] << 4 | d[5]);
    return true;
  }

  if (n == 3) {
    out->r = (U8)(d[0] * 17);
    out->g = (U8)(d[1] * 17);
    out->b = (U8)(d[2] * 17);
    return true;
  }
  return false;
}

// find the element whose id is exactly `name` then its fill attribute
// the actual pain in the ass
static bool svg_find_fill(char const *doc, char const *name, Theme_rgb *out) {
  ///TODO
  return false;
}

void theme_roles_init_classic(void) {

  theme_role_attrs[Role_glyph] = A_bold | Cdef_normal;                 //ok
  theme_role_attrs[Role_operator] = A_normal | fg_bg(C_black, C_cyan); //ok
  theme_role_attrs[Role_input] = A_normal | Cdef_normal;               //ok
  theme_role_attrs[Role_output] = A_reverse;                           //ok
  theme_role_attrs[Role_comment] = A_dim | Cdef_normal;                //ok
  theme_role_attrs[Role_cursor] =
      A_reverse | A_bold | fg_bg(C_yellow, C_natural);               //unsure
  theme_role_attrs[Role_grid] = A_bold | fg_bg(C_black, C_natural);  //ok
  theme_role_attrs[Role_locked] = A_dim | Cdef_normal;               //ok
  theme_role_attrs[Role_unknown] = A_bold | fg_bg(C_red, C_natural); //ok
  theme_role_attrs[Role_haste] = A_bold | fg_bg(C_cyan, C_natural);  //ok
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

// colour resolution
// nearest xterm-256 index ->
// indexes 16..231 are a 6x6x6 cube with channel levels {0,95,135,175,215,255};
// 232..255 are greys 8,18,...,238.
static int cube_level(int v) {
  ///TODO
  return -1;
}

// via redmean crude approximation
static int dist2(int r0, int g0, int b0, int r1, int g1, int b1) {
  /// TODO
  return -1;
}

//
static int xterm256_of(Theme_rgb c) {
  /// TODO
  return -1;
}

// 3 choices
typedef enum { Mode_none, Mode_256, Mode_direct } Colour_mode;

// set to xterm256
static int resolve(Colour_mode m, Theme_rgb c) {
  /// TODO
  return -1;
}

// REALLY COMPLICATED? need the pairs functions from other library?
static bool set_pair(int pair, int fg, int bg) {
  /// TODO
  return false;
}

enum { Theme_pair_base = 128 };

// the big one
char const *theme_apply(Theme const *theme) {

  ///TODO
  (void)theme;
  theme_roles_init_classic();
  return "Custom themes not yet implemented";
}

// extern char const theme_builtin[] = {"classic", NULL};
