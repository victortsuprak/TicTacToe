#include <stdio.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "HD44780.hpp"
#include "libADC.hpp"
#include "uart_buffer.hpp"

#include "input_adc.h"
#include "ttt_game.h"
#include "ttt_ui.h"

/* ===================== MENU STATE ===================== */

static uint8_t menuPosition = 1;
static uint8_t menuItems[5] = {1,2,3,4,5};
static uint8_t refreshLCD = 1;
static char buf[17];

/* ===================== HELPERS ===================== */

// Draws the menu (current item on line 0, next item on line 1)
static void menu_draw(void) {
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);

  LCD_GoTo(0,0);
  sprintf(buf, "[%u]", menuItems[menuPosition - 1]);
  LCD_WriteText(buf);

  if (menuPosition < 5) {
    LCD_GoTo(0,1);
    sprintf(buf, "%u", menuItems[menuPosition]);
    LCD_WriteText(buf);
  }
}

// Runs the selected menu option
static void menu_run_option(uint8_t pos);

/* ===================== OPTION 1: TIC TAC TOE (PVP) ===================== */

static void option1_game(void) {
  TTT g;
  ttt_init(&g);
  ui_update_view(&g);

  uint8_t running = 1;

  while (running) {
    Key k = read_key_raw();

    // Move selection
    if (k == KEY_UP && g.selRow > 0) {
      g.selRow--;
      ui_update_view(&g);
      _delay_ms(200);
    }
    else if (k == KEY_DOWN && g.selRow < 2) {
      g.selRow++;
      ui_update_view(&g);
      _delay_ms(200);
    }
    else if (k == KEY_LEFT && g.selCol > 0) {
      g.selCol--;
      ui_update_view(&g);
      _delay_ms(200);
    }
    else if (k == KEY_RIGHT && g.selCol < 2) {
      g.selCol++;
      ui_update_view(&g);
      _delay_ms(200);
    }

    // Place mark
    else if (k == KEY_SELECT) {
      if (g.board[g.selRow][g.selCol] == ' ') {
        g.board[g.selRow][g.selCol] = g.currentPlayer;
        ui_update_view(&g);

        // Win
        if (ttt_check_win(&g, g.currentPlayer)) {
          uint8_t again;

          if (g.currentPlayer == 'X') {
            winsP1++;
            again = ui_end_screen_choose("Player 1 WINS");
          } else {
            winsP2++;
            again = ui_end_screen_choose("Player 2 WINS");
          }

          if (again) {
            ttt_init(&g);
            ui_update_view(&g);
          } else {
            running = 0;
          }
        }
        // Draw
        else if (ttt_is_full(&g)) {
          draws++;
          uint8_t again = ui_end_screen_choose("DRAW");

          if (again) {
            ttt_init(&g);
            ui_update_view(&g);
          } else {
            running = 0;
          }
        }
        // Next player
        else {
          ttt_switch_player(&g);
          ui_update_view(&g);
        }
      }
      _delay_ms(200);
    }

    _delay_ms(20);
  }

  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(50);
}

/* ===================== OTHER OPTIONS ===================== */

static void option2_stats(void) {
  char line[17];

  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0,0);
  LCD_WriteText((char*)"STATS");

  LCD_GoTo(0,1);
  sprintf(line, "P1:%u P2:%u", winsP1, winsP2);
  LCD_WriteText(line);

  _delay_ms(2000);

  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0,0);
  LCD_WriteText((char*)"DRAWS");
  LCD_GoTo(0,1);
  sprintf(line, "%u", draws);
  LCD_WriteText(line);

  _delay_ms(2000);
  LCD_WriteCommand(HD44780_CLEAR);
}

static void option3_reset_stats(void) {
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0,0);
  LCD_WriteText((char*)"Reset stats?");
  LCD_GoTo(0,1);
  LCD_WriteText((char*)"SEL=Yes L=No");

  while (1) {
    Key k = read_key_raw();

    if (k == KEY_LEFT) {
      _delay_ms(300);
      break;
    }
    if (k == KEY_SELECT) {
      winsP1 = 0;
      winsP2 = 0;
      draws  = 0;

      LCD_WriteCommand(HD44780_CLEAR);
      _delay_ms(2);
      LCD_GoTo(0,0);
      LCD_WriteText((char*)"Stats reset!");
      _delay_ms(1000);
      break;
    }
    _delay_ms(50);
  }

  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
}

static void option4_send_uart(void) {
  char msg[50];
  sprintf(msg, "P1:%u P2:%u D:%u\r\n", winsP1, winsP2, draws);

  for (uint8_t i = 0; msg[i] != '\0'; i++) {
    uart_send_byte(msg[i]);
  }

  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0,0);
  LCD_WriteText((char*)"Sent via UART");
  _delay_ms(1500);
  LCD_WriteCommand(HD44780_CLEAR);
}

static void option5_about(void) {
  LCD_WriteCommand(HD44780_CLEAR);
  _delay_ms(2);
  LCD_GoTo(0,0);
  LCD_WriteText((char*)"TicTacToe v1");
  LCD_GoTo(0,1);
  LCD_WriteText((char*)"U/D/L/R+SEL");
  _delay_ms(2000);
  LCD_WriteCommand(HD44780_CLEAR);
}

static void menu_run_option(uint8_t pos) {
  switch (pos) {
    case 1: option1_game(); break;
    case 2: option2_stats(); break;
    case 3: option3_reset_stats(); break;
    case 4: option4_send_uart(); break;
    case 5: option5_about(); break;
    default: option1_game(); break;
  }
}

/* ===================== MAIN ===================== */

int main(void) {
  LCD_Initalize();
  uart_init(9600, 0);
  ADC_Init();
  sei();

  while (1) {
    Key k = read_key_raw();

    // Menu navigation
    if (k == KEY_UP && menuPosition > 1) {
      menuPosition--;
      refreshLCD = 1;
      _delay_ms(200);
    }
    else if (k == KEY_DOWN && menuPosition < 5) {
      menuPosition++;
      refreshLCD = 1;
      _delay_ms(200);
    }

    // Draw menu when needed
    if (refreshLCD) {
      menu_draw();
      refreshLCD = 0;
    }

    // SELECT to enter option
    if (k == KEY_SELECT) {
      _delay_ms(300);
      menu_run_option(menuPosition);
      refreshLCD = 1; // redraw menu after returning
    }

    _delay_ms(20);
  }
}
