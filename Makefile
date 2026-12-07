# Makefile - Labirinto BFS (raylib)
# Uso: make | make run | make clean

CC      = gcc
CFLAGS  = -Wall -Wextra -O2
TARGET  = labirinto
SRC     = frontend.c
DEPS    = main.c

# Detecta o sistema operacional
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    LDLIBS  = -lraylib -lopengl32 -lgdi32 -lwinmm
    RM      = del /Q
else
    UNAME := $(shell uname -s)
    ifeq ($(UNAME),Darwin)
        # macOS: usa pkg-config se disponível
        CFLAGS += $(shell pkg-config --cflags raylib 2>/dev/null)
        LDLIBS  = $(shell pkg-config --libs raylib 2>/dev/null || echo -lraylib) \
                  -framework IOKit -framework Cocoa -framework OpenGL
    else
        LDLIBS  = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    endif
    RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRC) $(DEPS)
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) $(TARGET)

.PHONY: all run clean