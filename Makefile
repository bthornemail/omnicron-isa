CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -O2

INCLUDE  = -Iinclude

SRC_DIR  = src
TEST_DIR = tests
BUILD_DIR = build

LIB_SRC  = $(SRC_DIR)/cell.c
LIB_OBJ  = $(SRC_DIR)/cell.o

.PHONY: all clean test

all: $(BUILD_DIR)/test_scope4

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(LIB_OBJ): $(LIB_SRC) include/omnicron_cell.h include/omnicron_isa.h
	$(CC) $(CFLAGS) $(INCLUDE) -c $(LIB_SRC) -o $(LIB_OBJ)

$(BUILD_DIR)/test_scope4: $(LIB_OBJ) $(TEST_DIR)/test_scope4.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) $(LIB_OBJ) $(TEST_DIR)/test_scope4.c -o $(BUILD_DIR)/test_scope4

test: $(BUILD_DIR)/test_scope4
	./$(BUILD_DIR)/test_scope4

clean:
	rm -rf $(BUILD_DIR) $(SRC_DIR)/*.o
