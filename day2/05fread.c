#include <my_head.h>
#define buf_len 1024
int main(int argc, char const *argv[])
{
    /* code */
    FILE *fp = fopen("fread.txt", "w+");
    if (fp == NULL)
    {
        printf("file open error\n");
        return -1;
    }
    char buf[32] = "hello world!";
    char recv[32];
    
    int num = fwrite(buf, 1, 10240, fp);
    printf("%d", num);
    fread(fp,1,10240,recv);
    fclose(fp);
    return 0;
}