#ifndef CHESS_BITOPS_H
#define CHESS_BITOPS_H

#include "core/type.h"


static inline Bit      bit_get(Bitboard board, Square square) {
    return board & (0b1ULL << square);  // return (board >> square) & 0b1;
}

static inline Bitboard bit_set(Bitboard board, Square square) {
    return board | (0b1ULL << square);
}

static inline Bitboard bit_clr(Bitboard board, Square square) {
    return board & ~(0b1ULL << square);
}

static inline Bitboard bit_tgl(Bitboard board, Square square) {
    return board ^ (0b1ULL << square);
}

static inline int      bit_cnt(Bitboard board) {
    return __builtin_popcountll(board);
}

static inline Square   lsb_idx(Bitboard board) {
    return board ? __builtin_ctzll(board) : NO_SQUARE;
}

static inline Bitboard lsb_clr(Bitboard board) {
    return board & (board - 0b1ULL);
}

#endif
