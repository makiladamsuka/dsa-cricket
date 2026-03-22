#ifndef SCOREBOARD_H
#define SCOREBOARD_H

/* ══════════════════════════════════════════════════════════════
   §8  SCOREBOARD  —  Plain struct (central number store)
   Holds only integers and strings — no pointers to other DS.
   main.c orchestrates the 7 DS; the scoreboard just tracks
   the running numbers that get displayed after every ball.
   ══════════════════════════════════════════════════════════════ */
typedef struct {
    char team[50];
    char opponent[50];
    int  innings;
    int  total_runs;
    int  wickets;
    int  overs;
    int  balls_this_over;   /* 0..5 (legal balls only) */
    int  extras;
    int  target;            /* 0 = first innings */
    char last_ball[40];     /* description of the last delivery */
} Scoreboard;

/* core operations */
void initScoreboard   (Scoreboard *sb, const char *team,
                       const char *opp, int innings, int target);
void addRuns          (Scoreboard *sb, int runs);
void addExtra         (Scoreboard *sb);
void addWicket        (Scoreboard *sb);
void legalBallBowled  (Scoreboard *sb);  /* increments balls_this_over */
void completeOver     (Scoreboard *sb);  /* overs++, reset balls_this_over */
void setLastBall      (Scoreboard *sb, const char *desc);
void displayScoreboard(Scoreboard *sb);

#endif /* SCOREBOARD_H */
