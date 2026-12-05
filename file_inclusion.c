#include <stdio.h>
#include <string.h>

void file_inclusion(FILE *fp, FILE *output)
{
    char line[1000];
    char path[200];
    char header[100];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strncmp(line, "#include", 8) == 0)
        {
            int i = 8, j = 0;

            while (line[i] == ' ' || line[i] == '\t')
                i++;

            if (line[i] == '<' || line[i] == '"')
            {
                char end = (line[i] == '<') ? '>' : '"';
                i++;

                while (line[i] != end && line[i] != '\0')
                    header[j++] = line[i++];

                header[j] = '\0';

                snprintf(path, sizeof(path),
                         "/usr/include/%s", header);

                FILE *hfp = fopen(path, "r");

                if (hfp == NULL)
                {
                    printf("Header not found: %s\n", path);
                    continue;
                }

                char hline[1000];

                while (fgets(hline, sizeof(hline), hfp) != NULL)
                    fputs(hline, output);

                fclose(hfp);
            }
        }
        else
        {
            fputs(line, output);
        }
    }
}
