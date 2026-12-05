#include <stdio.h>
#include <inttypes.h>

#include "core/type.h"
#include "core/mask.h"
#include "core/move.h"
#include "core/position.h"
#include "core/bitop.h"
#include "utils/boardio.h"

// enum {
//     A8, B8, C8, D8, E8, F8, G8, H8,
//     A7, B7, C7, D7, E7, F7, G7, H7,
//     A6, B6, C6, D6, E6, F6, G6, H6,
//     A5, B5, C5, D5, E5, F5, G5, H5,
//     A4, B4, C4, D4, E4, F4, G4, H4,
//     A3, B3, C3, D3, E3, F3, G3, H3,
//     A2, B2, C2, D2, E2, F2, G2, H2,
//     A1, B1, C1, D1, E1, F1, G1, H1, NO_SQUARE
// };

int main() {
    static const char fen_start[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";  // 57 long
    static const char fen_w_enp[] = "rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 1";
    static const char fen_b_enp[] = "rnbqkbnr/ppp1pppp/8/8/3pP3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1";
    static const char fen_castle[] = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
    Position position = parse_fen(fen_castle);
    print_board(&position);
    
    Move move;

    // move = move_encode(E7, E2, MOVE_ORDINARY, NO_PROMOTION);
    // position_move(&position, move);
    // print_board(&position);
    
    move = move_encode(E1, C1, MOVE_CASTLING, NO_PROMOTION);
    position_move(&position, move);
    print_board(&position);
    
    return 0;
}

// and &
// 0 0 0
// 0 1 0
// 1 0 0
// 1 1 1

// or |
// 0 0 0
// 0 1 1
// 1 0 1
// 1 1 1

// xor ^
// 0 0 0
// 0 1 1
// 1 0 1
// 1 1 0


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

