# ============================================================
#  Makefile — Compilateur ProLang
#  Master 1 USTHB 2025/2026
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -g
FLEX    = flex
BISON   = bison

# Fichiers source
SRCS    = syntaxic.tab.c lex.yy.c \
          table_Hashage.c \
          quad.c \
          optimizer.c \
          codegen.c

OBJS    = $(SRCS:.c=.o)
TARGET  = prolang

.PHONY: all clean run

all: $(TARGET)

# ---- Génération du parseur BISON --------------------------------
syntaxic.tab.c syntaxic.tab.h: syntaxic.y
	$(BISON) -d -v syntaxic.y

# ---- Génération du scanner FLEX ---------------------------------
lex.yy.c: lexical.l syntaxic.tab.h
	$(FLEX) lexical.l

# ---- Compilation des objets -------------------------------------
syntaxic.tab.o: syntaxic.tab.c
	$(CC) $(CFLAGS) -c syntaxic.tab.c

lex.yy.o: lex.yy.c
	$(CC) $(CFLAGS) -c lex.yy.c

table_Hashage.o: table_Hashage.c table_Hashage.h
	$(CC) $(CFLAGS) -c table_Hashage.c

quad.o: quad.c quad.h
	$(CC) $(CFLAGS) -c quad.c

optimizer.o: optimizer.c optimizer.h intermediate.h
	$(CC) $(CFLAGS) -c optimizer.c

codegen.o: codegen.c codegen.h intermediate.h table_Hashage.h
	$(CC) $(CFLAGS) -c codegen.c

# ---- Édition de liens -------------------------------------------
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "==> Compilateur ProLang prêt : ./$(TARGET)"

# ---- Test avec un fichier source ProLang ------------------------
run: $(TARGET)
	@echo "Usage: ./$(TARGET) fichier.pro"

# ---- Nettoyage --------------------------------------------------
clean:
	rm -f $(OBJS) $(TARGET) \
	      syntaxic.tab.c syntaxic.tab.h syntaxic.output \
	      lex.yy.c output.asm
	@echo "Nettoyage effectué."