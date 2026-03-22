#ifndef MATCH_HISTORY_H
#define MATCH_HISTORY_H

/* ══════════════════════════════════════════════════════════════
   §2  MATCH HISTORY  —  Doubly Linked List
   Each node is one past match. prev pointer lets us scroll back.
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct MatchNode {
    char opponent[50];
    char date[12];
    char venue[60];
    int  our_score;
    int  their_score;
    char result[6];         /* Win / Loss / Draw / Tie */
    char format[4];         /* ODI / T20 / Test */
    struct MatchNode *prev;
    struct MatchNode *next;
} MatchNode;

/* core operations */
void       appendMatch     (MatchNode **head, const char *opp,
                            int our, int their, const char *result,
                            const char *fmt, const char *date,
                            const char *venue);
void       displayMatch    (MatchNode *m, const char *our_team);
void       displayAllMatches(MatchNode *head, const char *our_team);
MatchNode *prevMatch       (MatchNode *cur);
MatchNode *nextMatch       (MatchNode *cur);

#endif /* MATCH_HISTORY_H */
