#include "rules.h"

static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},     /* rows */
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},     /* columns */
    {0, 4, 8}, {2, 4, 6}                 /* diagonals */
};

int rules_win_line(const board_t *b, int line[3])
{
    for (int i = 0; i < 8; i++) {
        cell_t a = b->c[LINES[i][0]];
        if (a != EMPTY && a == b->c[LINES[i][1]] && a == b->c[LINES[i][2]]) {
            if (line) { line[0] = LINES[i][0]; line[1] = LINES[i][1]; line[2] = LINES[i][2]; }
            return 1;
        }
    }
    return 0;
}

cell_t rules_winner(const board_t *b)
{
    int line[3];
    return rules_win_line(b, line) ? b->c[line[0]] : EMPTY;
}

bool rules_full(const board_t *b)
{
    for (int i = 0; i < 9; i++)
        if (b->c[i] == EMPTY) return false;
    return true;
}
