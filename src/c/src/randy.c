// Example C bot using the Chess API

#include "chessapi.h"
#include <stdlib.h>
#include "bot.h"


bot_t bot_create()
{
    bot_t bot = { 
        .board = NULL,
        .moves = NULL
    };

    return bot;
}

void bot_take_turn(bot_t* this)
{
    this->board = chess_get_board();
    int len_moves = 0;
    this->moves = chess_get_legal_moves(this->board, &len_moves);

    chess_push(this->moves[rand() % len_moves]);

    free(this->moves);

    chess_free_board(this->board);

    chess_done();
}

int main(int argc, char *argv[]) {

    bot_t bot = bot_create();

    for (int i = 0 ; i < 500 ; i++)
    {
        bot_take_turn(&bot);
    }

    
    /*
    for (int i = 0; i < 500; i++) {
        // at the start of our turn, get the board
        Board *board = chess_get_board();
        // find all legal moves for the position
        int len_moves;
        Move *moves = chess_get_legal_moves(board, &len_moves);
        // play one at random
        chess_push(moves[rand() % len_moves]);
        // cleanup
        free(moves);
        chess_free_board(board);
        // end our turn
        chess_done();
    }
    */
}