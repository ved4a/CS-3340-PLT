LEX=Group15_PA2.l
YACC=Group15_PA2.y
LEXC=lex.yy.c
YACCC=Group15_PA2.tab.c
YACCH=Group15_PA2.tab.h

all: parser

parser: $(YACC) $(LEX) main.c
	bison -d $(YACC)
	flex $(LEX)
	gcc -o parser $(YACCC) $(LEXC) main.c

clean:
	rm -f lex.yy.c $(YACCC) $(YACCH) parser