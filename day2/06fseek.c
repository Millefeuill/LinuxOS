#include <my_head.h>
#define buf_len 1024
int main(int argc, char const *argv[])
{
    /* code */
    FILE *fp = fopen("fseek.txt", "w+");
    if (fp == NULL)
    {
        printf("file open error\n");
        return -1;
    }
    fputs("-------", fp);
    rewind(fp);
    fputc('a',fp);
    fseek(fp,0,SEEK_END);
    fputc('c',fp);
    fseek(fp,-3,SEEK_END);
    fputc('b',fp);
    fseek(fp,0,SEEK_SET);
    int count=0;
    char ch[1024];
    char buf;
    //如果不考虑覆盖
    //int num=ftell(fp);
    while(buf=fgetc(fp),buf!=EOF){
        ch[count++]=buf;
    }
    printf("%d\n",count);
    fseek(fp,0,SEEK_SET);
    fputc('x',fp);
    for(int i=0;i<count;i++){
        fputc(ch[i],fp);
    }
    fclose(fp);
    return 0;
}