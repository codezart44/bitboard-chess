#ifndef CHESS_POSITION_H
#define CHESS_POSITION_H

#include <stdint.h>
#include "core/type.h"

typedef struct {
    Bitboard pieces[7];   // empty, p, n, b, r, q, k
    Bitboard colors[2];   // black, white
    uint8_t  squares[64]; // piece on square
    Bit      side;        // side to make move
    uint8_t  castling;    // castling rights
    Square   en_passant;  // en passant square
    uint8_t  half_moves;  // num half moves
    uint16_t full_moves;  // num full moves
} Position;

void    position_put(Position *position, Square square, uint8_t code);
uint8_t position_pop(Position *position, Square square);
void    position_move(Position *position, Move move);
// void    position_undo(Position *position, Move move); ??

#endif
