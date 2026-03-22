# Makefile — Cricket DSA Project (Simplified)
# ──────────────────────────────────────────────────────────────
# make              → build full match engine  (./cricket)
# make test_squad   → §1 standalone test
# make test_match   → §2 standalone test
# make test_p11     → §3 standalone test
# make test_bat     → §4 standalone test
# make test_bowler  → §5 standalone test
# make test_scorecard → §6 standalone test
# make test_timeline  → §7 standalone test
# make all_tests    → build all standalone tests at once
# make clean        → remove all binaries

CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

SRCS = squad.c match_history.c playing11.c batsmen.c \
       bowler.c scorecard.c over_timeline.c scoreboard.c

HDRS = cricket.h squad.h match_history.h playing11.h batsmen.h \
       bowler.h scorecard.h over_timeline.h scoreboard.h

# ── Full match engine ──────────────────────────────────────────
cricket: main.c $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o cricket main.c $(SRCS)
	@echo "✓ Built: ./cricket"

# ── Standalone DS tests ────────────────────────────────────────
test_squad: squad.c squad.h
	$(CC) $(CFLAGS) -DTEST_SQUAD -o test_squad squad.c
	@echo "✓ Built: ./test_squad"

test_match: match_history.c match_history.h
	$(CC) $(CFLAGS) -DTEST_MATCH -o test_match match_history.c
	@echo "✓ Built: ./test_match"

test_p11: playing11.c playing11.h
	$(CC) $(CFLAGS) -DTEST_P11 -o test_p11 playing11.c
	@echo "✓ Built: ./test_p11"

test_bat: batsmen.c batsmen.h
	$(CC) $(CFLAGS) -DTEST_BAT -o test_bat batsmen.c
	@echo "✓ Built: ./test_bat"

test_bowler: bowler.c bowler.h
	$(CC) $(CFLAGS) -DTEST_BOWLER -o test_bowler bowler.c
	@echo "✓ Built: ./test_bowler"

test_scorecard: scorecard.c scorecard.h
	$(CC) $(CFLAGS) -DTEST_SCORECARD -o test_scorecard scorecard.c
	@echo "✓ Built: ./test_scorecard"

test_timeline: over_timeline.c over_timeline.h
	$(CC) $(CFLAGS) -DTEST_TIMELINE -o test_timeline over_timeline.c
	@echo "✓ Built: ./test_timeline"

all_tests: test_squad test_match test_p11 test_bat \
           test_bowler test_scorecard test_timeline
	@echo "✓ All standalone tests built."

clean:
	rm -f cricket test_squad test_match test_p11 test_bat \
	      test_bowler test_scorecard test_timeline
	@echo "✓ Cleaned."

.PHONY: clean all_tests
