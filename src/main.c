#include <stdlib.h>
#include <stdio.h>

// #include "const.h"
#include "boardio.h"

void print_board(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 0; j++) {
            int square = i * j + j;
            printf("%zu ", *board & (0b1 << square));
        }
        printf("\n");
    }
}

void flip_bit(Board *board, Index square) {
    *board ^= (0b1 << square);
}

void set_bit(Board *board, Index square) {
    *board |= (0b1 << square); 
}

Bit get_bit(Board *board, Index square) {
    return (*board >> square) & 0b1;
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

int main() {
    Board board = 0b11101110101010101ULL;
    print_board(&board);

    // printf("%c\n", ascii[WP]);
    // printf("%c\n", ascii[WN]);
    // printf("%c\n", ascii[WB]);
    // printf("%c\n", ascii[WR]);
    // printf("%c\n", ascii[WQ]);
    // printf("%c\n", ascii[WK]);

    // printf("%c\n", ascii[BP]);
    // printf("%c\n", ascii[BN]);
    // printf("%c\n", ascii[BB]);
    // printf("%c\n", ascii[BR]);
    // printf("%c\n", ascii[BQ]);
    // printf("%c\n", ascii[BK]);

    return 0;
}