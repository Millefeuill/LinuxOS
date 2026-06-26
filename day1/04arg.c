#include <my_head.h>

int main(int argc, char const *argv[])
{
    /* code */
    for (int i=1;i<argc;i++)
    {
        FILE *fp = fopen(argv[i], "a+");
        if (fp == NULL)
        {
            printf("file open error\n");
            continue;
        }
        int file_char;
        while (file_char = fgetc(fp), file_char != EOF)
        {
            printf("%c", file_char);
        }
        fclose(fp);
    }
    return 0;
}