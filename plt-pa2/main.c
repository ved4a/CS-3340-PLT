#include <stdio.h>

extern FILE *yyin;
extern int yyparse(void);

int main(int argc, char **argv)
{
    if (argc > 1)
    {
        yyin = fopen(argv[1], "r");
        if (!yyin)
        {
            perror("fopen");
            return 1;
        }
    }

    if (yyparse() == 0)
    {
        printf("Parsed successfully.\n");
    }

    if (argc > 1)
    {
        fclose(yyin);
    }
    return 0;
}
