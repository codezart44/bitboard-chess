#include <assert.h>

#include "type.h"
#include "mask.h"
#include "bitop.h"
#include "attack.h"


static Bitboard generate_pawn_attack(Square square, uint8_t color) {
    Bitboard pawn = 0b1ULL << square;
    Bitboard attack = BOARD_EMPTY;

    attack |= (color == BLACK) 
        ? (pawn << 9) | (pawn << 7)
        : (pawn >> 9) | (pawn >> 7);

    if (file(square) == FILE_A)
        attack &= BOARD_EMPTY_GH;

    if (file(square) == FILE_H)
        attack &= BOARD_EMPTY_AB;

    return attack;
}

static Bitboard generate_king_attack(Square square) {
    Bitboard king   = 0b1ULL << square;
    Bitboard attack = BOARD_EMPTY;

    attack |= king >> 9;
    attack |= king >> 8;
    attack |= king >> 7;
    attack |= king >> 1;
    attack |= king << 1;
    attack |= king << 7;
    attack |= king << 8;
    attack |= king << 9;

    if (file(square) == FILE_A)
        attack &= BOARD_EMPTY_GH;

    if (file(square) == FILE_H)
        attack &= BOARD_EMPTY_AB;

    return attack;
}

static Bitboard generate_knight_attack(Square square) {
    Bitboard knight = 0b1ULL << square;
    Bitboard attack = BOARD_EMPTY;

    attack |= knight >> 17;
    attack |= knight >> 15;
    attack |= knight >> 10;
    attack |= knight >>  6;
    attack |= knight <<  6;
    attack |= knight << 10;
    attack |= knight << 15;
    attack |= knight << 17;

    if (file(square) <= FILE_B)
        attack &= BOARD_EMPTY_GH;

    if (file(square) >= FILE_G)
        attack &= BOARD_EMPTY_AB;

    return attack;
}

static Bitboard table_pawn[2][64];
static Bitboard table_king[64];
static Bitboard table_knight[64];

void attack_init() {
    for (Square square = A8; square <= H1; square++) {
        table_pawn[BLACK][square] = generate_pawn_attack(square, BLACK);
        table_pawn[WHITE][square] = generate_pawn_attack(square, WHITE);
        table_king[square]        = generate_king_attack(square);
        table_knight[square]      = generate_knight_attack(square);
    }
}

static Bitboard generate_bishop_mask(Square square) {
    
}

static Bitboard generate_rook_mask(Square square) {
    
}