#include <my_head.h>
#define buf_len 1024
int main(int argc, char const *argv[])
{
    /* code */
    FILE *fp = fopen("puts.txt", "w");
    if (fp == NULL)
    {
        printf("file open error\n");
        return -1;
    }
    fputs("hello ",fp);
    char buf[buf_len]="world";
    
    fputs(buf,fp);

    fclose(fp);
    return 0;
}