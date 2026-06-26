#include <my_head.h>

int main(int argc, char const *argv[])
{
    /* code */

    FILE *fp = fopen("hello.txt", "a+");
    if (fp == NULL)
    {
        printf("file open error\n");
    }
    fputc('a',fp);
    fclose(fp);

    return 0;
}