#ifndef SQUAD_H
#define SQUAD_H

/* ══════════════════════════════════════════════════════════════
   §1  SQUAD  —  Singly Linked List
   Each node holds a player's name and role only.
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct PlayerNode {
    char name[50];
    char role[20];          /* Batsman / Bowler / All-rounder / WK-Batsman */
    struct PlayerNode *next;
} PlayerNode;

/* core operations */
void        insertPlayer(PlayerNode **head, const char *name, const char *role);
void        removePlayer(PlayerNode **head, const char *name);
PlayerNode *findPlayer  (PlayerNode *head,  const char *name);
void        displaySquad(PlayerNode *head);
int         countPlayers(PlayerNode *head);

#endif /* SQUAD_H */
