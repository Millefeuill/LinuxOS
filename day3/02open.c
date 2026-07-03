#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    int fd_r=open("fd_r.txt",O_RDONLY);
    int fd_rp=open("fd_rp.txt",O_RDWR);
    int fd_w=open("fd_w.txt",O_CREAT|O_WRONLY|O_TRUNC,0666);
    int fd_wp=open("fd_wp.txt",O_CREAT|O_RDWR|O_TRUNC,0666);
    int fd_a=open("fd_a.txt",O_CREAT|O_WRONLY|O_APPEND,0666);
    int fd_ap=open("fd_ap.txt",O_CREAT|O_RDWR|O_APPEND,0666);




    close(fd_r);
    close(fd_rp);
    close(fd_w);
    close(fd_wp);
    close(fd_a);
    close(fd_ap);
    return 0;
}
