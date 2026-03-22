/* match_history.c — §2  Doubly Linked List
   Standalone: gcc -DTEST_MATCH -o test_match match_history.c && ./test_match
   ══════════════════════════════════════════════════════════════════ */
#include "match_history.h"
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
#define C_GREEN   "\033[32m"
#endif

/* ── core operations ─────────────────────────────────────────── */

void appendMatch(MatchNode **head, const char *opp,
                 int our, int their, const char *result,
                 const char *fmt, const char *date, const char *venue)
{
    MatchNode *m = malloc(sizeof(MatchNode));
    strncpy(m->opponent,   opp,    49); m->opponent[49]  = '\0';
    strncpy(m->result,     result,  5); m->result[5]     = '\0';
    strncpy(m->format,     fmt,     3); m->format[3]     = '\0';
    strncpy(m->date,       date,   11); m->date[11]      = '\0';
    strncpy(m->venue,      venue,  59); m->venue[59]     = '\0';
    m->our_score   = our;
    m->their_score = their;
    m->prev = m->next = NULL;

    if (!*head) { *head = m; return; }
    MatchNode *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = m;
    m->prev   = cur;
}

MatchNode *prevMatch(MatchNode *cur) { return cur ? cur->prev : NULL; }
MatchNode *nextMatch(MatchNode *cur) { return cur ? cur->next : NULL; }

void displayMatch(MatchNode *m, const char *our_team)
{
    if (!m) { printf(C_RED "No match to display.\n" C_RESET); return; }
    const char *col = (m->result[0] == 'W') ? "\033[92m" : "\033[31m";
    const char *tname = our_team ? our_team : "Us";
    printf(C_CYAN C_BOLD
           "\n  ┌──────────────────────────────────────────────┐\n"
           "  │  vs %-10s  [%s]  %s\n"
           "  │  Venue : %s\n"
           "  │  Score : %s %d  vs  %s %d\n"
           "  │  Result: %s%s" C_RESET C_CYAN C_BOLD "\n"
           "  └──────────────────────────────────────────────┘\n" C_RESET,
           m->opponent, m->format, m->date,
           m->venue, tname, m->our_score, m->opponent, m->their_score,
           col, m->result);
}

void displayAllMatches(MatchNode *head, const char *our_team)
{
    if (!head) { printf(C_RED "No match history.\n" C_RESET); return; }
    while (head) { displayMatch(head, our_team); head = head->next; }
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_MATCH
static MatchNode *history = NULL;

int main(void)
{
    appendMatch(&history, "Australia", 287, 243, "Win",  "ODI", "2024-01-15", "MCG Melbourne");
    appendMatch(&history, "England",   210, 214, "Loss", "ODI", "2024-03-22", "Lords London");
    appendMatch(&history, "India",     298, 276, "Win",  "T20", "2024-06-10", "Colombo RPS");

    MatchNode *cur = history;
    while (cur->next) cur = cur->next; /* start at latest */

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §2  MATCH HISTORY MENU      │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Show current match\n"
               "  2. Next match →\n"
               "  3. Previous match ←\n"
               "  4. Show all matches\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayMatch(cur, "Sri Lanka"); break;
        case 2:
            if (cur->next) cur = cur->next;
            else printf(C_RED "No newer match.\n" C_RESET);
            break;
        case 3:
            if (cur->prev) cur = cur->prev;
            else printf(C_RED "No older match.\n" C_RESET);
            break;
        case 4: displayAllMatches(history, "Sri Lanka"); break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_MATCH */
