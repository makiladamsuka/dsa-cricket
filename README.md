# 🏏 Cricket Match Engine — DSA Group Assignment

> Console-based C application simulating a live cricket match using 8 data structures.

---

## Table of Contents

1. [Project Structure](#project-structure)
2. [How the System Works](#how-the-system-works)
3. [Build & Run](#build--run)
4. [Section 1 — Squad (Singly Linked List)](#1-squad--singly-linked-list)
5. [Section 2 — Match History (Doubly Linked List)](#2-match-history--doubly-linked-list)
6. [Section 3 — Playing 11 (Singly Linked List)](#3-playing-11--singly-linked-list)
7. [Section 4 — Batsmen on Pitch (Circular Singly Linked List)](#4-batsmen-on-pitch--circular-singly-linked-list)
8. [Section 5 — Bowler Over (Stack)](#5-bowler-over--stack)
9. [Section 6 — Batting Scorecard (Dynamic Stack)](#6-batting-scorecard--dynamic-stack)
10. [Section 7 — Over Timeline (Linked List of Stacks)](#7-over-timeline--linked-list-of-stacks)
11. [Section 8 — Scoreboard (Central Hub)](#8-scoreboard--central-hub)
12. [Data Flow Across All Structures](#data-flow-across-all-structures)
13. [Testing Each Section Independently](#testing-each-section-independently)

---

## Project Structure

```
cricket_dsa/
├── cricket.h          ← All structs, typedefs, prototypes (shared header)
├── squad.c            ← §1  Singly Linked List
├── match_history.c    ← §2  Doubly Linked List
├── playing11.c        ← §3  Singly Linked List (batting order)
├── batsmen.c          ← §4  Circular Singly Linked List
├── bowler.c           ← §5  Stack
├── scorecard.c        ← §6  Dynamic Stack (linked nodes)
├── over_timeline.c    ← §7  Linked List of Stacks
├── scoreboard.c       ← §8  Central hub struct
├── main.c             ← Full match engine (combines all §1–§8)
└── Makefile           ← Build system
```

---

## How the System Works

### Full match flow — step by step

```
START
  │
  ▼
Load Squad (§1) ──────────────────────── 14 players seeded
  │
  ▼
Opposition Analysis (§2) ─────────────── Browse past matches ← →
  │
  ▼
Select Playing XI (§3) ───────────────── Pick 11, reorder batting
  │
  ▼
Opening Batsmen → Circular List (§4) ─── Striker & non-striker ring
  │
  ▼
Pick Bowler → BowlerStack (§5) ────────── New stack for each over
  │
  ▼
  ┌─────────────────────────────────────────────────┐
  │              MATCH LOOP (per ball)              │
  │                                                 │
  │  Input: 0-6 / W / N / D / U                    │
  │    → pushBall() into BowlerStack (§5)           │
  │    → updateScoreboard() (§8 hub)                │
  │         ├── update batsman stats (§4)           │
  │         ├── rotate strike if odd runs (§4)      │
  │         ├── on wicket: push to scorecard (§6)   │
  │         │             bring next batsman (§3)   │
  │         └── on over end: seal OverNode (§7)     │
  │                          pick new bowler        │
  └─────────────────────────────────────────────────┘
  │
  ▼
End of Innings
  → Full scorecard (§6)
  → Over timeline (§7)
  → Optional 2nd innings
```

### Input keys during a match

| Key     | Action                               |
| ------- | ------------------------------------ |
| `0`     | Dot ball                             |
| `1`–`6` | Runs scored                          |
| `W`     | Wicket — prompts for dismissal type  |
| `N`     | No ball (+1 extra, ball not counted) |
| `D`     | Wide (+1 extra, ball not counted)    |
| `U`     | Undo/correct last ball               |
| `S`     | Show live scoreboard                 |
| `T`     | Show over timeline                   |
| `C`     | Show batting scorecard               |
| `Q`     | End innings                          |

### How no-ball correction works

```
Ball delivered → pushBall() → stack TOP = that ball
Umpire signals no-ball →
  popBall()  ← remove TOP (undoes runs, extras, legal count)
  edit delivery_type = "NoBall", extras = 1, is_legal = 0
  pushBall() ← put back corrected ball
  → ball replayed (not legal, so over continues)
```

---

## Build & Run

### Full match engine

```bash
make
./cricket
```

### Individual section tests

```bash
make test_squad      && ./test_squad
make test_match      && ./test_match
make test_p11        && ./test_p11
make test_bat        && ./test_bat
make test_bowler     && ./test_bowler
make test_scorecard  && ./test_scorecard
make test_timeline   && ./test_timeline
```

### Build all at once

```bash
make all_tests
```

### Manual compile (no make)

```bash
# Full system
gcc -Wall -std=c99 -o cricket main.c squad.c match_history.c playing11.c \
    batsmen.c bowler.c scorecard.c over_timeline.c scoreboard.c

# Single section (example: §1)
gcc -Wall -std=c99 -DTEST_SQUAD -o test_squad squad.c
```

---

## 1. Squad — Singly Linked List

**Why:** Squad composition is dynamic — players get injured, dropped, added. A singly linked list gives O(1) insert/delete without shifting. We only traverse forward (position 1 → end) so a back-pointer (doubly) adds no value.

### Struct

```c
typedef struct PlayerNode {
    char   name[50];
    int    age;
    char   role[20];          // Batsman / Bowler / All-rounder / WK
    int    matches_played;
    float  batting_avg;
    float  bowling_avg;
    float  strike_rate;
    float  economy_rate;
    int    total_runs;
    int    total_wickets;
    int    highest_score;
    char   best_bowling[10];
    int    is_available;      // 1=fit  0=injured
    int    jersey_number;
    struct PlayerNode *next;
} PlayerNode;
```

### Core functions

```c
void        insertPlayer(PlayerNode **head, PlayerNode *p);
void        removePlayer(PlayerNode **head, const char *name);
PlayerNode *findPlayer(PlayerNode *head, const char *name);
void        displaySquad(PlayerNode *head);
```

### Additional functions

```c
int         countAvailable(PlayerNode *head);   // count fit players
PlayerNode *findTopScorer(PlayerNode *head);    // career top scorer
```

### Visual

```
[Rohit] → [Virat] → [Hardik] → [Bumrah] → NULL
```

---

## 2. Match History — Doubly Linked List

**Why:** Coaches scroll through match history in both directions. `prev` pointer gives O(1) backward traversal — a singly linked list would need O(n) to go back.

### Struct

```c
typedef struct MatchNode {
    char   opponent[50];
    char   date[12];
    char   venue[60];
    int    our_score,    their_score;
    int    our_wickets,  their_wickets;
    char   top_scorer[50];
    int    top_scorer_runs;
    char   top_wicket_taker[50];
    int    top_wickets;
    char   result[6];         // Win/Loss/Draw/Tie/NR
    char   match_format[4];   // ODI/T20/Test
    int    match_number;
    struct MatchNode *prev;
    struct MatchNode *next;
} MatchNode;
```

### Core functions

```c
void       appendMatch(MatchNode **head, MatchNode *m);
MatchNode *prevMatch(MatchNode *cur);   // O(1) backward
MatchNode *nextMatch(MatchNode *cur);   // O(1) forward
void       displayMatch(MatchNode *m);
void       displayAllMatches(MatchNode *head);
```

### Additional functions

```c
float winPercentage(MatchNode *head, const char *opponent);
```

### Visual

```
NULL ← [Match1] ⇄ [Match2] ⇄ [Match3] → NULL
           ↑prev  next↑
```

---

## 3. Playing 11 — Singly Linked List

**Why:** Batting order is a sequence that changes dynamically — pinch hitters get promoted. Relinking nodes is O(1) once found. Forward-only traversal makes singly sufficient.

### Struct

```c
typedef struct Playing11Node {
    char   name[50];
    char   role[20];
    int    batting_position;
    int    is_out;
    int    is_batting_now;
    int    has_batted;
    int    runs_scored;       // live match runs
    int    balls_faced;       // live match balls
    PlayerNode           *squad_ref;   // link to §1 full stats
    struct Playing11Node *next;
} Playing11Node;
```

### Core functions

```c
void            insertBatter(Playing11Node **head, Playing11Node *p);
void            promotePlayer(Playing11Node **head, const char *name, int newPos);
Playing11Node  *nextBatsman(Playing11Node *head);
void            displayPlaying11(Playing11Node *head);
```

### Additional functions

```c
int wicketsRemaining(Playing11Node *head);
```

### Visual

```
[1.Rohit ▶batting] → [2.Gill ▶batting] → [3.Virat] → [4.KL] → ... → NULL
```

---

## 4. Batsmen on Pitch — Circular Singly Linked List

**Why Circular Singly (not Doubly):** Strike rotation in cricket is perpetually circular — after the over or odd runs, the striker and non-striker swap endlessly. A circular list with 2 nodes models this exactly: `striker = striker->next` to rotate. The `next` pointer of the last node loops back to the first, forming an infinite ring. A `prev` pointer on 2 nodes adds zero benefit — `next` already covers both directions in a 2-node ring.

### Struct

```c
typedef struct BatsmanNode {
    char name[50];
    int  runs;
    int  balls;
    int  fours;
    int  sixes;
    int  is_striker;            // 1 = faces this delivery
    struct BatsmanNode *next;   // CIRCULAR: tail->next == head
} BatsmanNode;
```

### Core functions

```c
BatsmanNode *makeBatsman   (const char *name, int is_striker);
void         initPair      (BatsmanNode *a, BatsmanNode *b);
BatsmanNode *rotateStrike  (BatsmanNode *striker);
void         recordDelivery(BatsmanNode *striker, int runs);
void         displayBatsmen(BatsmanNode *striker);
```


### Strike rotation logic

```
After odd runs (1,3,5):  striker = rotateStrike(striker)
After even runs (0,2,4,6): striker stays
End of over:             striker = rotateStrike(striker)  // always swap
```

### Visual

```
    ┌──────────────────────────────┐
    ↓                              │
[Rohit ●striker] ──next──→ [Virat non-striker]
                                   │
                           ←──next─┘    (circular ring)
```

---

## 5. Bowler Over — Stack

**Why:** Only the most recent delivery ever needs editing (no-ball/wide correction). LIFO = last ball always on top = the only ball that can be popped and corrected. Stack top is the "current ball" — all previous balls are sealed.

### Structs

```c
typedef struct {
    int  ball_number;
    int  runs_scored;
    char delivery_type[10];   // Normal/Wide/NoBall/Wicket/LegBye/Bye
    int  is_legal;            // counts toward 6-ball over
    int  extras;              // penalty runs
    char fielder[50];
} BallDelivery;

typedef struct {
    char         bowler_name[50];
    int          overs_bowled;
    int          total_runs_conceded;
    int          total_wickets;
    int          wides, no_balls;
    int          legal_count;   // 0..6
    BallDelivery balls[12];     // stack array (max 12 inc extras)
    int          top;           // stack pointer (-1 = empty)
    PlayerNode  *squad_ref;
} BowlerStack;
```

### Core functions

```c
void          initBowlerStack(BowlerStack *bs, PlayerNode *p);
void          pushBall(BowlerStack *bs, BallDelivery ball);
BallDelivery  popBall(BowlerStack *bs);
void          correctNoball(BowlerStack *bs);  // pop → edit → push
void          correctWide(BowlerStack *bs);
int           isOverComplete(BowlerStack *bs); // legal_count >= 6
```

### Additional functions

```c
float spellEconomy(BowlerStack *bs);
```

### No-ball correction flow

```
pushBall(normal_delivery)     → stack: [..., ball]   TOP = ball
umpire signals no-ball
popBall()                     → stack: [...]          ball returned
ball.delivery_type = "NoBall"
ball.is_legal = 0
ball.extras = 1
pushBall(corrected_ball)      → stack: [..., noball]  replayed
```

### Visual

```
     TOP ↓
  ┌─────────────┐
  │ Ball 4 •    │  ← only this can be edited
  ├─────────────┤
  │ Ball 3 FOUR │
  ├─────────────┤
  │ Ball 2 1run │
  ├─────────────┤
  │ Ball 1 •    │
  └─────────────┘  (BOTTOM — sealed)
```

---

## 6. Batting Scorecard — Dynamic Stack

**Why:** Dismissals are recorded chronologically. The most recent wicket is always most relevant for live display (top of stack). The stack grows dynamically as wickets fall — a match can end with only 1 wicket down.

### Struct

```c
typedef struct ScorecardNode {
    char   name[50];
    int    runs_scored;
    int    balls_faced;
    int    fours, sixes;
    float  strike_rate;
    char   dismissal_type[30];   // Caught/Bowled/LBW/RunOut/Stumped
    char   dismissed_by[50];
    char   fielder[50];
    int    wicket_number;
    int    fall_of_wicket_score;
    float  fall_of_wicket_over;
    struct ScorecardNode *next;
} ScorecardNode;
```

### Core functions

```c
void pushDismissal(ScorecardNode **top, BatsmanNode *b,
                   const char *how, const char *bowler,
                   const char *fielder, int teamScore,
                   float overNo, int wicketNo);
void displayScorecard(ScorecardNode *top);
```

### Additional functions

```c
int highestScore(ScorecardNode *top);
int countWickets(ScorecardNode *top);
```

---

## 7. Over Timeline — Linked List of Stacks

**Why:** Each over is a sequential record in the match. A singly linked list gives us the forward timeline. Each node stores a pointer to the `BowlerStack` (§5) for that over — reusing the same struct rather than duplicating data.

### Struct

```c
typedef struct OverNode {
    int          over_number;
    char         bowler_name[50];
    int          runs_in_over;
    int          wickets_in_over;
    int          extras_in_over;
    int          cumulative_runs;
    int          cumulative_wkts;
    float        run_rate_after;
    BowlerStack *deliveries;      // → §5 BowlerStack for that over
    struct OverNode *next;
} OverNode;
```

### Core functions

```c
void       appendOver(OverNode **head, OverNode *o);
void       sealOver(OverNode *ov, BowlerStack *bs, int cumRuns, int cumWkts);
void       displayTimeline(OverNode *head);
OverNode  *makeOverNode(int overNum, const char *bowler);
```

### Additional functions

```c
OverNode *mostExpensiveOver(OverNode *head);
int       runsInLastN(OverNode *head, int n);
```

### Visual

```
[Over1: Bumrah  8r 0w] → [Over2: Shami 4r 1w] → [Over3: Bumrah 12r 0w] → NULL
        ↓                        ↓                        ↓
   BowlerStack              BowlerStack              BowlerStack
  [•][4][1][•][6][2]       [•][•][1][•][W][•]      [4][4][•][6][1][2]
```

---

## 8. Scoreboard — Central Hub

**Why:** The scoreboard doesn't store data itself — it holds pointers to every other DS. When `displayScoreboard()` runs, it simply dereferences each pointer to read live data. No duplication. Every DS stays as the single source of truth.

### Struct

```c
typedef struct {
    char   team_name[50];
    char   opponent_name[50];
    int    total_runs;
    int    total_wickets;
    int    overs_completed;
    int    balls_in_current_over;
    int    extras;
    float  current_run_rate;
    float  required_run_rate;
    int    target;
    int    innings;
    char   last_ball_result[30];
    int    match_over;

    // Pointers to every DS
    PlayerNode      *squad;            // §1
    MatchNode       *match_history;    // §2
    Playing11Node   *batting_order;    // §3
    BatsmanNode     *striker;          // §4 circular list
    BowlerStack     *current_bowler;   // §5 active stack
    ScorecardNode   *scorecard_top;    // §6 stack top
    OverNode        *over_timeline;    // §7 list head
    OverNode        *current_over_node;
} Scoreboard;
```

### Core functions

```c
void initScoreboard(Scoreboard *sb, const char *team, const char *opp, int innings);
void updateScoreboard(Scoreboard *sb, int runs, int isWicket,
                      int isExtra, const char *ballResult,
                      const char *dismissalType, const char *fielder);
void displayScoreboard(Scoreboard *sb);
void startNewOver(Scoreboard *sb, PlayerNode *bowlerSquadRef);
void checkMatchOver(Scoreboard *sb, int totalOvers, int targetScore);
```

---

## Data Flow Across All Structures

```
Every delivery → updateScoreboard()
                        │
          ┌─────────────┼──────────────────────────────┐
          ▼             ▼                              ▼
    §5 BowlerStack  §4 BatsmanNode              §8 Scoreboard
    pushBall()      recordDelivery()            total_runs++
                    strike_rate update          balls_in_over++
                         │                     run_rate update
                    odd runs?
                         │ yes
                         ▼
                    rotateStrike()
                    striker = striker->next

          On WICKET:
                    §4 → striker identified
                    §6 → pushDismissal()     ← batsman stats flow here
                    §3 → mark is_out=1
                         nextBatsman()       → new §4 node
                    §8 → total_wickets++

          On OVER END (legal_count==6):
                    §5 → overs_bowled++
                    §7 → sealOver()          ← BowlerStack ptr stored
                         appendOver()        → timeline grows
                    §4 → rotateStrike()      (end-of-over swap)
                    §8 → overs_completed++
                         current_bowler = NULL (pick new one)
```

---

## Testing Each Section Independently

Each `.c` file has a `#ifdef TEST_xxx` block at the bottom with a standalone `main()` and interactive menu. This means you can test your section **without needing any other section's code**.

| Section       | Build command         | What it tests                               |
| ------------- | --------------------- | ------------------------------------------- |
| §1 Squad      | `make test_squad`     | Insert/remove/find players, count available |
| §2 History    | `make test_match`     | Browse matches ← →, win %                   |
| §3 Playing 11 | `make test_p11`       | Select XI, promote player, next batsman     |
| §4 Batsmen    | `make test_bat`       | Deliver balls, rotate strike, partnership   |
| §5 Bowler     | `make test_bowler`    | Push balls, no-ball fix, economy            |
| §6 Scorecard  | `make test_scorecard` | Add dismissals, display card                |
| §7 Timeline   | `make test_timeline`  | View overs, most expensive, last-N runs     |
| §8 Full       | `make cricket`        | Complete live match with all DS combined    |

Each member presents their standalone test + explains their DS choice during the demo.
