#include "term_util.h"
#include "theme.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#if defined(NCURSES_VERSION_MAJOR) && NCURSES_VERSION_MAJOR >= 6 &&            \
    defined(NCURSES_EXT_COLORS)
#define THEME_HAVE_EXT_COLORS 1
#else
#define THEME_HAVE_EXT_COLORS 0
#endif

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
static Builtin_theme const builtins[] = {
    {"classic",
     {0x000000, 0xffffff, 0x777777, 0x444444, 0x000000, 0xeeeeee, 0x72dec2,
      0x444444, 0xffb545}},
    {"light",
     {0xeeeeee, 0x0a0a0a, 0x4a4a4a, 0x6a6a6a, 0x111111, 0xa1a1a1, 0xc1c1c1,
      0xffffff, 0xffb545}},
    {"apollo",
     {0x29272b, 0xffffff, 0xe47464, 0x66606b, 0x000000, 0x000000, 0x201e21,
      0x322e33, 0xe47464}},
    {"noir",
     {0x222222, 0xffffff, 0xcccccc, 0x999999, 0xffffff, 0x888888, 0x666666,
      0x444444, 0x000000}},
    {"gotham",
     {0x0a0f14, 0xffffff, 0x98d1ce, 0xedb54b, 0xc33027, 0x093748, 0x081f2d,
      0x10151b, 0x8faf9f}},
    {"zenburn",
     {0x464646, 0xdcdccc, 0xdca3a3, 0x7f9f7f, 0x000d18, 0x262626, 0x333333,
      0x3f3f3f, 0x8faf9f}},
};

char const theme_builtin_names[] = "classic light apollo noir gotham zenburn";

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
static bool svg_find_fill(char const *doc, char const *name, Theme_rgb *out) {
  size_t namelen = strlen(name);
  for (char const *p = doc; (p = strstr(p, "id=")) != NULL; p += 3) {
    char q = p[3];
    if (q != '"' && q != '\'') {
      continue;
    }
    if (strncmp(p + 4, name, namelen) != 0 || p[4 + namelen] != q) {
      continue;
    }
    // bounds: last < and first >
    char const *open = p;
    while (open > doc && *open != '<') {
      --open;
    }
    
    char const *close = strchr(p, '>');
    if (!close) {
      return false;
    }

    for (char const *f = open; f < close; ++f) {
      if (strncmp(f, "fill=", 5) == 0 && (f[5] == '"' || f[5] == '\'')) {
        return parse_hex_colour(f + 6, out);
      }
    }
    return false;
  }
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
static int cube_level(int l) {
  if (l < 48) {
    return 0;
  }

  if (l < 115) {
    return 1;
  }

  return (l - 35) / 40;
}

// via redmean crude approximation (perceptual distance)
static int dist2(int r0, int g0, int b0, int r1, int g1, int b1) {
  int rm = (r0 + r1) / 2;
  int dr = r0 - r1;
  int dg = g0 - g1;
  int db = b0 - b1;
  return (((512 + rm) * dr * dr) >> 8) + 4 * dg * dg +
         (((767 - rm) * db * db) >> 8);
}

// to xterm rgb
static int xterm256_of(Theme_rgb c) {
  static int const lv[6] = {0, 95, 135, 175, 215, 255};
  int ri = cube_level(c.r), gi = cube_level(c.g), bi = cube_level(c.b);
  int cube_idx = 16 + 36 * ri + 6 * gi + bi;
  int cube_d = dist2(c.r, c.g, c.b, lv[ri], lv[gi], lv[bi]);
  int avg = (c.r + c.g + c.b) / 3;
  int gi2 = avg < 8 ? 0 : avg > 238 ? 23 : (avg - 8 + 5) / 10;
  int gv = 8 + 10 * gi2;
  int grey_d = dist2(c.r, c.g, c.b, gv, gv, gv);
  if (grey_d < cube_d) {
    return 232 + gi2;
  }
  return cube_idx;
}

// 3 choices
typedef enum { Mode_none, Mode_256, Mode_direct } Colour_mode;

// set to xterm256
static int resolve(Colour_mode m, Theme_rgb c) {
  if (m == Mode_direct) {
    return (int)((U32)c.r << 16 | (U32)c.g << 8 | c.b);
  }
  return xterm256_of(c);
}

// need the pairs functions NEED THE MACROS
static bool set_pair(int pair, int fg, int bg) {
#if THEME_HAVE_EXT_COLORS
  return init_extended_pair(pair, fg, bg) != ERR;
#else
  return init_pair((short)pair, (short)fg, (short)bg) != ERR;
#endif
}

enum { Theme_pair_base = 128 };

// like makeTheme() from Electron
static const struct {
  Role role;
  Theme_slot fg;
  Theme_slot bg;
  attr_t extra;
} map[] = {
  {Role_glyph, Theme_slot_f_high, Theme_slot_background, A_bold},
  {Role_operator, Theme_slot_f_low, Theme_slot_b_med, A_normal},
  {Role_input, Theme_slot_b_high, Theme_slot_background, A_normal},
  {Role_output, Theme_slot_f_low, Theme_slot_b_high, A_normal},
  {Role_comment, Theme_slot_f_low, Theme_slot_background, A_normal},
  {Role_cursor, Theme_slot_f_inv, Theme_slot_b_inv, A_bold},
  {Role_grid, Theme_slot_f_low, Theme_slot_background, A_normal},
  {Role_locked, Theme_slot_f_med, Theme_slot_background, A_normal},
  {Role_unknown, Theme_slot_b_inv, Theme_slot_background, A_bold},
  {Role_haste, Theme_slot_b_med, Theme_slot_background, A_bold},
};

// the big one
char const *theme_apply(Theme const *theme) {

  if (!has_colors()) {
    return "term no colour la";
  }

  Colour_mode mode = Mode_none;
  if (COLORS >= 0x1000000 && THEME_HAVE_EXT_COLORS) {
    mode = Mode_direct;
  } else if (COLORS >= 256) {
    mode = Mode_256;
  }
  if (mode == Mode_none) {
    return "term reports < 256 colours (try setting TERM=xterm-256color)";
  }
  if (COLOR_PAIRS < Theme_pair_base + Role_count) {
    return "terminal has too few colour pairs"; // don't know what in this case
  } // also check that the legacy colour-pair range doesn’t overlap?

  int c[Theme_slot_count];
  for (int s = 0; s < Theme_slot_count; ++s) {
    c[s] = resolve(mode, theme->slot[s]);
  }
  int const bg = c[Theme_slot_background];

  // repaint colours
  assume_default_colors(c[Theme_slot_f_high], bg);
  for (int ifg = 0; ifg < Colors_count; ++ifg) {
    for (int ibg = 0; ibg < Colors_count; ++ibg) {
      int f;
      int b;
      if (ifg == 0) {
        f = c[Theme_slot_f_high];
      } else {
        f = ifg - 1;
      }
      if (ibg == 0) {
        b = bg;
      } else {
        b = ibg - 1;
      }
      set_pair(1 + ifg * Colors_count + ibg, f, b);
    }
  }
    
  // one pair per each role
  for (size_t i = 0; i < sizeof(map) / sizeof(map[0]); ++i) {
    int pair = Theme_pair_base + (int)map[i].role;
    if (!set_pair(pair, c[map[i].fg], c[map[i].bg])) {
      theme_roles_init_classic();
      return "init pair failed";
    }
    theme_role_attrs[map[i].role] = (attr_t) COLOR_PAIR(pair) | map[i].extra;
  }
  return NULL;
  
  // (void)theme;
  // theme_roles_init_classic();
  // return "Custom themes not yet implemented";
}


