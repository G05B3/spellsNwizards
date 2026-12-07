CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -g

SRC_DIR = src
TEST_DIR = tests

CARDDB = carddb
VIEWER = card_viewer
DECK_BUILDER = deck_builder
BOARD_VIEWER = board_viewer
DECK_UI = deckui
INITIALSTATE = initialstate
TEST_RULES = $(TEST_DIR)/test_rules

#----------------------------------------------------------
# Every file with a main() goes in ENTRY_SRC. Everything
# else in src/ is shared (LIB_SRC) and linked into every
# program, so new modules need no Makefile changes.
#----------------------------------------------------------

ENTRY_SRC = \
	$(SRC_DIR)/create_cards.c \
	$(SRC_DIR)/card_viewer.c \
	$(SRC_DIR)/deck_builder.c \
	$(SRC_DIR)/board_viewer.c \
	$(SRC_DIR)/deck_ui.c \
	$(SRC_DIR)/initial_state.c

LIB_SRC = $(filter-out $(ENTRY_SRC), $(wildcard $(SRC_DIR)/*.c))

# carddb and deck_builder only need the card loader.
CARDDB_SRC = $(SRC_DIR)/create_cards.c $(SRC_DIR)/cJSON.c

DECK_BUILDER_SRC = \
	$(SRC_DIR)/deck_builder.c \
	$(SRC_DIR)/cards.c \
	$(SRC_DIR)/access.c \
	$(SRC_DIR)/cJSON.c

HEADERS = $(wildcard $(SRC_DIR)/*.h)

PROGRAMS = $(CARDDB) $(VIEWER) $(DECK_BUILDER) $(BOARD_VIEWER) $(DECK_UI) $(INITIALSTATE)

all: $(PROGRAMS)

$(CARDDB): $(CARDDB_SRC)
	$(CC) $(CFLAGS) $^ -o $@

$(DECK_BUILDER): $(DECK_BUILDER_SRC)
	$(CC) $(CFLAGS) $^ -o $@

$(VIEWER): $(SRC_DIR)/card_viewer.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(filter %.c, $^) -o $@

$(BOARD_VIEWER): $(SRC_DIR)/board_viewer.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(filter %.c, $^) -o $@

$(DECK_UI): $(SRC_DIR)/deck_ui.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(filter %.c, $^) -o $@

$(INITIALSTATE): $(SRC_DIR)/initial_state.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(filter %.c, $^) -o $@

#----------------------------------------------------------
# Tests: headless rule tests (no renderer attached).
#----------------------------------------------------------

$(TEST_RULES): $(TEST_DIR)/test_rules.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(filter %.c, $^) -o $@

test: $(TEST_RULES)
	./$(TEST_RULES)

clean:
	rm -f $(PROGRAMS) $(TEST_RULES)

run: $(VIEWER)
	./$(VIEWER)

run_deck_builder: $(DECK_BUILDER)
	./$(DECK_BUILDER)

.PHONY: all clean run run_deck_builder test
