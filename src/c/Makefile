CC=gcc
cflags=-std=c2x -O3 -o
lflags=-Llibs -lchess -lm
SRCDIR=src
INCLUDEDIR=include
BINDIR=bin
EXE=bot_exec

JAVA=/usr/bin/java -jar
TOKNT=${HOME}/Downloads/toknt.jar

all: dirs $(EXE) randy siamese_hedgehog agressive predictive

$(EXE): 
	$(CC) $(cflags) $(BINDIR)/$(EXE) $(SRCDIR)/example_bot.c $(lflags) -I$(INCLUDEDIR)

randy:
	$(CC) $(cflags) $(BINDIR)/randy $(SRCDIR)/randy.c $(lflags) -I$(INCLUDEDIR)

siamese_hedgehog:
	$(CC) $(cflags) $(BINDIR)/siamese_hedgehog $(SRCDIR)/siamese_hedgehog.c $(lflags) -I$(INCLUDEDIR)

agressive:
	$(CC) $(cflags) $(BINDIR)/agressive $(SRCDIR)/agressive.c $(lflags) -I$(INCLUDEDIR)

predictive:
	$(CC) $(cflags) $(BINDIR)/predictive $(SRCDIR)/predictive.c $(lflags) -I$(INCLUDEDIR)

dirs:
	@mkdir -p $(BINDIR)

tokens:
	@$(JAVA) $(TOKNT) $(SRCDIR)/example_bot.c
	@$(JAVA) $(TOKNT) $(SRCDIR)/randy.c
	@$(JAVA) $(TOKNT) $(SRCDIR)/siamese_hedgehog.c
	@$(JAVA) $(TOKNT) $(SRCDIR)/agressive.c
	@$(JAVA) $(TOKNT) $(SRCDIR)/predictive.c

clean:
	@rm -f $(BINDIR)/*
	@rmdir $(BINDIR)
