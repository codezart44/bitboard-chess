#ifndef CHESS_TYPES_H
#define CHESS_TYPES_H

#include <stdint.h>

typedef uint64_t Bitboard;

enum { FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H };
enum { RANK_8, RANK_7, RANK_6, RANK_5, RANK_4, RANK_3, RANK_2, RANK_1 };
enum { P, N, B, R, Q, K, EMPTY };
enum { BLACK, WHITE };
enum {
    A8, B8, C8, D8, E8, F8, G8, H8,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A1, B1, C1, D1, E1, F1, G1, H1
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


// char fen_start[57] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";



// Bitboard pieces[6] = {
//     0b0000000011111111000000000000000000000000000000001111111100000000ULL,  // p
//     0b0100001000000000000000000000000000000000000000000000000001000010ULL,  // n
//     0b0010010000000000000000000000000000000000000000000000000000100100ULL,  // b
//     0b1000000100000000000000000000000000000000000000000000000010000001ULL,  // r
//     0b0000100000000000000000000000000000000000000000000000000000001000ULL,  // q
//     0b0001000000000000000000000000000000000000000000000000000000010000ULL,  // k
// };

// Bitboard colors[2] = {
//     0b1111111111111111000000000000000000000000000000000000000000000000ULL,  // W
//     0b0000000000000000000000000000000000000000000000001111111111111111ULL,  // B
// };
// char ascii[13] = "PNBRQKpnbrqk\0";
// unsigned int castling = 0b1111;  // WK, WQ, BK, BQ
