#ifndef BATSMEN_H
#define BATSMEN_H

/* ══════════════════════════════════════════════════════════════
   §4  BATSMEN ON PITCH  —  Circular Singly Linked List
   Always exactly 2 nodes forming a ring.
   striker->next == non-striker, non-striker->next == striker.
   rotateStrike() just moves the pointer one step forward.
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct BatsmanNode {
    char name[50];
    int  runs;
    int  balls;
    int  fours;
    int  sixes;
    int  is_striker;        /* 1 = faces this delivery */
    struct BatsmanNode *next;   /* CIRCULAR: tail->next == head */
} BatsmanNode;

/* core operations */
BatsmanNode *makeBatsman   (const char *name, int is_striker);
void         initPair      (BatsmanNode *a, BatsmanNode *b); /* a->next=b, b->next=a */
BatsmanNode *rotateStrike  (BatsmanNode *striker);           /* return striker->next */
void         recordDelivery(BatsmanNode *striker, int runs);
void         displayBatsmen(BatsmanNode *striker);

#endif /* BATSMEN_H */
