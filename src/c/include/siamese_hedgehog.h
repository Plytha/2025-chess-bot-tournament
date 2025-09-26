#ifndef SIAMESE_HEDGEHOG_H_
#define SIAMESE_HEDGEHOG_H_ 

#include "chessapi.h"

volatile int turn_counter = 0;

Move opening_black[] = {
    {
        .from = (1ul << 48),
        .to = (1ul << 32),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 49),
        .to = (1ul << 33),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 50),
        .to = (1ul << 34),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 51),
        .to = (1ul << 35),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 52),
        .to = (1ul << 36),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 53),
        .to = (1ul << 37),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 54),
        .to = (1ul << 38),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 55),
        .to = (1ul << 39),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    }
};

Move opening_white[] = {
    {
        .from = (1ul << 8),
        .to = (1ul << 24),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 9),
        .to = (1ul << 25),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 10),
        .to = (1ul << 26),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 11),
        .to = (1ul << 27),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 12),
        .to = (1ul << 28),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 13),
        .to = (1ul << 29),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 14),
        .to = (1ul << 30),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    },
    {
        .from = (1ul << 15),
        .to = (1ul << 31),
        .capture = 0,
        .promotion = 0,
        .castle= 0
    }
};

#endif