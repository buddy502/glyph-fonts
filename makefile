MAIN_FILES = $(wildcard *.c)
TEST_FILES = $(wildcard test/*.c)

CC = cc
BUILD_DIR = build
EXECUTABLE = run

REBUILD = -MMD -MP
FLAGS = -O2 -Wall -Wextra -lcunit

HEADERS = -Iheaders

OBJECTS = $(MAIN_FILES:%.c=$(BUILD_DIR)/%.o) $(TEST_FILES:%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJECTS:.o=.d)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ -o $@ $(FLAGS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@mkdir -p $(@D) # yea claude you got that, smh my head bro
	$(CC) -c $< -o $@ $(FLAGS) $(REBUILD) $(HEADERS)

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

.PHONY: all clean
