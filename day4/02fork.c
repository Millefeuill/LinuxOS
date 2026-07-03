#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    pid_t pid;
    pid=fork();
    printf("父进程的pid:%d",getpid());
    if(pid==-1){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if(pid==0)
    {
        printf("子进程的pid:%d",getpid());
        sleep(5);
        printf("Child process is exiting with success status.\n");
        exit(EXIT_SUCCESS);
    }
    else if(pid>0)
    {
        int status; 
        pid_t terminated_pid = wait(&status);
        if(terminated_pid==-1)
        {
            perror("wait");
            exit(EXIT_FAILURE);
        }
        
    }
    
}