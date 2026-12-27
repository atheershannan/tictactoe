/* T-2: rules and hint unit tests, run on the PC (VM). */
#include <stdio.h>
#include <string.h>
#include "../rules.h"
#include "../ai.h"

static int fails;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok:   %s\n", msg); } while (0)

static board_t make(const char *s)   /* "XO.X....." row by row */
{
    board_t b;
    memset(&b, 0, sizeof b);
    for (int i = 0; i < 9; i++) b.c[i] = s[i] == 'X' ? X : s[i] == 'O' ? O : EMPTY;
    return b;
}

static long games, losses;

static void play(board_t *b, cell_t to_move, cell_t hint_side)
{
    cell_t w = rules_winner(b);
    if (w != EMPTY || rules_full(b)) {
        games++;
        if (w == rules_other(hint_side)) losses++;
        return;
    }
    if (to_move == hint_side) {
        int m = ai_best_move(b, to_move);
        b->c[m] = to_move;
        play(b, rules_other(to_move), hint_side);
        b->c[m] = EMPTY;
    } else {
        for (int i = 0; i < 9; i++) {
            if (b->c[i] != EMPTY) continue;
            b->c[i] = to_move;
            play(b, rules_other(to_move), hint_side);
            b->c[i] = EMPTY;
        }
    }
}

int main(void)
{
    board_t b;

    /* rules */
    b = make("XXX......"); CHECK(rules_winner(&b) == X, "row win detected");
    b = make("O..O..O.."); CHECK(rules_winner(&b) == O, "column win detected");
    b = make("X...X...X"); CHECK(rules_winner(&b) == X, "diagonal win detected");
    b = make("XOXXOOOXX"); CHECK(rules_winner(&b) == EMPTY && rules_full(&b), "draw: full, no winner");
    b = make("........."); CHECK(!rules_full(&b), "empty board not full");

    /* hint */
    b = make("XX.OO...."); CHECK(ai_best_move(&b, X) == 2, "X takes the win at square 3");
    b = make("XX.O.....");  CHECK(ai_best_move(&b, O) == 2, "O blocks X at square 3");
    b = make("........."); CHECK(ai_best_move(&b, X) == 0, "empty board: deterministic (square 1)");
    b = make("XXXOO...."); CHECK(ai_best_move(&b, O) == -1, "no hint after the game is won");

    /* exhaustive: the hint side never loses, as X and as O */
    memset(&b, 0, sizeof b); games = losses = 0;
    play(&b, X, X);
    printf("hint plays X: %ld games, %ld lost\n", games, losses);
    CHECK(losses == 0, "hint as X never loses");

    memset(&b, 0, sizeof b); games = losses = 0;
    play(&b, X, O);
    printf("hint plays O: %ld games, %ld lost\n", games, losses);
    CHECK(losses == 0, "hint as O never loses");

    printf("\n%s (%d failed)\n", fails ? "T-2 FAILED" : "T-2 PASSED", fails);
    return fails ? 1 : 0;
}
