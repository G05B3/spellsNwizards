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
BALANCE = $(TEST_DIR)/balance
GAME = spellsnwizards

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
# The game in a window (raylib), or in the terminal with
# --terminal. `make gui` downloads and builds raylib the
# first time (needs the X11 / OpenGL development headers,
# see CLAUDE.md). src/gui/ is only compiled here, so the
# terminal programs never need raylib.
#----------------------------------------------------------

RAYLIB_VERSION = 5.5
RAYLIB_DIR = third_party/raylib-$(RAYLIB_VERSION)
RAYLIB_LIB = $(RAYLIB_DIR)/src/libraylib.a
# Extra flags for building raylib (e.g. CUSTOM_CFLAGS=-I...).
RAYLIB_MAKE_FLAGS ?=

GUI_SRC = $(wildcard $(SRC_DIR)/gui/*.c)
GUI_HEADERS = $(wildcard $(SRC_DIR)/gui/*.h)
GUI_LIBS = -lm -lpthread -ldl -lrt

$(RAYLIB_LIB):
	mkdir -p third_party
	curl -L https://github.com/raysan5/raylib/archive/refs/tags/$(RAYLIB_VERSION).tar.gz | tar -xz -C third_party
	$(MAKE) -C $(RAYLIB_DIR)/src PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC $(RAYLIB_MAKE_FLAGS)

raylib: $(RAYLIB_LIB)

$(GAME): $(GUI_SRC) $(LIB_SRC) $(HEADERS) $(GUI_HEADERS) $(RAYLIB_LIB)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(RAYLIB_DIR)/src $(filter %.c, $^) $(RAYLIB_LIB) $(GUI_LIBS) -o $@

gui: $(GAME)

#----------------------------------------------------------
# Tests: headless rule tests (no renderer attached).
#----------------------------------------------------------

$(TEST_RULES): $(TEST_DIR)/test_rules.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(filter %.c, $^) -o $@

test: $(TEST_RULES)
	./$(TEST_RULES)

# AI-vs-AI statistics for balancing: writes balance_report.md.
$(BALANCE): $(TEST_DIR)/balance.c $(LIB_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(filter %.c, $^) -o $@

balance: $(BALANCE)
	./$(BALANCE) balance_report.md

clean:
	rm -f $(PROGRAMS) $(TEST_RULES) $(BALANCE) $(GAME)

run: $(VIEWER)
	./$(VIEWER)

run_deck_builder: $(DECK_BUILDER)
	./$(DECK_BUILDER)

.PHONY: all clean run run_deck_builder test balance gui raylib
