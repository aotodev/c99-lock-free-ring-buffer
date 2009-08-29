# toolchain & flags
CC := gcc
CFLAGS := -std=gnu99 -Wall -Wextra -O3 -pthread

# -MMD -MP
DEPFLAGS := -MMD -MP

# project files
TARGET := ring_buffer_test
SRCS := main.c ring_buffer.c
OBJS := $(SRCS:.c=.o)
DEPS := $(OBJS:.o=.d)

# build rules
.PHONY: all
all: $(TARGET)

# link
$(TARGET): $(OBJS)
	@echo "  LINK    $@"
	$(CC) $(CFLAGS) -o $@ $^

# compile
%.o: %.c
	@echo "  CC      $@"
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# cleanup
.PHONY: clean
clean:
	@echo "  CLEAN"
	rm -f $(TARGET) $(OBJS) $(DEPS)

#dependency tracking (include auto-generated .d files)
-include $(DEPS)
