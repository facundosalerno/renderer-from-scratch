CC      = gcc
CFLAGS_COMMON = -Wall -Wextra -std=c11

MODE ?= release

ifeq ($(MODE),debug)
  # Para debugear compilar con debug y correr con gdb (lldb en macOS):
  # make debug
  # gdb ./build/debug/renderer
  # run          # corre hasta que crashea
  # bt           # backtrace
  # info locals  # valores de las variables locales en ese punto (lldb: v)
  # print p      # imprime una variable cualquiera
  # frame 1      # sube a la funcion caller (lldb: f 1)
  CFLAGS  = $(CFLAGS_COMMON) -g3 -O0 -fno-omit-frame-pointer
  LDFLAGS =
else
  # Para build normal correr con uno de los dos:
  # make build && ./build/release/renderer
  # make run
  CFLAGS  = $(CFLAGS_COMMON) -O2 -DNDEBUG
  LDFLAGS =
endif

BUILD_DIR = build/$(MODE)
TARGET    = $(BUILD_DIR)/renderer

SRCS    = $(wildcard src/*.c)
OBJS    = $(SRCS:src/%.c=$(BUILD_DIR)/%.o)
DEPS    = $(OBJS:.o=.d)

.PHONY: build debug run clean

build: $(TARGET)

debug:
	$(MAKE) MODE=debug build

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ -lm

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build
