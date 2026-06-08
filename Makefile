.PHONY: run all test clean

SHELL=/bin/sh

BUILD = build
CFLAGS := $(CFLAGS) -Isrc
LDFLAGS := $(LDFLAGS) -lm -pthread

EXE = main
SRC = $(shell find src -type f -name "*.c")
OBJ := $(SRC:%.c=$(BUILD)/%.o)

all: $(OBJ) $(EXE)

run: $(EXE)
	./$(EXE)

compile_commands.json: clean
	@bear -- $(MAKE)

$(EXE): $(OBJ)
	@echo $@
	@$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	@echo $@
	@$(CC) $(CFLAGS) -MMD -c $< -o $@

-include $(OBJ:.o=.d)

clean:
	rm -rf $(BUILD) $(EXE)
