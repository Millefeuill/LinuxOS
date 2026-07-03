#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    int fd_src=open(argv[1],O_RDONLY);
    int fd_dest=open(argv[2],O_CREAT|O_WRONLY|O_TRUNC,0666);
    char buf[1];
    int isempty=-1;
    while(isempty=read(fd_src,buf,1),isempty!=0){
        write(fd_dest,buf,1);
    }

    close(fd_src);
    close(fd_dest);

    return 0;
}