MAIN_FILES = $(wildcard *.c)

CC = x86_64-w64-mingw32-gcc
BUILD_DIR = build
EXECUTABLE = run

FT_PREFIX = $(HOME)/mingw-sysroot

DEPFLAGS = -MMD -MP
CFLAGS = -O2 -Wall -Wextra -Iheaders -I$(FT_PREFIX)/include/freetype2
LDLIBS = -L$(FT_PREFIX)/lib -lfreetype -luser32 -lgdi32

MAIN_OBJECTS = $(MAIN_FILES:%.c=$(BUILD_DIR)/%.o)
DEPS = $(MAIN_OBJECTS:.o=.d)

MAIN_OBJECTS = $(MAIN_FILES:%.c=$(BUILD_DIR)/%.o)

all: $(EXECUTABLE)

$(EXECUTABLE): $(MAIN_OBJECTS)
	$(CC) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(EXECUTABLE)

-include $(DEPS)
