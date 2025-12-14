LEX=Vedaa_Anand.l
LEXC=lex.yy.c

all: lexer

lexer: $(LEX) main.c
	flex $(LEX)
	gcc -o lexer $(LEXC) main.c

clean:
	rm -f lex.yy.c lexer