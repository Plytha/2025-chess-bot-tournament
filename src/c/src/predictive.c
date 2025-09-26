// Example C bot using the Chess API

#include "chessapi.h"
#include <stdio.h>
#include <stdlib.h>
#include "bot.h"
#include "predictive.h"

volatile int moves_explored = 0;
volatile int turn_counter = 0;
FILE* logs;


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

int eval_capture(PieceType captured_piece, int opponent_turn)
{
    int piece_cost = 0;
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
    return piece_cost;
}

int find_best_move_rec(Board* board, Move* legal_moves, Move* made_move, int len_moves, int opponent_turn, int depth)
{
    if (depth == 0 || len_moves == 0)
    {
        return 0;
    }

    int best_move_idx = -1;
    int best_move_cost = 0;

    for (int i = 0 ; i < len_moves ; i++)
    {
        Board* new_board = chess_clone_board(board);
        Move opponent_move = {0};
        chess_make_move(new_board, legal_moves[i]);
        moves_explored++;
        int new_legal_moves_len = 0;
        Move* new_legal_moves = chess_get_legal_moves(new_board, &new_legal_moves_len);
        int piece_cost = find_best_move_rec(new_board, new_legal_moves, &opponent_move, new_legal_moves_len, opponent_turn^0b1, depth-1);

        free(new_legal_moves);
        chess_free_board(new_board);

        if (legal_moves[i].capture)
        {
            PieceType captured_piece = chess_get_piece_from_bitboard(board, legal_moves[i].to);
            
            piece_cost += eval_capture(captured_piece, opponent_turn);
        }

        if (best_move_idx == -1 || piece_cost > best_move_cost)
        {
            best_move_idx = i;
            best_move_cost = piece_cost;
        }
    }

    if (best_move_idx == -1)
    {
        *made_move = legal_moves[rand() % len_moves];
    }
    else
    {
        *made_move = legal_moves[best_move_idx];
    }

    return -best_move_cost;
}

void bot_take_turn(bot_t* this)
{

    const int depth = 4;

    this->board = chess_get_board();
    int len_moves = 0;
    this->moves = chess_get_legal_moves(this->board, &len_moves);

    Move move = {0};

    moves_explored = 0;
    find_best_move_rec(this->board, this->moves, &move, len_moves, 0, depth);

    turn_counter++;
    chess_push(move);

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