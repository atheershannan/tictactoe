/* T-1: move state machine unit tests, run on the PC (VM). */
#include <stdio.h>
#include "../game_fsm.h"

static int fails;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok:   %s\n", msg); } while (0)

#define SQ(n)    (1u << ((n) - 1))      /* squares numbered 1-9 as on the board */
#define HINT     (1u << 9)
#define NEWGAME  (1u << 10)

static fsm_t f;
static uint32_t t;
static uint16_t board_now;              /* pieces on the board now */

static void set(uint16_t squares)  { board_now = squares; fsm_on_inputs(&f, board_now, t); }
static void wait_ms(uint32_t ms)   { for (uint32_t e = 0; e < ms; e += 50) { t += 50; fsm_on_tick(&f, t); } }
static void press(uint16_t button) { fsm_on_inputs(&f, board_now | button, t); t += 100;
                                     fsm_on_inputs(&f, board_now, t); }
static void move(int n)            { set(board_now | SQ(n)); wait_ms(1100); }
static void reset(void)            { fsm_init(&f); t = 0; board_now = 0; }

int main(void)
{
    /* place and confirm */
    reset();
    set(SQ(1));
    CHECK(f.state == ST_PENDING && f.pending == 0, "new piece -> pending");
    wait_ms(500);
    CHECK(f.state == ST_PENDING, "still pending after 0.5 s");
    wait_ms(600);
    CHECK(f.state == ST_WAITING && f.board.c[0] == X && f.board.turn == O, "confirmed after 1 s, turn to O");

    /* cancel */
    reset();
    set(SQ(5)); wait_ms(300); set(0);
    CHECK(f.state == ST_WAITING && f.board.c[4] == EMPTY && f.board.turn == X, "lift pending piece -> cancelled, turn unchanged");

    /* two new pieces */
    reset();
    set(SQ(1) | SQ(2));
    CHECK(f.state == ST_ERROR && f.error_mask == (SQ(1) | SQ(2)), "two new pieces -> error on both");
    set(SQ(1));
    CHECK(f.state == ST_PENDING && f.pending == 0, "remove one -> pending again");
    wait_ms(1100);
    CHECK(f.board.c[0] == X && f.state == ST_WAITING, "then confirmed");

    /* confirmed piece lifted */
    reset();
    move(1);
    set(0);
    CHECK(f.state == ST_ERROR && f.error_mask == SQ(1), "confirmed piece lifted -> error");
    wait_ms(2000);
    CHECK(f.state == ST_ERROR && f.board.c[0] == X, "error stays, nothing confirmed");
    set(SQ(1));
    CHECK(f.state == ST_WAITING && f.error_mask == 0, "piece put back -> error cleared");

    /* win, pieces ignored, NEW GAME */
    reset();
    move(1); move(4); move(2); move(5); move(3);
    CHECK(f.state == ST_GAMEOVER && f.winner == X, "X wins row 1-2-3");
    CHECK(f.win_line[0] == 0 && f.win_line[1] == 1 && f.win_line[2] == 2, "winning line is 1-2-3");
    set(board_now | SQ(9)); wait_ms(1100);
    CHECK(f.state == ST_GAMEOVER && f.board.c[8] == EMPTY, "pieces ignored after the game");
    press(NEWGAME);
    CHECK(f.state == ST_GAMEOVER, "NEW GAME ignored while pieces are on the board");
    set(0); press(NEWGAME);
    CHECK(f.state == ST_WAITING && f.board.turn == X && f.board.c[0] == EMPTY, "empty board + NEW GAME -> new game, X first");

    /* draw */
    reset();
    move(1); move(2); move(3); move(5); move(4); move(6); move(8); move(7); move(9);
    CHECK(f.state == ST_GAMEOVER && f.winner == EMPTY, "full board, no line -> draw");

    /* hint */
    reset();
    press(HINT);
    CHECK(f.hint == 0, "HINT on empty board -> square 1");
    wait_ms(2100);
    CHECK(f.hint == -1, "hint off after 2 s");
    move(1); move(4); move(2);
    press(HINT);
    CHECK(f.hint == 2, "O to play: HINT blocks at square 3");

    printf("\n%s (%d failed)\n", fails ? "T-1 FAILED" : "T-1 PASSED", fails);
    return fails ? 1 : 0;
}
