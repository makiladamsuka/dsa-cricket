/* playing11.c — §3  Singly Linked List (batting order)
   Standalone: gcc -DTEST_P11 -o test_p11 playing11.c && ./test_p11
   ══════════════════════════════════════════════════════════════════ */
#include "playing11.h"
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

void insertBatter(Playing11Node **head, const char *name, const char *role)
{
    Playing11Node *p = malloc(sizeof(Playing11Node));
    strncpy(p->name, name, 49); p->name[49] = '\0';
    strncpy(p->role, role, 19); p->role[19] = '\0';
    p->is_out    = 0;
    p->has_batted = 0;
    p->next = NULL;
    if (!*head) { *head = p; return; }
    Playing11Node *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = p;
}

void markOut(Playing11Node *head, const char *name)
{
    while (head) {
        if (strcmp(head->name, name) == 0) { head->is_out = 1; return; }
        head = head->next;
    }
}

/* Returns the next player who hasn't batted yet (not openers) */
Playing11Node *nextBatsman(Playing11Node *head)
{
    while (head) {
        if (!head->has_batted && !head->is_out) return head;
        head = head->next;
    }
    return NULL; /* all out */
}

int wicketsRemaining(Playing11Node *head)
{
    int out = 0;
    while (head) { if (head->is_out) out++; head = head->next; }
    return 10 - out;
}

void displayPlaying11(Playing11Node *head)
{
    printf(C_CYAN C_BOLD
           "\n╔══════════════════════════════════════════════════╗\n"
           "║                  PLAYING XI                     ║\n"
           "╚══════════════════════════════════════════════════╝\n"
           C_RESET);
    printf(C_BOLD "  %-3s  %-24s  %-15s  %-6s\n" C_RESET,
           "#", "Name", "Role", "Status");
    printf("  %-3s  %-24s  %-15s  %-6s\n",
           "───", "────────────────────────", "───────────────", "──────");
    int i = 1;
    while (head) {
        const char *status =
            head->is_out     ? C_RED    "Out  " C_RESET :
            head->has_batted ? "\033[93m" "Batting" C_RESET :
                               C_RESET  "     ";
        printf("  %-3d  %-24s  %-15s  %s\n",
               i++, head->name, head->role, status);
        head = head->next;
    }
    printf("\n");
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_P11
static Playing11Node *xi = NULL;

int main(void)
{
    insertBatter(&xi, "P. Nissanka",    "Batsman");
    insertBatter(&xi, "K. Mendis",      "WK-Batsman");
    insertBatter(&xi, "K. Perera",      "WK-Batsman");
    insertBatter(&xi, "D. de Silva",    "All-rounder");
    insertBatter(&xi, "C. Asalanka",    "Batsman");
    insertBatter(&xi, "D. Shanaka",     "All-rounder");
    insertBatter(&xi, "W. Hasaranga",   "All-rounder");
    insertBatter(&xi, "C. Karunaratne", "All-rounder");
    insertBatter(&xi, "D. Chameera",    "Bowler");
    insertBatter(&xi, "L. Kumara",      "Bowler");
    insertBatter(&xi, "M. Pathirana",   "Bowler");
    /* mark first two as already at crease */
    xi->has_batted = 1;
    xi->next->has_batted = 1;

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §3  PLAYING 11 TEST MENU    │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display XI\n"
               "  2. Get next batsman\n"
               "  3. Mark a player out\n"
               "  4. Wickets remaining\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayPlaying11(xi); break;
        case 2: {
            Playing11Node *n = nextBatsman(xi);
            if (n) printf(C_BGREEN "Next in: %s (%s)\n" C_RESET, n->name, n->role);
            else   printf(C_RED "All out!\n" C_RESET);
            break;
        }
        case 3: {
            char name[50]; printf("Name: ");
            fgets(name, 50, stdin); name[strcspn(name,"\n")] = 0;
            markOut(xi, name);
            printf(C_BGREEN "Marked out.\n" C_RESET);
            break;
        }
        case 4:
            printf(C_CYAN "Wickets remaining: %d\n" C_RESET, wicketsRemaining(xi));
            break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_P11 */
