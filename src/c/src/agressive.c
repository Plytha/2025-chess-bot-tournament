// Example C bot using the Chess API

#include "chessapi.h"
#include <stdlib.h>
#include "bot.h"
#include "agressive.h"

bot_t bot_create()
{
    bot_t bot = { 
        .board = NULL,
        .moves = NULL
    };

    return bot;
}

int find_first_capture(Move* legal_moves, Move* played_move, int len_moves)
{

    for (int i_legal = 0 ; i_legal < len_moves ; i_legal++)
    {
        if (legal_moves[i_legal].capture)
        {
            *played_move = legal_moves[i_legal];
            return 0;
        }
    }
    return -1;
}

int find_best_capture(Board* board, Move* legal_moves, Move* played_move, int len_moves)
{
    int best_cost = 0;
    int best_idx = -1;
    for (int i_legal = 0 ; i_legal < len_moves ; i_legal++)
    {
        if (legal_moves[i_legal].capture)
        {
            int piece_cost = 0;
            PieceType captured_piece = chess_get_piece_from_bitboard(board, legal_moves[i_legal].to);
            switch(captured_piece)
            {
                case PAWN:
                    piece_cost = pawn_cost;
                    break;
                case KNIGHT:
                case BISHOP:
                    piece_cost = bishop_cost;
                    break;
                case ROOK:
                    piece_cost = rook_cost;
                    break;
                case QUEEN:
                    piece_cost = queen_cost;
                    break;
                case KING:
                    piece_cost = king_cost;
                    break;
                default:
                    piece_cost = 0;
                    break;

            }

            if (piece_cost > best_cost)
            {
                best_cost = piece_cost;
                best_idx = i_legal;
            }
        }
    }

    if (best_idx != -1)
    {
        *played_move = legal_moves[best_idx];
        return 0;
    }

    return -1;
}

void bot_take_turn(bot_t* this)
{
    this->board = chess_get_board();
    int len_moves = 0;
    this->moves = chess_get_legal_moves(this->board, &len_moves);

    Move move = {0};

    if (-1 == find_best_capture(this->board, this->moves, &move, len_moves))
    {
        chess_push(this->moves[rand() % len_moves]);
    }
    else
    {
        chess_push(move);
    }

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

}