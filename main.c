/* main.c — Cricket Match Engine (Simplified)
   Orchestrates all 8 DS. Each DS is a separate global variable.
   The scoreboard is just a struct of numbers — it holds no DS pointers.

   Compile:  make
   Run:      ./cricket
   ══════════════════════════════════════════════════════════════════ */
#include "cricket.h"

/* ══════════════════════════════════════════════════════════════
   Global DS — all 8 live here as independent variables
   ══════════════════════════════════════════════════════════════ */
static PlayerNode    *batting_squad = NULL;  /* §1 */
static PlayerNode    *bowling_squad = NULL;  /* §1 */
static MatchNode     *history      = NULL;  /* §2 */
static Playing11Node *batting_xi   = NULL;  /* §3 */
static Playing11Node *bowling_xi   = NULL;  /* §3 */
static BatsmanNode   *striker      = NULL;  /* §4 */
static BowlerStack    cur_over;             /* §5 */
static ScorecardNode *scorecard    = NULL;  /* §6 */
static OverNode      *timeline     = NULL;  /* §7 */
static Scoreboard     sb;                   /* §8 */

static char last_bowler_name[50] = "";      /* For enforcing consecutive over rule */

/* ══════════════════════════════════════════════════════════════
   Squad loading helpers
   ══════════════════════════════════════════════════════════════ */
static PlayerNode *load_srilanka_squad(void)
{
    PlayerNode *sq = NULL;
    insertPlayer(&sq, "Pathum Nissanka",    "Batsman");
    insertPlayer(&sq, "Kusal Mendis",       "WK-Batsman");
    insertPlayer(&sq, "Kusal Perera",       "WK-Batsman");
    insertPlayer(&sq, "Dhananjaya de Silva","All-rounder");
    insertPlayer(&sq, "Charith Asalanka",   "Batsman");
    insertPlayer(&sq, "Dasun Shanaka",      "All-rounder");
    insertPlayer(&sq, "Wanindu Hasaranga",  "All-rounder");
    insertPlayer(&sq, "Chamika Karunaratne","All-rounder");
    insertPlayer(&sq, "Dushmantha Chameera","Bowler");
    insertPlayer(&sq, "Lahiru Kumara",      "Bowler");
    insertPlayer(&sq, "Matheesha Pathirana","Bowler");
    insertPlayer(&sq, "Bhanuka Rajapaksa",  "Batsman");
    insertPlayer(&sq, "Asitha Fernando",    "Bowler");
    insertPlayer(&sq, "Maheesh Theekshana", "Bowler");
    return sq;
}

static PlayerNode *load_england_squad(void)
{
    PlayerNode *sq = NULL;
    insertPlayer(&sq, "Jos Buttler",        "WK-Batsman");
    insertPlayer(&sq, "Phil Salt",          "WK-Batsman");
    insertPlayer(&sq, "Will Jacks",         "Batsman");
    insertPlayer(&sq, "Harry Brook",        "Batsman");
    insertPlayer(&sq, "Jonny Bairstow",     "Batsman");
    insertPlayer(&sq, "Liam Livingstone",   "All-rounder");
    insertPlayer(&sq, "Moeen Ali",          "All-rounder");
    insertPlayer(&sq, "Sam Curran",         "All-rounder");
    insertPlayer(&sq, "Chris Jordan",       "Bowler");
    insertPlayer(&sq, "Adil Rashid",        "Bowler");
    insertPlayer(&sq, "Jofra Archer",       "Bowler");
    insertPlayer(&sq, "Mark Wood",          "Bowler");
    insertPlayer(&sq, "Reece Topley",       "Bowler");
    insertPlayer(&sq, "Ben Duckett",        "Batsman");
    return sq;
}

static void pick_role(char *out)
{
    const char *roles[] = {"Batsman","Bowler","All-rounder","WK-Batsman"};
    int c = 0;
    while (c < 1 || c > 4) {
        printf("    Role → " C_CYAN "1" C_RESET "=Batsman  "
               C_CYAN "2" C_RESET "=Bowler  "
               C_CYAN "3" C_RESET "=All-rounder  "
               C_CYAN "4" C_RESET "=WK-Batsman : ");
        scanf("%d", &c); getchar();
        if (c < 1 || c > 4)
            printf(C_RED "    Enter 1, 2, 3 or 4.\n" C_RESET);
    }
    strncpy(out, roles[c-1], 19); out[19] = '\0';
}

