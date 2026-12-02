C_FILES = $(wildcard *.c)
CC = cc
BUILD_DIR = build
EXECUTABLE = run

REBUILD = -MMD -MP
FLAGS = -O2 -Wall -Wextra

OBJECTS = $(C_FILES:%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJECTS:.o=.d)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ -o $@ $(FLAGS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) -c $< -o $@ $(FLAGS) $(REBUILD)

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

.PHONY: all clean
