#include "stdlib.h"
#include "assert.h"

#include "core/type.h"
#include "core/move.h"
#include "core/bitop.h"
#include "core/position.h"


void position_put(Position *position, Square square, uint8_t code) {
    assert(A8 <= square && square <= H1);
    assert(position->squares[square] == NO_PIECE);

    uint8_t piece = code_piece(code);
    uint8_t color = code_color(code);
    assert(piece != NO_PIECE);

    position->pieces[piece] = bit_set(position->pieces[piece], square);
    position->colors[color] = bit_set(position->colors[color], square);
    position->squares[square] = code;
}


uint8_t position_pop(Position *position, Square square) {
    assert(A8 <= square && square <= H1);
    assert(position->squares[square] != NO_PIECE);

    uint8_t code = position->squares[square];
    uint8_t piece = code_piece(code);
    uint8_t color = code_color(code);

    position->pieces[piece] = bit_clr(position->pieces[piece], square);
    position->colors[color] = bit_clr(position->colors[color], square);
    position->squares[square] = NO_PIECE;

    return code;
}


static inline void position_ordinary(
    Position *position,
    Square    source,
    Square    target,
    uint8_t   code_source,
    uint8_t   piece_target
) {
    if (piece_target != NO_PIECE)
        position_pop(position, target);

    position_pop(position, source);
    position_put(position, target, code_source);
}

static inline void position_castling(
    Position *position, 
    Square    source, 
    Square    target,
    uint8_t   code_source,
    uint8_t   color_source
) {
    int kingside = target > source;
    
    uint8_t castling = 0b1 << (kingside + (color_source << 1));  // Castling right (KQkq) bit index: 2*color + kingside
    assert((position->castling & castling) != 0);
        
    uint8_t code_rook = code_encode(ROOK, color_source);
    Square source_rook = (kingside) ? source + 3 : source - 4;
    Square target_rook = (kingside) ? source + 1 : source - 1;
    assert(position->squares[source_rook] == code_rook);
    
    Bitboard occupied = position->colors[BLACK] | position->colors[WHITE];
    Bitboard path     = (kingside ? 0b01100000ULL : 0b00001110ULL) << rank(source) * 8;
    assert((occupied & path) == 0);
    
    position_pop(position, source);
    position_pop(position, source_rook);
    position_put(position, target,      code_source);
    position_put(position, target_rook, code_rook);
}

static inline void position_enpassant(
    Position *position, 
    Square    source, 
    Square    target,
    uint8_t   code_source,
    uint8_t   color_source
) {
    Square target_pawn = (color_source == WHITE) ? target + 8 : target - 8;
    assert(position->squares[target_pawn] == code_encode(PAWN, color_source ^ 0b1));

    position_pop(position, target_pawn);
    position_pop(position, source);
    position_put(position, target, code_source);
}

static inline void position_promotion(
    Position *position,
    Square    source,
    Square    target,
    uint8_t   color_source,
    uint8_t   piece_target,
    uint8_t   promotion
) {
    if (piece_target != NO_PIECE)
        position_pop(position, target);

    uint8_t code_promotion = code_encode(promotion + KNIGHT, color_source);

    position_pop(position, source);
    position_put(position, target, code_promotion);
}


static const uint8_t castling_mask[64] = {
    [A8] = CASTLE_BQ,
    [E8] = CASTLE_BQ | CASTLE_BK,
    [H8] = CASTLE_BK,
    [A1] = CASTLE_WQ,
    [E1] = CASTLE_WQ | CASTLE_WK,
    [H1] = CASTLE_WK,
};

static inline void position_update_meta(
    Position *position,
    Square    source,
    Square    target,
    uint8_t   piece_source,
    uint8_t   piece_target
) {
    position->en_passant = (piece_source == PAWN && abs(target - source) == 16)  // doule pawn move
        ? (source + target) >> 1
        : NO_SQUARE;

    position->castling &= ~(castling_mask[source] | castling_mask[target]);

    position->full_moves += (position->side == BLACK);
    position->half_moves = (piece_source == PAWN || piece_target != NO_PIECE)  // pawn move or capture
        ? 0
        : position->half_moves + 1;

    position->side = !position->side;
}


void position_move(Position *position, Move move) {
    Square source = move_source(move);
    Square target = move_target(move);
    uint8_t type = move_type(move);
    uint8_t promotion = move_promotion(move);
    assert(target != source);

    uint8_t code_source = position->squares[source];
    uint8_t piece_source = code_piece(code_source);
    uint8_t color_source = code_color(code_source);
    
    uint8_t code_target = position->squares[target];
    uint8_t piece_target = code_piece(code_target);
    uint8_t color_target = code_color(code_target);

    assert(piece_source != NO_PIECE);
    assert(piece_target != KING);
    assert(color_source == position->side);
    assert(piece_target == NO_PIECE || color_source != color_target);

    switch (type) {
        case MOVE_ORDINARY:
            position_ordinary(position, source, target, code_source, piece_target);
            break;

        case MOVE_CASTLING:
            assert(piece_source == KING);
            assert(source == ((color_source == BLACK) ? E8 : E1));
            assert(abs(target - source) == 2);
            position_castling(position, source, target, code_source, color_source);
            break;

        case MOVE_ENPASSANT:
            assert(target == position->en_passant);
            assert(piece_source == PAWN);
            assert(piece_target == NO_PIECE);
            assert(rank(target) == ((color_source == BLACK) ? RANK_3 : RANK_6));
            position_enpassant(position, source, target, code_source, color_source);
            break;

        case MOVE_PROMOTION:
            assert(piece_source == PAWN);
            assert(rank(source) == ((color_source == BLACK) ? RANK_2 : RANK_7));
            assert(rank(target) == ((color_source == BLACK) ? RANK_1 : RANK_8));
            position_promotion(position, source, target, color_source, piece_target, promotion);
            break;

        default:
            assert(0 && "Invalid move type");
            break;
    }

    position_update_meta(position, source, target, piece_source, piece_target);
}

// void position_undo(Position *position, Move move) {

// }