static PlayerNode *load_custom_squad(void)
{
    PlayerNode *sq = NULL;
    printf(C_CYAN C_BOLD
           "\n  ╔══════════════════════════════════════════╗\n"
           "  ║      CREATE YOUR SQUAD (15 PLAYERS)      ║\n"
           "  ╚══════════════════════════════════════════╝\n" C_RESET);
    for (int i = 1; i <= 15; i++) {
        printf(C_YELLOW "\n  Player %d of 15:\n" C_RESET, i);
        char name[50], role[20];
        printf("    Name : "); fgets(name, 50, stdin); name[strcspn(name,"\n")] = 0;
        pick_role(role);
        insertPlayer(&sq, name, role);
        printf(C_BGREEN "  ✓ %s (%s) added.\n" C_RESET, name, role);
    }
    return sq;
}

static PlayerNode *get_squad_from_menu(const char *teamLabel, char *out_team_name)
{
    printf(C_CYAN C_BOLD
           "\n  ╔══════════════════════════════════════════╗\n"
           "  ║             SQUAD: %-21s ║\n"
           "  ╠══════════════════════════════════════════╣\n"
           "  ║  1. Use Sri Lanka                        ║\n"
           "  ║  2. Use England                          ║\n"
           "  ║  3. Create Custom Squad                  ║\n"
           "  ╚══════════════════════════════════════════╝\n" C_RESET, teamLabel);
    printf(C_YELLOW "  Choose [1/2/3]: " C_RESET);
    char ch; scanf(" %c", &ch); getchar();
    if (ch == '2') {
        printf(C_BGREEN "  ✓ England squad loaded.\n" C_RESET);
        strcpy(out_team_name, "England");
        return load_england_squad();
    } else if (ch == '3') {
        PlayerNode *sq = load_custom_squad();
        printf(C_YELLOW "  Enter Custom Team Name: " C_RESET);
        fgets(out_team_name, 50, stdin); out_team_name[strcspn(out_team_name,"\n")] = 0;
        return sq;
    } else {
        printf(C_BGREEN "  ✓ Sri Lanka squad loaded.\n" C_RESET);
        strcpy(out_team_name, "Sri Lanka");
        return load_srilanka_squad();
    }
}

/* ══════════════════════════════════════════════════════════════
   Match history
   ══════════════════════════════════════════════════════════════ */
static void load_history(const char *team2)
{
    /* Clear old history if we run this multiple times in the future */
    history = NULL; 
    
    /* Seed some dummy matches against Team 2 */
    appendMatch(&history, team2, 185, 180, "Win",  "T20", "2023-11-05", "Home Stadium");
    appendMatch(&history, team2, 142, 145, "Loss", "T20", "2023-11-08", "Away Stadium");
    appendMatch(&history, team2, 210, 195, "Win",  "T20", "2024-02-12", "Neutral Ground");
}

static void analysis_phase(const char *our_team)
{
    printf(C_CYAN C_BOLD
           "\n  ╔══════════════════════════════════════╗\n"
           "  ║    PRE-MATCH: OPPOSITION ANALYSIS    ║\n"
           "  ╚══════════════════════════════════════╝\n" C_RESET);
    MatchNode *cur = history;
    while (cur && cur->next) cur = cur->next; /* latest first */
    do {
        displayMatch(cur, our_team);
        printf("\n  " C_YELLOW "n" C_RESET "=next  "
               C_YELLOW "p" C_RESET "=previous  "
               C_YELLOW "q" C_RESET "=quit\n  Navigate: ");
        char ch; scanf(" %c", &ch); getchar();
        if      (ch == 'n' && cur->next) cur = cur->next;
        else if (ch == 'p' && cur->prev) cur = cur->prev;
        else if (ch == 'q') break;
        else printf(C_RED "  No match in that direction.\n" C_RESET);
    } while (1);
}

