#ifndef AI_H
#define AI_H
#include "rules.h"

/* Best square 0-8 for 'player' (full minimax, alpha-beta), -1 if none.
 * Win = +10 - depth, loss = -10 + depth; ties go to the lowest square. */
int ai_best_move(const board_t *b, cell_t player);
#endif
