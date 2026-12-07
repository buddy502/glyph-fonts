MAIN_FILES = $(wildcard *.c)
TEST_FILES = $(wildcard test/*.c)

CC = cc
BUILD_DIR = build
RELEASE_DIR = $(BUILD_DIR)/release
TEST_DIR = $(BUILD_DIR)/tests
EXECUTABLE = run
TEST_EXECUTABLE = run_tests

DEPFLAGS = -MMD -MP
CFLAGS  = -O2 -Wall -Wextra -Iheaders $(shell pkg-config --cflags freetype2)
TEST_DEFS = -DRUN_TESTS
LDLIBS  = $(shell pkg-config --libs freetype2)
TEST_LDLIBS = $(LDLIBS) -lcunit

MAIN_OBJECTS = $(MAIN_FILES:%.c=$(RELEASE_DIR)/%.o)
TEST_OBJECTS = $(MAIN_FILES:%.c=$(TEST_DIR)/%.o) $(TEST_FILES:%.c=$(TEST_DIR)/%.o)
DEPS = $(MAIN_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)

all: $(EXECUTABLE)

$(EXECUTABLE): $(MAIN_OBJECTS)
	$(CC) $^ -o $@ $(LDLIBS)

$(TEST_EXECUTABLE): $(TEST_OBJECTS)
	$(CC) $^ -o $@ $(TEST_LDLIBS)

test: $(TEST_EXECUTABLE)
	./$(TEST_EXECUTABLE)

# $(@D) creates the output directory (including build/tests/test) as needed
$(RELEASE_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $< -o $@ $(CFLAGS) $(DEPFLAGS)

$(TEST_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $< -o $@ $(CFLAGS) $(TEST_DEFS) $(DEPFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(EXECUTABLE) $(TEST_EXECUTABLE)

-include $(DEPS)

.PHONY: all test clean
