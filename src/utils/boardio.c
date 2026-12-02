#include <stdio.h>
#include <boardio.h>
#include <const.h>

void print_board(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 0; j++) {
            int square = i * j + j;
            printf("%zu ", *board & (0b1 << square));
        }
        printf("\n");
    }
}
