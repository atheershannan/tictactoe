#include <string.h>
#include "game_fsm.h"
#include "ai.h"

#define SQUARES   0x1FF
#define HINT_BIT  (1u << 9)
#define NEW_BIT   (1u << 10)

static uint16_t confirmed_mask(const board_t *b)
{
    uint16_t m = 0;
    for (int i = 0; i < 9; i++)
        if (b->c[i] != EMPTY) m |= 1u << i;
    return m;
}

static int bit_count(uint16_t m)
{
    int n = 0;
    while (m) { n += m & 1; m >>= 1; }
    return n;
}

static int lowest_bit(uint16_t m)
{
    for (int i = 0; i < 16; i++)
        if (m & (1u << i)) return i;
    return -1;
}

void fsm_init(fsm_t *f)
{
    memset(f, 0, sizeof *f);
    f->state = ST_WAITING;
    f->board.turn = X;          /* FR-8: X first */
    f->pending = -1;
    f->hint = -1;
}

/* Compare the board with the confirmed moves and pick the state (state table, PDR 5). */
static void classify(fsm_t *f, uint32_t now)
{
    uint16_t conf    = confirmed_mask(&f->board);
    uint16_t added   = f->occ & ~conf;     /* new pieces */
    uint16_t missing = conf & ~f->occ;     /* confirmed pieces lifted */

    if (missing || bit_count(added) >= 2) {            /* FR-5 */
        f->state = ST_ERROR;
        f->error_mask = missing | added;
        f->pending = -1;
    } else if (added) {                                /* FR-2: one new piece */
        int sq = lowest_bit(added);
        if (f->state != ST_PENDING || f->pending != sq) {
            f->state = ST_PENDING;
            f->pending = sq;
            f->pending_since = now;
        }
        f->error_mask = 0;
    } else {                                           /* FR-4: back to the confirmed board */
        f->state = ST_WAITING;
        f->pending = -1;
        f->error_mask = 0;
    }
}

void fsm_on_inputs(fsm_t *f, uint16_t inputs, uint32_t now)
{
    uint16_t pressed = inputs & ~f->prev_inputs;
    f->prev_inputs = inputs;
    f->occ = inputs & SQUARES;

    /* FR-8: NEW GAME with an empty board, in any state */
    if ((pressed & NEW_BIT) && f->occ == 0) {
        fsm_init(f);
        f->prev_inputs = inputs;
        return;
    }

    if (f->state == ST_GAMEOVER)                       /* FR-7: ignore pieces */
        return;

    classify(f, now);

    /* FR-6: HINT while waiting or pending */
    if ((pressed & HINT_BIT) && (f->state == ST_WAITING || f->state == ST_PENDING)) {
        f->hint = ai_best_move(&f->board, f->board.turn);
        f->hint_until = now + FSM_HINT_MS;
    }
}

void fsm_on_tick(fsm_t *f, uint32_t now)
{
    if (f->hint >= 0 && (int32_t)(now - f->hint_until) >= 0)
        f->hint = -1;

    if (f->state != ST_PENDING || now - f->pending_since < FSM_CONFIRM_MS)
        return;

    /* FR-3: confirm the move and pass the turn */
    f->board.c[f->pending] = f->board.turn;
    f->board.turn = rules_other(f->board.turn);
    f->pending = -1;
    f->hint = -1;

    if (rules_win_line(&f->board, f->win_line)) {      /* FR-7 */
        f->winner = f->board.c[f->win_line[0]];
        f->state = ST_GAMEOVER;
    } else if (rules_full(&f->board)) {
        f->winner = EMPTY;
        f->state = ST_GAMEOVER;
    } else {
        f->state = ST_WAITING;
    }
}