/* ══════════════════════════════════════════════════════════════
   XI selection — number-based (no typing names)
   ══════════════════════════════════════════════════════════════ */
static Playing11Node *select_xi(PlayerNode *src_squad, const char *teamLabel)
{
    Playing11Node *result_xi = NULL;
    printf(C_CYAN C_BOLD
           "\n  ╔══════════════════════════════════════════════════╗\n"
           "  ║           SELECT PLAYING XI: %-19s ║\n"
           "  ╚══════════════════════════════════════════════════╝\n" C_RESET, teamLabel);
    displaySquad(src_squad);

    int total = countPlayers(src_squad);
    printf("  Select 11 players by number (batting order 1→11).\n");
    printf(C_WHITE "  Enter 11 numbers separated by spaces: " C_RESET);

    int picks[11];
    for (int i = 0; i < 11; i++) scanf("%d", &picks[i]);
    getchar();

    /* build XI list */
    for (int i = 0; i < 11; i++) {
        int idx = picks[i];
        if (idx < 1 || idx > total) {
            printf(C_RED "  Invalid #%d — skipping.\n" C_RESET, idx);
            continue;
        }
        /* walk squad to find idx-th node */
        PlayerNode *cur = src_squad;
        for (int j = 1; j < idx && cur; j++) cur = cur->next;
        if (cur) {
            insertBatter(&result_xi, cur->name, cur->role);
            printf("  %d. %s (%s)\n", i+1, cur->name, cur->role);
        }
    }
    printf(C_BGREEN "\n  ✓ %s Playing XI set.\n" C_RESET, teamLabel);
    displayPlaying11(result_xi);
    return result_xi;
}

/* ══════════════════════════════════════════════════════════════
   Bowler selection — number-based
   ══════════════════════════════════════════════════════════════ */
