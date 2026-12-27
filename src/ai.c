#include "ai.h"

static int minimax(board_t *b, cell_t me, cell_t to_move, int depth, int alpha, int beta)
{
    cell_t w = rules_winner(b);
    if (w == me) return 10 - depth;
    if (w != EMPTY) return depth - 10;
    if (rules_full(b)) return 0;

    int best = (to_move == me) ? -100 : 100;
    for (int i = 0; i < 9; i++) {
        if (b->c[i] != EMPTY) continue;
        b->c[i] = to_move;
        int v = minimax(b, me, rules_other(to_move), depth + 1, alpha, beta);
        b->c[i] = EMPTY;
        if (to_move == me) {
            if (v > best) best = v;
            if (best > alpha) alpha = best;
        } else {
            if (v < best) best = v;
            if (best < beta) beta = best;
        }
        if (alpha >= beta) break;
    }
    return best;
}

int ai_best_move(const board_t *b, cell_t player)
{
    board_t t = *b;
    int best = -100, move = -1;
    if (rules_winner(&t) != EMPTY) return -1;
    for (int i = 0; i < 9; i++) {
        if (t.c[i] != EMPTY) continue;
        t.c[i] = player;
        int v = minimax(&t, player, rules_other(player), 1, -100, 100);
        t.c[i] = EMPTY;
        if (v > best) { best = v; move = i; }   /* strict: lowest square wins ties */
    }
    return move;
}
