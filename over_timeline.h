#ifndef OVER_TIMELINE_H
#define OVER_TIMELINE_H

/* ══════════════════════════════════════════════════════════════
   §7  OVER TIMELINE  —  Singly Linked List
   One node appended per completed over. Grows forward as the
   match progresses. displayTimeline() walks head → tail.
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct OverNode {
    int  over_num;
    char bowler[50];
    int  runs;              /* runs conceded this over */
    int  wickets;           /* wickets this over */
    struct OverNode *next;
} OverNode;

/* core operations */
void      appendOver    (OverNode **head, int over_num,
                         const char *bowler, int runs, int wickets);
void      displayTimeline(OverNode *head);
OverNode *mostExpensive (OverNode *head);   /* over with most runs */

#endif /* OVER_TIMELINE_H */
