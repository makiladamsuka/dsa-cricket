#ifndef BOWLER_H
#define BOWLER_H

/* ══════════════════════════════════════════════════════════════
   §5  BOWLER OVER  —  Stack (array-based)
   Each over is a fresh BowlerStack. Balls pushed onto the stack.
   LIFO means the top ball (most recent) can be popped and
   corrected (no-ball / wide fix) then pushed back.
   ══════════════════════════════════════════════════════════════ */
typedef struct {
    int  runs;
    char type[10];          /* Normal / Wide / NoBall / Wicket */
    int  is_legal;          /* 1 = counts toward the 6-ball over */
} BallDelivery;

typedef struct {
    char         name[50];  /* bowler's name */
    BallDelivery balls[12]; /* stack array (max 12 incl. extras) */
    int          top;       /* stack pointer: -1 = empty */
    int          legal_count; /* 0..6 */
} BowlerStack;

/* core operations */
void         initBowlerStack (BowlerStack *bs, const char *name);
void         pushBall        (BowlerStack *bs, int runs,
                              const char *type, int is_legal);
BallDelivery popBall         (BowlerStack *bs);
void         correctLastBall (BowlerStack *bs, const char *new_type);
int          isOverComplete  (BowlerStack *bs);
void         displayBowler   (BowlerStack *bs);

#endif /* BOWLER_H */
