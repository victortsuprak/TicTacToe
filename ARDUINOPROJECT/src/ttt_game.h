#pragma once
#include <stdint.h>

typedef struct {
  char board[3][3];
  uint8_t selRow;
  uint8_t selCol;
  uint8_t topRow;
  char currentPlayer; // 'X' (P1) or 'O' (P2)
} TTT;

extern uint16_t winsP1;
extern uint16_t winsP2;
extern uint16_t draws;

void ttt_init(TTT* g);
void ttt_reset_board(TTT* g);
void ttt_switch_player(TTT* g);

uint8_t ttt_check_win(const TTT* g, char p);
uint8_t ttt_is_full(const TTT* g);