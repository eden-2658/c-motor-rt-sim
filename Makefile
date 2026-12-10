CC      := clang
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
BUILD   := build

.PHONY: all run clean

all: $(BUILD)/day1_drift

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/day1_drift: src/day1_drift.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

run: $(BUILD)/day1_drift
	./$(BUILD)/day1_drift

clean:
	rm -rf $(BUILD)
