#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "core/type.h"
#include "core/position.h"
#include "core/bitop.h"
#include "utils/boardio.h"


void print_binary(Bitboard board) {
    for (int i = 63; i >= 0; i--) {
        putchar('0' + bit_get(board, i));
    }
    putchar('\n');
}


void print_bitboard(Bitboard board) {
    for (int rank = RANK_8; rank <= RANK_1; rank++) {
        printf("%c   ", '8' - rank);
        for (int file = FILE_A; file <= FILE_H; file++) {
            Square square = rank * 8 + file;
            printf("%d ", bit_get(board, square));
        }
        putchar('\n');
    }
    printf("\n    A B C D E F G H\n");
}

static const uint8_t map_castling[256] = {
    ['K'] = CASTLE_WK,
    ['Q'] = CASTLE_WQ,
    ['k'] = CASTLE_BK,
    ['q'] = CASTLE_BQ,
};

static const uint8_t map_fen_pieces[256] = {
    ['-'] = 0b0000,  // no piece, empty square
    ['p'] = 0b0001,
    ['n'] = 0b0010,
    ['b'] = 0b0011,
    ['r'] = 0b0100,
    ['q'] = 0b0101,
    ['k'] = 0b0110,
    ['P'] = 0b1001,
    ['N'] = 0b1010,
    ['B'] = 0b1011,
    ['R'] = 0b1100,
    ['Q'] = 0b1101,
    ['K'] = 0b1110,
};

static const uint8_t map_fen_spaces[256] = {
    ['1'] = 1,
    ['2'] = 2,
    ['3'] = 3,
    ['4'] = 4,
    ['5'] = 5,
    ['6'] = 6,
    ['7'] = 7,
    ['8'] = 8,
};

static void parse_boards(Bitboard pieces[], Bitboard colors[], uint8_t squares[], const char **fen) {
    Square square = A8;

    while (**fen != ' ' && **fen != '\0') {
        assert(square <= H1);
        unsigned char chr = **fen;
        (*fen)++;
        if (chr == '/') continue;

        if ('1' <= chr && chr <= '8') {
            square += map_fen_spaces[chr];
        } else {
            uint8_t code = map_fen_pieces[chr];
            assert(code != NO_PIECE);
            Bit     color = code >> 3;
            uint8_t piece = code & 0b0111;
            pieces[piece] = bit_set(pieces[piece], square);
            colors[color] = bit_set(colors[color], square);
            squares[square] = code;
            square++;
        }
    }

    assert(square == NO_SQUARE);
    assert(**fen   == ' ');
    (*fen)++;
}

static Bit parse_side(const char **fen) {
    assert(**fen == 'w' || **fen == 'b');
    Bit side = (**fen == 'w');
    (*fen)++;
    assert(**fen == ' ');
    (*fen)++;
    return side;
}

static uint8_t parse_castling(const char **fen) {
    uint8_t castling = 0b0;
    while (**fen != ' ') {
        unsigned char chr = **fen;
        castling |= map_castling[chr];
        (*fen)++;
    }
    assert(**fen == ' ');
    (*fen)++;
    return castling;
}

static Square parse_en_passant(const char **fen) {
    Square en_passant;
    if (**fen == '-') {
        en_passant = NO_SQUARE;
        (*fen)++;
    } else {
        assert('a' <= **fen && **fen <= 'h');
        int file = **fen - 'a';
        (*fen)++;

        assert(**fen == '3' || **fen == '6');
        int rank = '8' - **fen;
        (*fen)++;

        en_passant = rank * 8 + file;
    }
    assert(**fen == ' ');
    (*fen)++;
    return en_passant;
}

static uint8_t parse_half_moves(const char **fen) {
    assert('0' <= **fen && **fen <= '9');
    char *end;
    long half_moves = strtol(*fen, &end, 10);

    assert(end != *fen);  // no value was parsed
    assert(0 <= half_moves && half_moves <= UINT8_MAX);

    *fen = end;
    assert(**fen == ' ');
    (*fen)++;
    return (uint8_t)half_moves;
}

static uint16_t parse_full_moves(const char **fen) {
    assert('0' <= **fen && **fen <= '9');
    char *end;
    long full_moves = strtol(*fen, &end, 10);
    
    assert(end != *fen);  // no value was parsed
    assert(1 <= full_moves && full_moves <= UINT16_MAX);

    *fen = end;
    assert(**fen == '\0');
    return (uint16_t)full_moves;
}

// "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";  // 57 long
Position parse_fen(const char fen[]) {
    Position position = {0};
    
    parse_boards(
        position.pieces, 
        position.colors, 
        position.squares, 
        &fen
    );
    position.side       = parse_side(&fen);
    position.castling   = parse_castling(&fen);
    position.en_passant = parse_en_passant(&fen);
    position.half_moves = parse_half_moves(&fen);
    position.full_moves = parse_full_moves(&fen);

    return position;
}


static const char ascii[] = "-pnbrqk--PNBRQK";

void print_board(const Position *position) {
    for (int rank = RANK_8; rank <= RANK_1; rank++) {
        printf("%c   ", '8' - rank);
        for (int file = FILE_A; file <= FILE_H; file++) {
            Square square = rank * 8 + file;
            printf("%c ", ascii[position->squares[square]]);
        }
        putchar('\n');
    }
    printf("\n    A B C D E F G H\n");
}



// Position position = {
//     .pieces     = ,
//     .colors     = ,
//     .squares    = ,
//     .side       = ,
//     .castling   = ,
//     .en_passant = ,
//     .half_moves = ,
//     .full_moves = ,
// };
