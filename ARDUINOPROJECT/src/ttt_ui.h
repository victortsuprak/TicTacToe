#pragma once
#include <stdint.h>
#include "ttt_game.h"

void ui_draw_board(const TTT* g);
void ui_update_view(TTT* g);

uint8_t ui_end_screen_choose(const char* line1);