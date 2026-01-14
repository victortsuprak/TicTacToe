#include "ttt_game.h"

uint16_t winsP1 = 0;
uint16_t winsP2 = 0;
uint16_t draws  = 0;

void ttt_reset_board(TTT* g) {
  for (uint8_t r = 0; r < 3; r++) {
    for (uint8_t c = 0; c < 3; c++) {
      g->board[r][c] = ' ';
    }
  }
}

void ttt_init(TTT* g) {
  ttt_reset_board(g);
  g->selRow = 0;
  g->selCol = 0;
  g->topRow = 0;
  g->currentPlayer = 'X';
}

void ttt_switch_player(TTT* g) {
  g->currentPlayer = (g->currentPlayer == 'X') ? 'O' : 'X';
}

uint8_t ttt_check_win(const TTT* g, char p) {
  for (uint8_t r = 0; r < 3; r++) {
    if (g->board[r][0] == p && g->board[r][1] == p && g->board[r][2] == p) return 1;
  }
  for (uint8_t c = 0; c < 3; c++) {
    if (g->board[0][c] == p && g->board[1][c] == p && g->board[2][c] == p) return 1;
  }
  if (g->board[0][0] == p && g->board[1][1] == p && g->board[2][2] == p) return 1;
  if (g->board[0][2] == p && g->board[1][1] == p && g->board[2][0] == p) return 1;
  return 0;
}

uint8_t ttt_is_full(const TTT* g) {
  for (uint8_t r = 0; r < 3; r++) {
    for (uint8_t c = 0; c < 3; c++) {
      if (g->board[r][c] == ' ') return 0;
    }
  }
  return 1;
}