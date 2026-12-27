#ifndef GAME_FSM_H
#define GAME_FSM_H
#include <stdint.h>
#include "rules.h"

#define FSM_CONFIRM_MS 1000   /* FR-3: board unchanged for 1 s */
#define FSM_HINT_MS    2000   /* hint stays lit for 2 s */

typedef enum { ST_WAITING, ST_PENDING, ST_ERROR, ST_GAMEOVER } fsm_state_t;

typedef struct {
    fsm_state_t state;
    board_t  board;          /* confirmed moves and whose turn it is */
    uint16_t occ;            /* squares 0-8 occupied now (from the reed switches) */
    uint16_t prev_inputs;    /* to detect button presses */
    int      pending;        /* square of the pending move, -1 if none */
    uint32_t pending_since;  /* ms */
    uint16_t error_mask;     /* squares flashing red */
    int      hint;           /* square lit green, -1 if none */
    uint32_t hint_until;     /* ms */
    cell_t   winner;         /* in ST_GAMEOVER: X, O, or EMPTY for a draw */
    int      win_line[3];
} fsm_t;

void fsm_init(fsm_t *f);
/* inputs as from bio_read(): bits 0-8 squares, 9 HINT, 10 NEW GAME; now in ms */
void fsm_on_inputs(fsm_t *f, uint16_t inputs, uint32_t now);
/* called every 50 ms by the logic thread: confirmation and hint timers */
void fsm_on_tick(fsm_t *f, uint32_t now);
#endif
