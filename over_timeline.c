/* over_timeline.c — §7  Singly Linked List (one node per over)
   Standalone: gcc -DTEST_TIMELINE -o test_timeline over_timeline.c && ./test_timeline
   ══════════════════════════════════════════════════════════════════ */
#include "over_timeline.h"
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
#endif

/* ── core operations ─────────────────────────────────────────── */

void appendOver(OverNode **head, int over_num,
                const char *bowler, int runs, int wickets)
{
    OverNode *o = malloc(sizeof(OverNode));
    o->over_num = over_num;
    o->runs     = runs;
    o->wickets  = wickets;
    strncpy(o->bowler, bowler, 49); o->bowler[49] = '\0';
    o->next = NULL;

    if (!*head) { *head = o; return; }
    OverNode *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = o;
}

OverNode *mostExpensive(OverNode *head)
{
    if (!head) return NULL;
    OverNode *best = head;
    while (head) {
        if (head->runs > best->runs) best = head;
        head = head->next;
    }
    return best;
}

void displayTimeline(OverNode *head)
{
    printf(C_CYAN C_BOLD
           "\n╔══════════════════════════════════════════════════════╗\n"
           "║                  OVER TIMELINE                      ║\n"
           "╚══════════════════════════════════════════════════════╝\n"
           C_RESET);
    printf(C_BOLD "  %-5s  %-22s  %5s  %5s\n" C_RESET,
           "Over", "Bowler", "Runs", "Wkts");
    printf("  %-5s  %-22s  %5s  %5s\n",
           "─────", "──────────────────────", "─────", "─────");
    while (head) {
        printf("  %-5d  %-22s  %5d  %5d\n",
               head->over_num, head->bowler, head->runs, head->wickets);
        head = head->next;
    }
    printf("\n");
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_TIMELINE
static OverNode *timeline = NULL;

int main(void)
{
    /* seed a few overs */
    appendOver(&timeline, 1, "M. Pathirana", 8,  0);
    appendOver(&timeline, 2, "D. Chameera",  4,  1);
    appendOver(&timeline, 3, "M. Pathirana", 12, 0);
    appendOver(&timeline, 4, "W. Hasaranga", 6,  2);

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §7  TIMELINE TEST MENU      │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display full timeline\n"
               "  2. Add a completed over\n"
               "  3. Most expensive over\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayTimeline(timeline); break;
        case 2: {
            char bowler[50]; int over, runs, wkts;
            printf("Over#: ");   scanf("%d", &over); getchar();
            printf("Bowler: ");  fgets(bowler, 50, stdin); bowler[strcspn(bowler,"\n")] = 0;
            printf("Runs: ");    scanf("%d", &runs); getchar();
            printf("Wickets: "); scanf("%d", &wkts); getchar();
            appendOver(&timeline, over, bowler, runs, wkts);
            printf(C_BGREEN "Over appended.\n" C_RESET);
            break;
        }
        case 3: {
            OverNode *m = mostExpensive(timeline);
            if (m) printf(C_YELLOW "Most expensive: Over %d — %s (%d runs)\n" C_RESET,
                          m->over_num, m->bowler, m->runs);
            break;
        }
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_TIMELINE */
