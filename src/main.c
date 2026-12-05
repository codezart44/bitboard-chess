#include <stdio.h>
#include <inttypes.h>

#include "core/type.h"
#include "core/mask.h"
#include "core/move.h"
#include "core/position.h"
#include "core/bitop.h"
#include "utils/boardio.h"


int main() {
    // static const char fen_start[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";  // 57 long
    // Position position = parse_fen(fen_start);
    // print_board(&position);
    
    Move move = move_encode(E5, D6, MOVE_ENPASSANT, PROMOTION_ROOK);
    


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

