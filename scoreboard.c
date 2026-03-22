/* scoreboard.c — §8  Plain Struct (central number store)
   Tracks running match numbers only. No pointers to other DS.
   main.c holds all 7 DS and calls scoreboard functions after each ball.
   ══════════════════════════════════════════════════════════════════ */
#include "scoreboard.h"
#include <stdio.h>
#include <string.h>

#ifndef C_RESET
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[31m"
#define C_CYAN    "\033[36m"
#define C_YELLOW  "\033[33m"
#define C_BGREEN  "\033[92m"
#define C_BYELLOW "\033[93m"
#define C_BCYAN   "\033[96m"
#endif

/* ── core operations ─────────────────────────────────────────── */

void initScoreboard(Scoreboard *sb, const char *team,
                    const char *opp, int innings, int target)
{
    strncpy(sb->team,     team, 49); sb->team[49]     = '\0';
    strncpy(sb->opponent, opp,  49); sb->opponent[49] = '\0';
    sb->innings        = innings;
    sb->total_runs     = 0;
    sb->wickets        = 0;
    sb->overs          = 0;
    sb->balls_this_over= 0;
    sb->extras         = 0;
    sb->target         = target;
    sb->last_ball[0]   = '\0';
}

void addRuns(Scoreboard *sb, int runs)   { sb->total_runs += runs; }
void addExtra(Scoreboard *sb)            { sb->extras++;  sb->total_runs++; }
void addWicket(Scoreboard *sb)           { sb->wickets++; }
void legalBallBowled(Scoreboard *sb)     { sb->balls_this_over++; }
void completeOver(Scoreboard *sb)        { sb->overs++; sb->balls_this_over = 0; }
void setLastBall(Scoreboard *sb, const char *desc)
{
    strncpy(sb->last_ball, desc, 39); sb->last_ball[39] = '\0';
}

void displayScoreboard(Scoreboard *sb)
{
    /* overs display: e.g. 3.4 */
    float overs_f = sb->overs + sb->balls_this_over / 10.0f;

    /* run rate */
    float rr = (overs_f > 0) ? sb->total_runs / overs_f : 0.0f;

    printf(C_BCYAN C_BOLD
           "\n  ╔══════════════════════════════════════════════╗\n"
           "  ║  INNINGS %d  %-12s  vs  %-12s  ║\n"
           "  ╠══════════════════════════════════════════════╣\n"
           C_RESET, sb->innings, sb->team, sb->opponent);

    printf(C_BGREEN C_BOLD
           "  ║  %d/%d  (%.1f ov)   RR: %.2f" C_RESET,
           sb->total_runs, sb->wickets, overs_f, rr);

    if (sb->target > 0) {
        int need = sb->target - sb->total_runs;
        printf(C_YELLOW "   Target: %d   Need: %d" C_RESET, sb->target, need);
    }

    printf(C_BCYAN C_BOLD
           "\n  ╠══════════════════════════════════════════════╣\n"
           "  ║  Extras: %-3d   Last ball: %-20s║\n"
           "  ╚══════════════════════════════════════════════╝\n" C_RESET,
           sb->extras, sb->last_ball);
}
