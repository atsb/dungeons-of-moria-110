# Moria Version 1.10 (CAVE) - Strict ANSI C89 Curses Makefile
# Build on Linux/macOS/BSD with ncurses or curses, or Windows with PDCurses.

CC          = cc
CPPFLAGS    =
CFLAGS      = -std=c89 -pedantic -Wall -O2
LDFLAGS     =
CURSES_LIBS = -lcurses
LIBS        = $(CURSES_LIBS) -lm
TARGET      = moria110

OBJS = main.o tables.o io.o misc.o death.o help.o desc.o files.o save.o \
       create.o generate.o moria.o spells.o wizard.o creature.o scrolls.o \
       potions.o eat.o wands.o staffs.o magic.o prayer.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

$(OBJS): constants.h types.h externs.h

.c.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
