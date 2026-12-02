#ifndef CHESS_POSITION_H
#define CHESS_POSITION_H

#include <stdint.h>
#include "types.h"

typedef struct {
    Bitboard pieces[7];  // empty, p, n, b, r, q, k
    Bitboard colors[2];  // black, white
    uint8_t squares[64]; // piece on square
} Position;

#endif