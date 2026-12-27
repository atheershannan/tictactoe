#ifndef RULES_H
#define RULES_H
#include <stdbool.h>

typedef enum { EMPTY = 0, X = 1, O = 2 } cell_t;
typedef struct { cell_t c[9]; cell_t turn; } board_t;   /* confirmed board */

static inline cell_t rules_other(cell_t p) { return p == X ? O : X; }

cell_t rules_winner(const board_t *b);   /* X, O or EMPTY */
bool   rules_full(const board_t *b);
int    rules_win_line(const board_t *b, int line[3]);  /* 1 if a line is found */
#endif
