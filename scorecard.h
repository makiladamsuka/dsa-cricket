#ifndef SCORECARD_H
#define SCORECARD_H

/* ══════════════════════════════════════════════════════════════
   §6  BATTING SCORECARD  —  Dynamic Stack (linked nodes)
   A node is pushed every time a batsman is dismissed.
   Top of stack = most recent wicket (last-in, first-displayed).
   No pointers into other DS.
   ══════════════════════════════════════════════════════════════ */
typedef struct ScorecardNode {
    char name[50];
    int  runs_scored;
    int  balls_faced;
    int  fours;
    int  sixes;
    float strike_rate;
    char dismissal_type[40];
    char dismissed_by[50];
    char fielder[50];
    int  wicket_number;
    int  fall_of_wicket_score;
    float fall_of_wicket_over;
    struct ScorecardNode *next;
} ScorecardNode;

/* core operations */
void pushDismissal  (ScorecardNode **top, const char *name,
                     int runs, int balls, int fours, int sixes, float sr,
                     const char *how_out, const char *bowler, const char *fielder,
                     int team_score, float over_no, int wicket_no);
void displayScorecard(ScorecardNode *top);
int  countWickets   (ScorecardNode *top);

#endif /* SCORECARD_H */
