/* scorecard.c — §6  Dynamic Stack (linked nodes, one per dismissal)
   Standalone: gcc -DTEST_SCORECARD -o test_scorecard scorecard.c && ./test_scorecard
   ══════════════════════════════════════════════════════════════════ */
#include "scorecard.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef C_RESET
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[31m"
#define C_CYAN    "\033[36m"
#define C_YELLOW  "\033[33m"
#define C_BGREEN  "\033[92m"
#define C_WHITE   "\033[37m"
#endif

/* ── core operations ─────────────────────────────────────────── */

/* push onto top of stack (most recent wicket first when displayed) */
void pushDismissal(ScorecardNode **top, const char *name,
                     int runs, int balls, int fours, int sixes, float sr,
                     const char *how_out, const char *bowler, const char *fielder,
                     int team_score, float over_no, int wicket_no)
{
    ScorecardNode *node = malloc(sizeof(ScorecardNode));
    strncpy(node->name,    name,    49); node->name[49]    = '\0';
    strncpy(node->dismissal_type, how_out, 39); node->dismissal_type[39] = '\0';
    strncpy(node->dismissed_by, bowler, 49); node->dismissed_by[49] = '\0';
    strncpy(node->fielder, fielder, 49); node->fielder[49] = '\0';
    node->runs_scored  = runs;
    node->balls_faced = balls;
    node->fours = fours;
    node->sixes = sixes;
    node->strike_rate = sr;
    node->wicket_number = wicket_no;
    node->fall_of_wicket_score = team_score;
    node->fall_of_wicket_over = over_no;
    node->next  = *top;  /* push: new node points to old top */
    *top = node;
}

int countWickets(ScorecardNode *top)
{
    int n = 0;
    while (top) { n++; top = top->next; }
    return n;
}

void displayScorecard(ScorecardNode *top)
{
    printf(C_CYAN C_BOLD
           "\n╔═══════════════════════════════════════════════════════════════╗\n"
           "║                    BATTING SCORECARD                         ║\n"
           "╚═══════════════════════════════════════════════════════════════╝\n"
           C_RESET);
    if (!top) { printf("  No wickets fallen yet.\n"); return; }

    /* collect into array to print in order (1st wicket first) */
    ScorecardNode *arr[11]; int n = 0;
    ScorecardNode *cur = top;
    while (cur && n < 11) { arr[n++] = cur; cur = cur->next; }

    printf(C_BOLD"  %-3s %-22s %5s %5s %3s %3s %6s  Dismissal\n"C_RESET,
           "Wkt","Name","Runs","Balls","4s","6s","SR");
    /* print in falling order: arr[n-1] is first wicket */
    for (int i = n-1; i >= 0; i--) {
        ScorecardNode *s = arr[i];
        if (strcmp(s->dismissal_type,"Bowled") == 0){
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  b %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->dismissed_by);
            printf("       "C_WHITE"FOW: %d/%d (%.1f ov)\n"C_RESET,
                s->fall_of_wicket_score, s->wicket_number, s->fall_of_wicket_over);
        }
        else if (strcmp(s->dismissal_type,"Caught") == 0){
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  c %s b %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->fielder, s->dismissed_by);
            printf("       "C_WHITE"FOW: %d/%d (%.1f ov)\n"C_RESET,
                s->fall_of_wicket_score, s->wicket_number, s->fall_of_wicket_over);
        }
        else if (strcmp(s->dismissal_type,"LBW") == 0){
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  lbw %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->dismissed_by);
            printf("       "C_WHITE"FOW: %d/%d (%.1f ov)\n"C_RESET,
                s->fall_of_wicket_score, s->wicket_number, s->fall_of_wicket_over);
        }
        else if (strcmp(s->dismissal_type,"RunOut") == 0){
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  Run Out %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->fielder);
            printf("       "C_WHITE"FOW: %d/%d (%.1f ov)\n"C_RESET,
                s->fall_of_wicket_score, s->wicket_number, s->fall_of_wicket_over);
        }
        else if (strcmp(s->dismissal_type,"Stumped") == 0){
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  st %s b %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->fielder, s->dismissed_by); /* usually fielder is WK, bowler is dismissed_by */
            printf("       "C_WHITE"FOW: %d/%d (%.1f ov)\n"C_RESET,
                s->fall_of_wicket_score, s->wicket_number, s->fall_of_wicket_over);
        }
        else {
            printf("  %-3d %-22s %5d %5d %3d %3d %6.1f  %s\n",
                s->wicket_number, s->name,
                s->runs_scored, s->balls_faced, s->fours, s->sixes,
                s->strike_rate, s->dismissal_type);
        }
    }
    printf("\n  Most recent dismissal (stack TOP): "C_RED"%s — %d(%d)\n"C_RESET,
           top->name, top->runs_scored, top->balls_faced);
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_SCORECARD
static ScorecardNode *top = NULL;

int main(void)
{
    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §6  SCORECARD TEST MENU     │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display scorecard\n"
               "  2. Add dismissal\n"
               "  3. Count wickets\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayScorecard(top); break;
        case 2: {
            char name[50], how[40];
            int runs, balls;
            printf("Name: ");    fgets(name, 50, stdin); name[strcspn(name,"\n")] = 0;
            printf("Runs: ");    scanf("%d", &runs); getchar();
            printf("Balls: ");   scanf("%d", &balls); getchar();
            printf("How out: "); fgets(how, 40, stdin); how[strcspn(how,"\n")] = 0;
            pushDismissal(&top, name, runs, balls, how);
            printf(C_BGREEN "Dismissal recorded.\n" C_RESET);
            break;
        }
        case 3:
            printf(C_CYAN "Wickets fallen: %d\n" C_RESET, countWickets(top));
            break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_SCORECARD */
