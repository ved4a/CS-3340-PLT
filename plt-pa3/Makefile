# Makefile for Group15_PA3
# nanoPascal to 3-Address Code Translator
# Group 15: Vedaa Anand, Riday Chatterjee, Jiyen Khullar

# File names
LEX = Group15_PA3.l
YACC = Group15_PA3.y
TRANSLATOR_H = Group15_PA3_translator.h
TRANSLATOR_C = Group15_PA3_translator.c

# Generated files
LEXC = lex.yy.c
YACCC = Group15_PA3.tab.c
YACCH = Group15_PA3.tab.h

# Test files
INPUT = Group15_PA3.np
OUTPUT = Group15_PA3_quads.out

# Compiler settings
CC = gcc
CFLAGS = -Wall -g

# Target executable
TARGET = translator

# Default target
all: $(TARGET)

# Build the translator
$(TARGET): $(YACC) $(LEX) $(TRANSLATOR_C) $(TRANSLATOR_H)
	bison -d $(YACC)
	flex $(LEX)
	$(CC) $(CFLAGS) -o $(TARGET) $(YACCC) $(LEXC) $(TRANSLATOR_C) -lfl

# Run the translator on the test input
test: $(TARGET)
	./$(TARGET) $(INPUT) $(OUTPUT)
	@echo "Output generated in $(OUTPUT)"
	@echo ""
	@cat $(OUTPUT)

# Clean generated files
clean:
	rm -f $(LEXC) $(YACCC) $(YACCH) $(TARGET) $(OUTPUT)

# Rebuild everything
rebuild: clean all

.PHONY: all test clean rebuild
