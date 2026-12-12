CC = gcc
INCLUDES = -Iheaders -Iheaders/file -Iheaders/io -Iheaders/menu -Iheaders/stack
CFLAGS = -Wall -Wextra -std=c11 -g $(INCLUDES)

BUILD_DIR = build

COMMON_SRCS = src/file/file.c \
              src/io/io.c \
              src/menu/menu.c \
              src/stack/sort.c \
              src/stack/stack.c

COMMON_OBJS = $(addprefix $(BUILD_DIR)/, $(notdir $(COMMON_SRCS:.c=.o)))

VPATH = . src/file src/io src/menu src/stack

TARGET_APP = $(BUILD_DIR)/lab3
TARGET_BENCH = $(BUILD_DIR)/bench

all: $(TARGET_APP) $(TARGET_BENCH)

$(TARGET_APP): $(BUILD_DIR)/main.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(TARGET_BENCH): $(BUILD_DIR)/benchmark.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/main.o: main.c headers/file/file.h headers/menu/menu.h headers/stack/sort.h headers/stack/stack.h headers/io/io.h
$(BUILD_DIR)/benchmark.o: benchmark.c headers/stack/sort.h headers/stack/stack.h
$(BUILD_DIR)/file.o: src/file/file.c headers/file/file.h headers/stack/stack.h headers/io/io.h
$(BUILD_DIR)/io.o: src/io/io.c headers/io/io.h headers/stack/stack.h
$(BUILD_DIR)/menu.o: src/menu/menu.c headers/menu/menu.h headers/file/file.h headers/stack/sort.h headers/stack/stack.h headers/io/io.h
$(BUILD_DIR)/sort.o: src/stack/sort.c headers/stack/sort.h headers/stack/stack.h
$(BUILD_DIR)/stack.o: src/stack/stack.c headers/stack/stack.h

clean:
	rm -rf $(BUILD_DIR) results.csv chart.png

.PHONY: all clean

