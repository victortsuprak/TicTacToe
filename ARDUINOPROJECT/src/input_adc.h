#pragma once
#include <stdint.h>

typedef enum {
  KEY_NONE,
  KEY_RIGHT,
  KEY_UP,
  KEY_DOWN,
  KEY_LEFT,
  KEY_SELECT
} Key;

Key read_key_raw(void);
