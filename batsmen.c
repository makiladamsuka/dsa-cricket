/* batsmen.c — §4  Circular Singly Linked List (2 batsmen on pitch)
   Standalone: gcc -DTEST_BAT -o test_bat batsmen.c && ./test_bat
   ══════════════════════════════════════════════════════════════════ */
#include "batsmen.h"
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
#define C_BYELLOW "\033[93m"
#endif

/* ── core operations ─────────────────────────────────────────── */

BatsmanNode *makeBatsman(const char *name, int is_striker)
{
    BatsmanNode *b = malloc(sizeof(BatsmanNode));
    strncpy(b->name, name, 49); b->name[49] = '\0';
    b->runs = b->balls = b->fours = b->sixes = 0;
    b->is_striker = is_striker;
    b->next = b; /* point to self until paired */
    return b;
}

/* a = striker (faces first), b = non-striker
   forms a 2-node circular ring: a->next = b, b->next = a */
void initPair(BatsmanNode *a, BatsmanNode *b)
{
    a->is_striker = 1;
    b->is_striker = 0;
    a->next = b;
    b->next = a;
}

/* rotate strike: return the node one step forward in the ring */
BatsmanNode *rotateStrike(BatsmanNode *striker)
{
    striker->is_striker = 0;
    striker->next->is_striker = 1;
    return striker->next;
}

/* record a delivery for the striker */
void recordDelivery(BatsmanNode *striker, int runs)
{
    striker->balls++;
    striker->runs += runs;
    if (runs == 4) striker->fours++;
    if (runs == 6) striker->sixes++;
}

void displayBatsmen(BatsmanNode *striker)
{
    printf(C_CYAN C_BOLD
           "\n  ── Batsmen at Crease ──────────────────────────\n" C_RESET);
    printf(C_BOLD "  %-22s  %4s  %4s  %3s  %3s\n" C_RESET,
           "Name", "Runs", "Balls", "4s", "6s");
    printf("  %-22s  %4s  %4s  %3s  %3s\n",
           "──────────────────────", "────", "─────", "───", "───");

    /* print striker then non-striker */
    BatsmanNode *s = striker;
    BatsmanNode *ns = striker->next;
    printf("  %-22s  %4d  %4d  %3d  %3d  " C_BYELLOW "◀ striker\n" C_RESET,
           s->name, s->runs, s->balls, s->fours, s->sixes);
    printf("  %-22s  %4d  %4d  %3d  %3d\n",
           ns->name, ns->runs, ns->balls, ns->fours, ns->sixes);
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_BAT
int main(void)
{
    BatsmanNode *a = makeBatsman("P. Nissanka", 1);
    BatsmanNode *b = makeBatsman("K. Mendis",   0);
    initPair(a, b);

    BatsmanNode *striker = a;

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §4  BATSMEN TEST MENU       │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display batsmen\n"
               "  2. Record runs (0-6)\n"
               "  3. Rotate strike\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayBatsmen(striker); break;
        case 2: {
            int r; printf("Runs (0-6): "); scanf("%d", &r); getchar();
            recordDelivery(striker, r);
            if (r % 2 != 0) striker = rotateStrike(striker);
            printf(C_BGREEN "Recorded %d run(s).\n" C_RESET, r);
            break;
        }
        case 3:
            striker = rotateStrike(striker);
            printf(C_BGREEN "Strike rotated. Now: %s\n" C_RESET, striker->name);
            break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_BAT */
