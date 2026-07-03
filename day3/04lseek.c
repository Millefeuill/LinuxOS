#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    int fd=open("04test.txt",O_CREAT|O_RDWR|O_TRUNC,0666);

    lseek(fd,10,SEEK_SET);
    char buf[1];
    // buf[0]='a';
    // write(fd,buf,1);
    write(fd,"a",1);
    lseek(fd,20,SEEK_CUR);
    // char buf_str[20];
    // strcpy(buf_str,"hello");
    //write(fd,buf_str,strlen(buf_str));
    write(fd,"hello",5);
   
    // lseek(fd,0,SEEK_SET);
    // int end_flag;
    // int count=0;
    
    // while(end_flag=read(fd,buf,1),end_flag>0){
    //     count++;
    // }
    // printf("%d\n",count);
    int len=lseek(fd,0,SEEK_END);
    printf("%d\n",len);
    close(fd);
    return 0;
}