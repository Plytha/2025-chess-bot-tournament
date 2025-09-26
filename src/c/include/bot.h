#ifndef BOT_HEADER_
#define BOT_HEADER_

#include "chessapi.h"

typedef struct bot 
{
    Board* board;
    Move* moves;
} bot_t;

bot_t bot_create();
void bot_take_turn(bot_t* bot);


#endif