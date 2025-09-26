// Example C bot using the Chess API

#include "chessapi.h"
#include <stdlib.h>
#include "bot.h"
#include "siamese_hedgehog.h"

bot_t bot_create()
{
    bot_t bot = { 
        .board = NULL,
        .moves = NULL
    };

    return bot;
}

int find_first_valid(Move* opening_moves, Move* legal_moves, Move* played_move, int len_moves)
{
    for (int i_opening = 0 ; i_opening < 8 ; i_opening++)
    {
        for (int i_legal = 0 ; i_legal < len_moves ; i_legal++)
        {
            if (opening_moves[i_opening].from == legal_moves[i_legal].from
            && opening_moves[i_opening].to == legal_moves[i_legal].to
            && opening_moves[i_opening].capture == legal_moves[i_legal].capture
            && opening_moves[i_opening].promotion == legal_moves[i_legal].promotion
            && opening_moves[i_opening].castle == legal_moves[i_legal].castle)
            {
                *played_move = opening_moves[i_opening];
                return 0;
            }
        }
    }
    return -1;
}

void bot_take_turn(bot_t* this)
{
    this->board = chess_get_board();
    int len_moves = 0;
    this->moves = chess_get_legal_moves(this->board, &len_moves);

    if (turn_counter < 10)
    {
        Move move = {0};
        if (chess_is_white_turn(this->board))
        {
            if (-1 != find_first_valid(opening_white, this->moves, &move, len_moves))
            {
                chess_push(move);
            }    
            else
            {
                chess_push(this->moves[0]);
            }
            
        }
        else
        {
            if (-1 != find_first_valid(opening_black, this->moves, &move, len_moves))
            {
                chess_push(move);
            }
            else
            {
                chess_push(this->moves[0]);
            }
        }

    }
    else
    {
        chess_push(this->moves[0]);
    }
    free(this->moves);

    chess_free_board(this->board);

    chess_done();

    turn_counter += 1;
}

int main(int argc, char *argv[]) {
    bot_t bot = bot_create();

    for (int i = 0 ; i < 500 ; i++)
    {
        bot_take_turn(&bot);
    }

}