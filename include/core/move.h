#ifndef CHESS_MOVE_H
#define CHESS_MOVE_H

#include <assert.h>
#include "core/type.h"

// move
// ppxxttttttssssss (16 bits)
// p: Promotion piece (bits 14-15)  *set to zero for non-promotion moves
// x: Move type       (bits 12-13)
// t: Target square   (bits  6-11)
// s: Source square   (bits  0- 5)

// encode
static inline Move move_encode(
    Square source,
    Square target,
    uint8_t type,
    uint8_t promotion
) {
    assert(A8 <= source && source <= H1);
    assert(A8 <= target && target <= H1);
    assert(type      <= MOVE_PROMOTION);
    assert(promotion <= PROMOTION_QUEEN);

    Move move = 0b0;
    move |= source;
    move |= target    << 6;
    move |= type      << 12;
    move |= promotion << 14;

    return move;
}

// field-wise decode
static inline Square move_source(Move move) {
    return  move        & 0b111111;
}

static inline Square move_target(Move move) {
    return (move >>  6) & 0b111111;
}

static inline uint8_t move_type(Move move) {
    return (move >> 12) & 0b11;
}

static inline uint8_t move_promotion(Move move) {
    return (move >> 14) & 0b11;
}

// decode
static inline void move_decode(
    Move move,
    Square *source,
    Square *target,
    uint8_t *type,
    uint8_t *promotion
) {
    *source = move_source(move);
    *target = move_target(move);
    *type = move_type(move);
    *promotion = move_promotion(move);
}

#endif