static void pick_bowler(void)
{
    Playing11Node *cur;
    int idx;
    
    while (1) {
        printf(C_CYAN "\n  Available bowlers (from Bowling XI):\n" C_RESET);
        cur = bowling_xi;
        int i = 1;
        while (cur) {
            if (strstr(cur->role, "Bowler") || strstr(cur->role, "All-rounder"))
                printf("  %2d. %s %s\n", i, cur->name, 
                       (strcmp(cur->name, last_bowler_name) == 0) ? C_RED "(Cannot bowl consecutive)" C_RESET : "");
            i++; cur = cur->next;
        }
        printf(C_YELLOW "  Pick bowler by number: " C_RESET);
        if (scanf("%d", &idx) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        getchar();
        
        cur = bowling_xi; 
        int j = 1;
        while (cur && j < idx) { cur = cur->next; j++; }
        
        if (!cur) {
            printf(C_RED "  Invalid selection.\n" C_RESET);
            continue;
        }
        
        if (strcmp(cur->name, last_bowler_name) == 0) {
            printf(C_RED "  %s just bowled the last over! Cannot bowl consecutive overs.\n" C_RESET, cur->name);
            continue;
        }
        
        break; // Valid bowler selected
    }

    initBowlerStack(&cur_over, cur->name);
    strncpy(last_bowler_name, cur->name, 49); last_bowler_name[49] = '\0';
    printf(C_BGREEN "  ✓ %s to bowl.\n" C_RESET, cur->name);
}

/* ══════════════════════════════════════════════════════════════
   Match loop
   ══════════════════════════════════════════════════════════════ */
static void print_menu(void)
{
    printf(C_MAGENTA C_BOLD
           "\n  ┌─────────────────────────────────────────┐\n"
           "  │  0-6=runs  W=wicket  N=no-ball  D=wide  │\n"
           "  │  U=undo    C=scorecard         Q=quit   │\n"
           "  └─────────────────────────────────────────┘\n" C_RESET);
    printf(C_YELLOW "  Input: " C_RESET);
}

static void handle_wicket(void)
{
    char how[40] = "Bowled", fielder[50] = "-";
    printf("  How out (Bowled/Caught/LBW/RunOut/Stumped): ");
    fgets(how, 40, stdin); how[strcspn(how,"\n")] = 0;
    
    int runs = 0;
    char pname[50], pach = 'n';
    Playing11Node *cur;
    if (strstr(how, "Caught") || strstr(how, "RunOut"))
    {
        while(1){
            cur = bowling_xi;
            printf("  Fielder name: ");
            fgets(fielder, 50, stdin);
            fielder[strcspn(fielder, "\n")] = 0;
            while (cur != NULL) {
                if (strcmp(cur->name, fielder) == 0) {
                    break;
                }
                cur = cur->next;
            }
            if (cur == NULL) {
                printf(C_RED "  Invalid selection.\n" C_RESET);
            } 
            else {
                break; 
            }
        }
        /* Runs before wicket (e.g. last ball had 1 run before catch) */
        if (strstr(how, "RunOut")){
            printf("  Player that got out: ");
            fgets(pname, 50, stdin);
            pname[strcspn(pname, "\n")] = 0;
            printf("  Runs scored on this ball (usually 0): ");
            scanf("%d", &runs);
        }
        printf("  Pass Each Other(y/n): ");
        scanf(" %c", &pach);
        getchar();
    }

    /* §5 — push wicket ball */
    pushBall(&cur_over, runs, "Wicket", 1);
    legalBallBowled(&sb);
    if (runs > 0) {
        addRuns(&sb, runs);
        recordDelivery(striker, runs);
    }
    int player_position = 0;
    BatsmanNode   *temp = striker;
    if (strstr(how, "RunOut")){
        if (strstr(striker->name, pname)){
            temp = striker;
            player_position = 0;
        }
        else{
            temp = striker->next;
            player_position = 1;
        }
    }
    float sr = (temp->balls > 0) ? (temp->runs * 100.0f / temp->balls) : 0.0f;
    float overs_f = sb.overs + sb.balls_this_over / 10.0f;

    /* §6 — record dismissal */
    pushDismissal(&scorecard, temp->name,
                  temp->runs, temp->balls, temp->fours, temp->sixes, sr,
                  how, cur_over.name, fielder,
                  sb.total_runs, overs_f, sb.wickets + 1);

    /* §8 — update numbers */
    addWicket(&sb);
    
    char result[160];
    snprintf(result, sizeof(result), C_RED "WICKET! %s - %s" C_RESET,
             temp->name, how);
    setLastBall(&sb, result);

    printf(C_RED "\n  *** WICKET! %d down ***\n" C_RESET, sb.wickets);

    /* §3 — mark out, find next */
    markOut(batting_xi, temp->name);
    Playing11Node *next = nextBatsman(batting_xi);
    if (!next) {
        printf(C_RED "  All out!\n" C_RESET);
        sb.wickets = 10; /* force end */
        return;
    }
    next->has_batted = 1;

    if (player_position == 0){
        /* §4 — replace dismissed batsman with the next one */
        BatsmanNode *new_bat = makeBatsman(next->name, 1);
        /* non-striker stays; link new batsman in */
        BatsmanNode *nonstriker = temp->next;
        new_bat->next = nonstriker;
        nonstriker->next = new_bat;
        free(temp);
        striker = new_bat;
    }
    else{
        BatsmanNode *new_bat = makeBatsman(next->name, 0);
        striker->next = new_bat;
        new_bat->next = striker;
        free(temp);
        striker = striker;
    }

    /* For run outs, strike doesn't always rotate by default depending on crossing, 
       but if it's an odd number of runs, they naturally rotated before the wicket. 
       We handle odd runs rotation: */
    if (runs % 2 != 0) striker = rotateStrike(striker);

    if (pach == 'y') striker = rotateStrike(striker);

    printf(C_BGREEN "  %s comes in.\n" C_RESET, next->name);
}

static void play_innings(int total_overs)
{
    /* ask for first bowler */
    pick_bowler();
    int over_start_runs = sb.total_runs;
    int over_start_wkts = sb.wickets;

    while (1) {
        /* check end conditions */
        if (sb.wickets >= 10) {
            printf(C_BGREEN "\n  All out!\n" C_RESET); break;
        }
        if (sb.overs >= total_overs) {
            printf(C_BGREEN "\n  Overs complete!\n" C_RESET); break;
        }
        if (sb.target > 0 && sb.total_runs >= sb.target) {
            printf(C_BGREEN "\n  Target reached! Match won!\n" C_RESET); break;
        }

        displayScoreboard(&sb);
        displayBatsmen(striker);
        displayBowler(&cur_over);
        print_menu();

        char input[10]; fgets(input, 10, stdin); input[strcspn(input,"\n")] = 0;
        char c = input[0];

        if (c >= '0' && c <= '6') {
            int runs = c - '0';
            pushBall(&cur_over, runs, "Normal", 1);
            legalBallBowled(&sb);
            addRuns(&sb, runs);

            char desc[20];
            if (runs == 0) snprintf(desc, 20, "Dot ball");
            else if (runs == 4) snprintf(desc, 20, C_BGREEN "FOUR!" C_RESET);
            else if (runs == 6) snprintf(desc, 20, C_BGREEN "SIX!" C_RESET);
            else snprintf(desc, 20, "%d run%s", runs, runs > 1 ? "s" : "");
            setLastBall(&sb, desc);

            recordDelivery(striker, runs);
            if (runs % 2 != 0) striker = rotateStrike(striker);

        } else if (c == 'W' || c == 'w') {
            handle_wicket();

        } else if (c == 'N' || c == 'n') {
            int runs = 0;
            printf("  Runs off no-ball (0 if just penalty): ");
            scanf("%d", &runs); getchar();
            pushBall(&cur_over, runs, "NoBall", 0);
            addExtra(&sb);
            addRuns(&sb, runs);
            setLastBall(&sb, C_BYELLOW "No-ball +1" C_RESET);
            printf(C_BYELLOW "  No-ball — free hit next delivery.\n" C_RESET);

        } else if (c == 'D' || c == 'd') {
            pushBall(&cur_over, 0, "Wide", 0);
            addExtra(&sb);
            setLastBall(&sb, C_BYELLOW "Wide +1" C_RESET);
            printf(C_BYELLOW "  Wide.\n" C_RESET);

        } else if (c == 'U' || c == 'u') {
            printf("  Correct last ball to: (N)o-ball / (W)ide / (C)ancel: ");
            char fix[5]; fgets(fix, 5, stdin);
            if      (fix[0] == 'N' || fix[0] == 'n') correctLastBall(&cur_over, "NoBall");
            else if (fix[0] == 'W' || fix[0] == 'w') correctLastBall(&cur_over, "Wide");
            else printf(C_WHITE "  Cancelled.\n" C_RESET);

        } else if (c == 'C' || c == 'c') {
            displayScorecard(scorecard);
        } else if (c == 'Q' || c == 'q') {
            printf(C_YELLOW "  Innings ended early.\n" C_RESET); break;
        }

        /* over complete? */
        if (isOverComplete(&cur_over)) {
            int runs_this_over = sb.total_runs - over_start_runs;
            int wkts_this_over = sb.wickets - over_start_wkts;
            appendOver(&timeline, sb.overs + 1, cur_over.name, runs_this_over, wkts_this_over);
            completeOver(&sb);
            striker = rotateStrike(striker); /* end-of-over swap */
            
            /* Aggregate total stats for this bowler from the timeline */
            int b_overs = 0, b_runs = 0, b_wkts = 0;
            OverNode *cur_t = timeline;
            while (cur_t) {
                if (strcmp(cur_t->bowler, cur_over.name) == 0) {
                    b_overs++;
                    b_runs += cur_t->runs;
                    b_wkts += cur_t->wickets;
                }
                cur_t = cur_t->next;
            }
            
            printf(C_CYAN "\n  End of over %d.\n" C_RESET, sb.overs);
            printf(C_YELLOW "  %s's spell so far: %d overs, %d runs, %d wickets\n" C_RESET, 
                   cur_over.name, b_overs, b_runs, b_wkts);
                   
            if (sb.overs < total_overs && sb.wickets < 10) {
                pick_bowler();
                over_start_runs = sb.total_runs;
                over_start_wkts = sb.wickets;
            }
        }
    }

    /* End of innings summary */
    printf(C_BGREEN C_BOLD
           "\n  ╔══════════════════════════════════════════╗\n"
           "  ║             END OF INNINGS               ║\n"
           "  ╚══════════════════════════════════════════╝\n" C_RESET);
    displayScoreboard(&sb);
    displayScorecard(scorecard);
    displayTimeline(timeline);
    OverNode *me = mostExpensive(timeline);
    if (me) printf(C_RED "  Most expensive over: #%d by %s (%d runs)\n" C_RESET,
                   me->over_num, me->bowler, me->runs);
}

/* ══════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════ */
int main(void)
{
    printf(C_BGREEN C_BOLD
           "\n  ╔══════════════════════════════════════════════════════════════╗\n"
           "  ║          🏏  CRICKET MATCH ENGINE — DSA PROJECT  🏏          ║\n"
           "  ╚══════════════════════════════════════════════════════════════╝\n"
           C_RESET);

    /* Step 1 — Pick Teams */
    printf(C_CYAN "\nChoose Team 1:\n" C_RESET);
    char teamA_name[50] = "";
    PlayerNode *teamA = get_squad_from_menu("Team 1", teamA_name);

    printf(C_CYAN "\nChoose Team 2:\n" C_RESET);
    char teamB_name[50] = "";
    PlayerNode *teamB = get_squad_from_menu("Team 2", teamB_name);

    /* Step 1.5 — Match history & analysis */
    load_history(teamB_name);
    printf(C_CYAN "\nView opposition analysis (%s vs %s)? (y/n): " C_RESET, teamA_name, teamB_name);
    char ch; scanf(" %c", &ch); getchar();
    if (ch == 'y') analysis_phase(teamA_name);

    /* Step 2 — Toss/Batting Choice */
    printf(C_CYAN C_BOLD
           "\n  ╔══════════════════════════════════════════╗\n"
           "  ║             MATCH SETUP                  ║\n"
           "  ╚══════════════════════════════════════════╝\n" C_RESET);
    printf(C_YELLOW "Which team is batting first?\n" C_RESET);
    printf("  1. %s\n", teamA_name);
    printf("  2. %s\n", teamB_name);
    int bat_choice;
    printf(C_YELLOW "Choose [1/2]: " C_RESET);
    scanf("%d", &bat_choice); getchar();

    char bat_name[50], bowl_name[50];
    if (bat_choice == 1) {
        batting_squad = teamA; bowling_squad = teamB;
        strcpy(bat_name, teamA_name); strcpy(bowl_name, teamB_name);
    } else {
        batting_squad = teamB; bowling_squad = teamA;
        strcpy(bat_name, teamB_name); strcpy(bowl_name, teamA_name);
    }

    /* Step 3 — Format */
    int total_overs = 20;
    printf(C_CYAN "Overs for the innings (20/50): " C_RESET);
    scanf("%d", &total_overs); getchar();

    /* Step 4 — Select XIs */
    batting_xi = select_xi(batting_squad, bat_name);
    bowling_xi = select_xi(bowling_squad, bowl_name);

    /* Step 5 — Open batting: positions 1 & 2 are the openers */
    Playing11Node *op1 = batting_xi, *op2 = batting_xi ? batting_xi->next : NULL;
    if (!op1 || !op2) {
        printf(C_RED "Need at least 2 players in XI.\n" C_RESET);
        return 1;
    }
    op1->has_batted = op2->has_batted = 1;
    BatsmanNode *a = makeBatsman(op1->name, 1);
    BatsmanNode *b = makeBatsman(op2->name, 0);
    initPair(a, b);
    striker = a;

    /* Step 6 — Match */
    initScoreboard(&sb, bat_name, bowl_name, 1, 0);
    printf(C_BGREEN "\n  Innings of %s begins!\n  Openers: %s (striker) & %s\n" C_RESET,
           bat_name, striker->name, striker->next->name);
           
    play_innings(total_overs);

    printf(C_GREEN "\n  Match simulation ended. Thanks for playing! 🏏\n\n" C_RESET);
    return 0;
}
