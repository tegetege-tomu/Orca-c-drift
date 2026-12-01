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

void theme_roles_init_classic(void) {

  ///TODO
}

char const *theme_load(char const *name_path, Theme *out) {

  ///TODO;
}

char const *theme_apply(Theme const *theme) {

  ///TODO
}

extern char const theme_builtin[] = {"classic", NULL};
