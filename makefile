CC := gcc
IFLAGS := -I/usr/local/include -Iinclude/ -Isrc/ -MMD -MP
LFLAGS := -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lwayland-client -lX11
WFLAGS := -Wall -Wextra -Werror
MFLAGS := -std=c23 -fopenmp -O3 -march=native -ffast-math
CFLAGS := $(IFLAGS) $(LFLAGS) $(WFLAGS) $(MFLAGS)

SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

OUT = $(BIN_DIR)/out

.PHONY: all
all: $(OUT)

$(OUT): $(OBJS) | $(BIN_DIR)
	$(CC) $^ -o $@ $(CFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -c $< -o $@ $(CFLAGS)

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

.PHONY: clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

-include $(DEPS)
