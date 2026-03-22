/* cricket.h — Umbrella header for the Cricket DSA Project
   Includes every section's mini-header in order.
   Each .c file includes only its own mini-header for standalone tests,
   or includes this file when the full system is needed (main.c).
   ══════════════════════════════════════════════════════════════════ */
#ifndef CRICKET_H
#define CRICKET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── ANSI colour codes ─────────────────────────────────────────── */
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[31m"
#define C_GREEN   "\033[32m"
#define C_YELLOW  "\033[33m"
#define C_BLUE    "\033[34m"
#define C_MAGENTA "\033[35m"
#define C_CYAN    "\033[36m"
#define C_WHITE   "\033[37m"
#define C_BGREEN  "\033[92m"
#define C_BYELLOW "\033[93m"
#define C_BCYAN   "\033[96m"

/* ── Section headers (each defines its own struct + prototypes) ── */
#include "squad.h"          /* §1  Singly Linked List      */
#include "match_history.h"  /* §2  Doubly Linked List      */
#include "playing11.h"      /* §3  Singly Linked List      */
#include "batsmen.h"        /* §4  Circular Singly LL      */
#include "bowler.h"         /* §5  Stack (array)           */
#include "scorecard.h"      /* §6  Dynamic Stack (linked)  */
#include "over_timeline.h"  /* §7  Singly Linked List      */
#include "scoreboard.h"     /* §8  Plain struct            */

#endif /* CRICKET_H */
