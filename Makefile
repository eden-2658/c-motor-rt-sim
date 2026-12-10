CC      := clang
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
LDFLAGS := -lm
BUILD   := build

.PHONY: all timing motor clean

all: $(BUILD)/timing_bench $(BUILD)/motor_demo

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/timing_bench: src/timing_bench.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/motor_demo: src/motor_demo.c src/motor.c src/motor.h | $(BUILD)
	$(CC) $(CFLAGS) src/motor_demo.c src/motor.c -o $@ $(LDFLAGS)

timing: $(BUILD)/timing_bench
	./$(BUILD)/timing_bench

motor: $(BUILD)/motor_demo
	./$(BUILD)/motor_demo

clean:
	rm -rf $(BUILD)
