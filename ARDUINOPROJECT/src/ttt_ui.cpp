#include <util/delay.h>

#include "HD44780.hpp"
#include "ttt_ui.h"
#include "input_adc.h"

static void draw_row(const TTT* g, uint8_t boardRow, uint8_t lcdRow) {
  LCD_GoTo(0, lcdRow);

  for (uint8_t c = 0; c < 3; c++) {
    char cell = g->board[boardRow][c];
    if (cell == ' ') cell = '_';

    if (boardRow == g->selRow && c == g->selCol) {
      LCD_WriteData('[');
      LCD_WriteData(cell);
      LCD_WriteData(']');
    } else {
      LCD_WriteData(' ');
      LCD_WriteData(cell);
      LCD_WriteData(' ');
    }
  }

  for (uint8_t i = 9; i < 16; i++) LCD_WriteData(' ');
}

void ui_draw_board(const TTT* g) {
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);

  draw_row(g, g->topRow,     0);
  draw_row(g, g->topRow + 1, 1);

  LCD_GoTo(12, 0);
  LCD_WriteText((char*)((g->currentPlayer == 'X') ? "P1" : "P2"));
}

void ui_update_view(TTT* g) {
  g->topRow = (g->selRow <= 1) ? 0 : 1;
  ui_draw_board(g);
}

uint8_t ui_end_screen_choose(const char* line1) {
  // Show result for 2 seconds
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0, 0);
  LCD_WriteText((char*)line1);
  _delay_ms(2000);

  // Ask user action
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0, 0);
  LCD_WriteText((char*)line1);
  LCD_GoTo(0, 1);
  LCD_WriteText((char*)"SEL=Again L=Menu");

  while (1) {
    Key k = read_key_raw();

    if (k == KEY_LEFT)  { _delay_ms(300); return 0; }
    if (k == KEY_SELECT){ _delay_ms(300); return 1; }

    _delay_ms(50);
  }
}