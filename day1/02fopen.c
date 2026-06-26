#include <my_head.h>

int main(int argc, char const *argv[])
{
    /* code */
    FILE*fp=fopen("hello.txt","w");
    if(fp==NULL){
        printf("file open error\n");
    }
    if(fclose(fp)==0){
        printf("file close ok\n");
    }
    return 0;
}