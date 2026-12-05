#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("Usage: ./mypreprocessor inputfile.c\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    FILE *temp1 = tmpfile();
    FILE *temp2 = tmpfile();
    char output[100];
    char line[200];
    char filename[100];
    if (fp == NULL)
    {
        printf("file not found:\n");
        return 1;
    }

    strcpy(output, argv[1]);

    /* Change .c extension to .i */
    int i = strlen(output) - 1;
    while (i >= 0 && output[i] != '.')
        i--;

    if (i >= 0)
        strcpy(output + i, ".i");
    else
        strcat(output, ".i");

    FILE *tp = fopen(output, "w");
    if (tp == NULL)
    {
        printf("file not found:\n");
        fclose(fp);
        return 1;
    }
    file_inclusion(fp, temp1);
    rewind(temp1);
    comment_removal(temp1, temp2);
    rewind(temp2);
    macro_handler(temp2, tp);

    fclose(temp1);
    fclose(temp2);
    fclose(fp);
    fclose(tp);

    return 0;
}
