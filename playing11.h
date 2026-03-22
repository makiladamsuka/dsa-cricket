#ifndef PLAYING11_H
#define PLAYING11_H

/* ══════════════════════════════════════════════════════════════
   §3  PLAYING 11  —  Singly Linked List
   Batting order 1-11. nextBatsman() walks the list and returns
   the first player who hasn't batted yet.
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct Playing11Node {
    char name[50];
    char role[20];
    int  is_out;            /* 1 = dismissed */
    int  has_batted;        /* 1 = has been at the crease */
    struct Playing11Node *next;
} Playing11Node;

/* core operations */
void            insertBatter    (Playing11Node **head, const char *name, const char *role);
void            markOut         (Playing11Node *head,  const char *name);
Playing11Node  *nextBatsman     (Playing11Node *head);
void            displayPlaying11(Playing11Node *head);
int             wicketsRemaining(Playing11Node *head);

#endif /* PLAYING11_H */
