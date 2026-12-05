#ifndef CHESS_BOARDIO_H
#define CHESS_BOARDIO_H

#include "core/type.h"

Position parse_fen(const char fen[]);

void print_binary(Bitboard board);
void print_bitboard(Bitboard board);
void print_board(const Position *position);

#endif
