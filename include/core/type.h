#ifndef CHESS_TYPES_H
#define CHESS_TYPES_H

#include <stdint.h>

typedef uint64_t Bitboard;
typedef uint8_t  Square;
typedef bool     Bit;
typedef uint16_t Move;

enum { FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H };
enum { RANK_8, RANK_7, RANK_6, RANK_5, RANK_4, RANK_3, RANK_2, RANK_1 };
enum { NO_PIECE, P, N, B, R, Q, K };
enum { BLACK, WHITE };
enum {
    A8, B8, C8, D8, E8, F8, G8, H8,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A1, B1, C1, D1, E1, F1, G1, H1, NO_SQUARE
};
enum {
    CASTLE_WK = 0b1000,
    CASTLE_WQ = 0b0100,
    CASTLE_BK = 0b0010,
    CASTLE_BQ = 0b0001,
    CASTLING_RIGHTS = CASTLE_WK | CASTLE_WQ | CASTLE_BK | CASTLE_BQ,  // KQkq
};
enum {  // special moves (2 bits)
    MOVE_ORDINARY  = 0b00,
    MOVE_CASTLING  = 0b01,
    MOVE_ENPASSANT = 0b10,
    MOVE_PROMOTION = 0b11,
};
enum {  // promotion piece, same as pieces with offset of 2.
    NO_PROMOTION     = 0b00,
    PROMOTION_KNIGHT = 0b00,
    PROMOTION_BISHOP = 0b01,
    PROMOTION_ROOK   = 0b10,
    PROMOTION_QUEEN  = 0b11,
};

#endif

// 2^4 = 16 and we only have 12 different pieces to track
// cppp where c is color bit and ppp are three piece bits
// c=1: white, c=0: black
// empty 0 cppp = 0000 0
// p 1     cppp = 0001 1
// n 2     cppp = 0010 2
// b 3     cppp = 0011 3
// r 4     cppp = 0100 4
// q 5     cppp = 0101 5
// k 6     cppp = 0110 6
// P 7     cppp = 1001 9  = 8 + 1
// N 8     cppp = 1010 10 = 8 + 2
// B 9     cppp = 1011 11 = 8 + 3
// R 10    cppp = 1100 12 = 8 + 4
// Q 11    cppp = 1101 13 = 8 + 5
// K 12    cppp = 1110 14 = 8 + 6
