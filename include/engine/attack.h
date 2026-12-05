#ifndef CHESS_ATTACK_H
#define CHESS_ATTACK_H

#include "type.h"

void attack_init();

// jumping attacks
Bitboard attack_pawn(Square square, uint8_t color);
Bitboard attack_king(Square square);
Bitboard attack_knight(Square square);

// sliding attacks
Bitboard attack_bishop(Square square, Bitboard occupied);
Bitboard attack_rook(Square square, Bitboard occupied);
Bitboard attack_queen(Square square, Bitboard occupied);

#endif