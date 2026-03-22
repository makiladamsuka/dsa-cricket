/* bowler.c — §5  Stack (array-based, per-over)
   Standalone: gcc -DTEST_BOWLER -o test_bowler bowler.c && ./test_bowler
   ══════════════════════════════════════════════════════════════════ */
#include "bowler.h"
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
#endif

/* ── core operations ─────────────────────────────────────────── */

void initBowlerStack(BowlerStack *bs, const char *name)
{
    strncpy(bs->name, name, 49); bs->name[49] = '\0';
    bs->top          = -1;
    bs->legal_count  =  0;
}

void pushBall(BowlerStack *bs, int runs, const char *type, int is_legal)
{
    if (bs->top >= 11) {
        printf(C_RED "Stack full — over already complete.\n" C_RESET);
        return;
    }
    bs->top++;
    bs->balls[bs->top].runs     = runs;
    bs->balls[bs->top].is_legal = is_legal;
    strncpy(bs->balls[bs->top].type, type, 9);
    bs->balls[bs->top].type[9] = '\0';
    if (is_legal) bs->legal_count++;
}

BallDelivery popBall(BowlerStack *bs)
{
    if (bs->top < 0) {
        BallDelivery empty = {0};
        printf(C_RED "Stack empty — nothing to pop.\n" C_RESET);
        return empty;
    }
    BallDelivery ball = bs->balls[bs->top];
    if (ball.is_legal) bs->legal_count--;
    bs->top--;
    return ball;
}

/* pop last ball, change its type, push it back */
void correctLastBall(BowlerStack *bs, const char *new_type)
{
    if (bs->top < 0) {
        printf(C_RED "Nothing to correct.\n" C_RESET);
        return;
    }
    BallDelivery ball = popBall(bs);
    strncpy(ball.type, new_type, 9); ball.type[9] = '\0';
    /* wide / no-ball are not legal deliveries */
    ball.is_legal = (strcmp(new_type, "Wide") != 0 &&
                     strcmp(new_type, "NoBall") != 0) ? 1 : 0;
    pushBall(bs, ball.runs, ball.type, ball.is_legal);
    printf(C_BYELLOW "Corrected to: %s\n" C_RESET, new_type);
}

int isOverComplete(BowlerStack *bs) { return bs->legal_count >= 6; }

void displayBowler(BowlerStack *bs)
{
    printf(C_CYAN C_BOLD
           "\n  ── This Over: %s ────────────────────────────\n" C_RESET,
           bs->name);
    printf("  Balls: ");
    for (int i = 0; i <= bs->top; i++) {
        BallDelivery b = bs->balls[i];
        if      (strcmp(b.type, "Wide")   == 0) printf(C_YELLOW " Wd" C_RESET);
        else if (strcmp(b.type, "NoBall") == 0) printf(C_YELLOW " Nb" C_RESET);
        else if (strcmp(b.type, "Wicket") == 0) printf(C_RED    "  W" C_RESET);
        else if (b.runs == 0)                   printf(C_RESET  "  •");
        else if (b.runs == 4)                   printf(C_BGREEN "  4" C_RESET);
        else if (b.runs == 6)                   printf(C_BGREEN "  6" C_RESET);
        else                                    printf(C_RESET  "  %d", b.runs);
    }
    printf("  (%d/6 legal)\n", bs->legal_count);
}

/* ══════════════════════════════════════════════════════════════
   STANDALONE TEST MENU
   ══════════════════════════════════════════════════════════════ */
#ifdef TEST_BOWLER
int main(void)
{
    BowlerStack bs;
    initBowlerStack(&bs, "M. Pathirana");

    int choice;
    do {
        printf(C_CYAN C_BOLD
               "\n┌──────────────────────────────┐\n"
               "│  §5  BOWLER TEST MENU        │\n"
               "└──────────────────────────────┘\n" C_RESET);
        printf("  1. Display current over\n"
               "  2. Push ball (runs 0-6)\n"
               "  3. Push Wide\n"
               "  4. Push No-ball\n"
               "  5. Push Wicket\n"
               "  6. Correct last ball\n"
               "  7. Is over complete?\n"
               "  0. Exit\n");
        printf(C_YELLOW "Choice: " C_RESET);
        scanf("%d", &choice); getchar();

        switch (choice) {
        case 1: displayBowler(&bs); break;
        case 2: {
            int r; printf("Runs: "); scanf("%d", &r); getchar();
            pushBall(&bs, r, "Normal", 1);
            printf(C_BGREEN "Pushed %d run(s).\n" C_RESET, r); break;
        }
        case 3: pushBall(&bs, 0, "Wide",   0); printf(C_BYELLOW "Wide.\n" C_RESET); break;
        case 4: pushBall(&bs, 0, "NoBall", 0); printf(C_BYELLOW "No-ball.\n" C_RESET); break;
        case 5: pushBall(&bs, 0, "Wicket", 1); printf(C_RED "Wicket!\n" C_RESET); break;
        case 6: {
            printf("New type (Wide/NoBall/Normal): ");
            char t[10]; fgets(t, 10, stdin); t[strcspn(t,"\n")] = 0;
            correctLastBall(&bs, t); break;
        }
        case 7:
            printf(isOverComplete(&bs)
                   ? C_BGREEN "Over complete!\n" C_RESET
                   : C_RED    "Not complete yet (%d/6).\n" C_RESET,
                   bs.legal_count);
            break;
        }
    } while (choice != 0);
    return 0;
}
#endif /* TEST_BOWLER */
