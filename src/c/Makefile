CC=gcc
cflags=-std=c23 -O3 -o
lflags=-Llibs -lchess -lm
SRCDIR=src
INCLUDEDIR=include
BINDIR=bin
EXE=bot_exec

all: dirs $(EXE)

$(EXE): 
	$(CC) $(cflags) $(BINDIR)/$(EXE) $(SRCDIR)/example_bot.c $(lflags) -I$(INCLUDEDIR)

dirs:
	@mkdir -p $(BINDIR)

clean:
	@rm $(BINDIR)/$(EXE)
	@rmdir $(BINDIR)
