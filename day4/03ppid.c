#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    pid_t pid;
    pid=fork();
    //printf("父进程的pid:%d",getpid());
    if(pid==-1){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if(pid==0)
    {
        printf("S1:子进程的pid:%d,父进程的pid:%d\n",getpid(),getppid());
        exit(EXIT_SUCCESS);
    }
    else if(pid>0)
    {
        printf("P: pid:%d,ppid:%d\n",getpid(),getppid());
        int num;
        while(1){
           num = waitpid(-1, NULL, WNOHANG);
           if(num == 0){
                printf("P: 休眠 1s 再回收 \n");
                sleep(1);
           }else if(num == pid){
                printf("P: 成功回收子进程的资源 \n");
                break;
           }else if(num == -1){
                printf("P: waitpid error \n");
                break;
           }
        }

        
    }
    
}