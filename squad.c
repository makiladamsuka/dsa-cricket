/* squad.c — §1  Singly Linked List
   Standalone: gcc -DTEST_SQUAD -o test_squad squad.c && ./test_squad
   ══════════════════════════════════════════════════════════════════ */
#include "squad.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* standalone colour macros — overridden by cricket.h when included */
#ifndef C_RESET
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[31m"
#define C_CYAN    "\033[36m"
#define C_YELLOW  "\033[33m"
#define C_BGREEN  "\033[92m"
#endif

/* ── core operations ─────────────────────────────────────────── */

void insertPlayer(PlayerNode **head, const char *name, const char *role)
{
    PlayerNode *p = malloc(sizeof(PlayerNode));
    strncpy(p->name, name, 49); p->name[49] = '\0';
    strncpy(p->role, role, 19); p->role[19] = '\0';
    p->next = NULL;
    if (!*head) { *head = p; return; }
    PlayerNode *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = p;
}

void removePlayer(PlayerNode **head, const char *name)
{
    PlayerNode *cur = *head, *prev = NULL;
    while (cur && strcmp(cur->name, name) != 0)
        { prev = cur; cur = cur->next; }
    if (!cur) { printf(C_RED "Player '%s' not found.\n" C_RESET, name); return; }
    if (prev) prev->next = cur->next; else *head = cur->next;
    free(cur);
    printf(C_BGREEN "Removed: %s\n" C_RESET, name);
}

PlayerNode *findPlayer(PlayerNode *head, const char *name)
{
    while (head) {
        if (strcmp(head->name, name) == 0) return head;
        head = head->next;
    }
    return NULL;
}

int countPlayers(PlayerNode *head)
{
    int n = 0;
    while (head) { n++; head = head->next; }
    return n;
}

void displaySquad(PlayerNode *head)
{
    printf(C_CYAN C_BOLD
           "\n╔══════════════════════════════════════════════════╗\n"
           "║                  SQUAD ROSTER                   ║\n"
           "╚══════════════════════════════════════════════════╝\n"
           C_RESET);
    printf(C_BOLD "  %-3s  %-24s  %-15s\n" C_RESET, "#", "Name", "Role");
    printf("  %-3s  %-24s  %-15s\n",
           "───", "────────────────────────", "───────────────");
    int i = 1;
    while (head) {
        printf("  %-3d  %-24s  %-15s\n", i++, head->name, head->role);
        head = head->next;
    }
    printf("\n");
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_SQUAD
static PlayerNode *squad = NULL;

int main(void)
{
    insertPlayer(&squad, "Pathum Nissanka",    "Batsman");
    insertPlayer(&squad, "Kusal Mendis",       "WK-Batsman");
    insertPlayer(&squad, "Dhananjaya de Silva","All-rounder");
    insertPlayer(&squad, "Wanindu Hasaranga",  "All-rounder");
    insertPlayer(&squad, "Matheesha Pathirana","Bowler");

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│   §1  SQUAD TEST MENU        │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display squad\n"
               "  2. Add player\n"
               "  3. Remove player\n"
               "  4. Find player\n"
               "  5. Count players\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displaySquad(squad); break;
        case 2: {
            char n[50], r[20];
            printf("Name: "); fgets(n, 50, stdin); n[strcspn(n,"\n")] = 0;
            printf("Role: "); fgets(r, 20, stdin); r[strcspn(r,"\n")] = 0;
            insertPlayer(&squad, n, r);
            printf(C_BGREEN "Added!\n" C_RESET); break;
        }
        case 3: {
            char n[50]; printf("Name: ");
            fgets(n, 50, stdin); n[strcspn(n,"\n")] = 0;
            removePlayer(&squad, n); break;
        }
        case 4: {
            char n[50]; printf("Name: ");
            fgets(n, 50, stdin); n[strcspn(n,"\n")] = 0;
            PlayerNode *p = findPlayer(squad, n);
            if (p) printf(C_BGREEN "Found: %s — %s\n" C_RESET, p->name, p->role);
            else   printf(C_RED "Not found.\n" C_RESET);
            break;
        }
        case 5:
            printf(C_CYAN "Players in squad: %d\n" C_RESET, countPlayers(squad));
            break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_SQUAD */
