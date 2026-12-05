#include <stdio.h>
#include <string.h>
#include <ctype.h>

void macro_handler(FILE *fp, FILE *tp)
{
    int ch, i, m;
    char dir[50];
    char macros[100][100];
    char values[100][100];
    char word[100];
    int count = 0;

    if (fp == NULL || tp == NULL)
    {
        printf("File not found\n");
        return;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch == '#')
        {
            i = 0;
            while ((ch = fgetc(fp)) == ' ' || ch == '\t');

            while (ch != ' ' && ch != '\t' && ch != '\n' && ch != EOF)
            {
                dir[i++] = ch;
                ch = fgetc(fp);
            }
            dir[i] = '\0';

            if (strcmp(dir, "define") == 0 && count < 100)
            {
                i = 0;
                while ((ch = fgetc(fp)) == ' ' || ch == '\t');

                while (ch != ' ' && ch != '\t' && ch != '\n' && ch != EOF)
                {
                    macros[count][i++] = ch;
                    ch = fgetc(fp);
                }
                macros[count][i] = '\0';

                while (ch == ' ' || ch == '\t')
                    ch = fgetc(fp);

                i = 0;
                if (ch != '\n' && ch != EOF)
                {
                    while (ch != '\n' && ch != EOF)
                    {
                        values[count][i++] = ch;
                        ch = fgetc(fp);
                    }
                }
                values[count][i] = '\0';
                count++;
            }
            else
            {
                fputc('#', tp);
                fputs(dir, tp);
                if (ch != EOF)
                    fputc(ch, tp);
            }
        }
        else if (ch == '"')
        {
            fputc(ch, tp);
            while ((ch = fgetc(fp)) != EOF)
            {
                fputc(ch, tp);
                if (ch == '\\')
                {
                    ch = fgetc(fp);
                    if (ch != EOF)
                        fputc(ch, tp);
                }
                else if (ch == '"')
                {
                    break;
                }
            }
        }
        else if (ch == '\'')
        {
            fputc(ch, tp);
            while ((ch = fgetc(fp)) != EOF)
            {
                fputc(ch, tp);
                if (ch == '\\')
                {
                    ch = fgetc(fp);
                    if (ch != EOF)
                        fputc(ch, tp);
                }
                else if (ch == '\'')
                {
                    break;
                }
            }
        }
        else if (isalpha(ch) || ch == '_')
        {
            i = 0;
            while (isalnum(ch) || ch == '_')
            {
                word[i++] = ch;
                ch = fgetc(fp);
            }
            word[i] = '\0';

            int found = 0;
            for (m = count - 1; m >= 0; m--)
            {
                if (strcmp(word, macros[m]) == 0)
                {
                    fputs(values[m], tp);
                    found = 1;
                    break;
                }
            }
            if (!found)
                fputs(word, tp);

            if (ch != EOF)
                ungetc(ch, fp);
        }
        else
        {
            fputc(ch, tp);
        }
    }
}
