#include <my_head.h>
#define buf_len 1024
int main(int argc, char const *argv[])
{
    /* code */
    if(argc!=2)
    {
        return -1;
    }
    FILE *fp = fopen(argv[1], "r");
    int count=0;
    char buf[buf_len];
    if (fp == NULL)
    {
        printf("file open error\n");
    }
    while(fgets(buf,buf_len,fp)!=NULL){
        count++;
    }
    fclose(fp);
    printf("%d ",count);
    printf("%s\n",argv[1]);
    return 0;
}