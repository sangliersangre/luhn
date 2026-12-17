CC      := cc
TARGET  := luhn
SRCS    := luhn.c

# Base options
BASE_CFLAGS := -Wall -Wextra -std=c2x

# Release options
REL_CFLAGS  := -O2 -march=native -mtune=native -flto -DNDEBUG
REL_LDFLAGS := -flto

# Debug options
DBG_CFLAGS  := -O0 -g -Wpedantic -Wcast=qual -Wno-unused-function -fsanitize=address,undefined -fno-omit-frame-pointer
DBG_LDFLAGS := -fsanitize=address,undefined

# Choice
ifeq ($(MAKECMDGOALS),debug)
    BUILD_DIR := build/debug
    CFLAGS    := $(BASE_CFLAGS) $(DBG_CFLAGS)
    LDFLAGS   := $(DBG_LDFLAGS)
else
    BUILD_DIR := build/release
    CFLAGS    := $(BASE_CFLAGS) $(REL_CFLAGS)
    LDFLAGS   := $(REL_LDFLAGS)
endif

OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)

.PHONY: all release debug clean install uninstall

all: release

release: $(BUILD_DIR)/$(TARGET)

debug: $(BUILD_DIR)/$(TARGET)
 
# Compilation with making new directory
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Linking
$(BUILD_DIR)/$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)


clean:
	rm -vrf build

install:
	install -m 755 $(BUILD_DIR)/$(TARGET) /usr/local/bin/luhn

uninstall:
	rm -f /usr/local/bin/luhn


#  vi :set noet:
