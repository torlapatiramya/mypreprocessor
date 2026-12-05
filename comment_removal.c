#include <stdio.h>

void comment_removal(FILE *fp, FILE *tp)
{
    int c, next;

    if (fp == NULL || tp == NULL)
    {
        printf("File opening failed\n");
        return;
    }

    while ((c = fgetc(fp)) != EOF)
    {
        if (c == '"')
        {
            fputc(c, tp);
            while ((c = fgetc(fp)) != EOF)
            {
                fputc(c, tp);
                if (c == '\\')
                {
                    next = fgetc(fp);
                    if (next != EOF)
                        fputc(next, tp);
                }
                else if (c == '"')
                {
                    break;
                }
            }
        }
        else if (c == '/')
        {
            next = fgetc(fp);
            if (next == '/')
            {
                while ((c = fgetc(fp)) != EOF && c != '\n');
                if (c == '\n')
                    fputc('\n', tp);
            }
            else if (next == '*')
            {
                while ((c = fgetc(fp)) != EOF)
                {
                    if (c == '*')
                    {
                        next = fgetc(fp);
                        if (next == '/')
                        {
                            fputc(' ', tp);
                            break;
                        }
                        else if (next != EOF)
                        {
                            ungetc(next, fp);
                        }
                    }
                }
            }
            else
            {
                fputc('/', tp);
                if (next != EOF)
                    fputc(next, tp);
            }
        }
        else
        {
            fputc(c, tp);
        }
    }
}
