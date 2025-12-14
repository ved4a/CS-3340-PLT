CC = gcc
CFLAGS = -Wall -g
LEX = flex
YACC = bison

TARGET = compiler
SOURCES = Vedaa_Anand_PA4_translator.c
LEX_SOURCE = Vedaa_Anand_PA4.l
YACC_SOURCE = Vedaa_Anand_PA4.y

LEX_OUTPUT = lex.yy.c
YACC_OUTPUT = Vedaa_Anand_PA4.tab.c
YACC_HEADER = Vedaa_Anand_PA4.tab.h

OBJECTS = $(SOURCES:.c=.o) $(LEX_OUTPUT:.c=.o) $(YACC_OUTPUT:.c=.o)

all: $(TARGET)

$(TARGET): $(YACC_OUTPUT) $(LEX_OUTPUT) $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(YACC_OUTPUT) $(LEX_OUTPUT) -lfl

$(YACC_OUTPUT) $(YACC_HEADER): $(YACC_SOURCE)
	$(YACC) -d $(YACC_SOURCE)

$(LEX_OUTPUT): $(LEX_SOURCE) $(YACC_HEADER)
	$(LEX) $(LEX_SOURCE)

test: $(TARGET)
	@echo "Running test cases..."
	@for i in 1 2 3 4 5; do \
		if [ -f p$$i.np ]; then \
			echo "Testing p$$i.np..."; \
			./$(TARGET) p$$i.np; \
			mv Vedaa_Anand_PA4_quads.out Vedaa_Anand_PA4_quads$$i.out; \
			mv Vedaa_Anand_PA4_quads.asm Vedaa_Anand_PA4_quads$$i.asm; \
		fi \
	done

clean:
	rm -f $(TARGET) $(OBJECTS) $(LEX_OUTPUT) $(YACC_OUTPUT) $(YACC_HEADER)
	rm -f *.out *.asm
	rm -f *.o

.PHONY: all test clean