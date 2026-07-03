#include <my_head.h>

typedef struct msg
{
    /* data */
    pid_t pid;
    char* str;
}msg_t;


void * test(void * arg){
    msg_t* msg=(msg_t*)arg;
    printf("进程%d msg:%s",msg->pid,msg->str);

}

int main(int argc, char const *argv[])
{
    pthread_t tid;
    msg_t test_msg={getpid(),"我是 子 线程 \n"};
    int res=pthread_create(&tid,NULL,test,&test_msg);
    
    if(res!=0){
        printf("pthread_create error\n");
        return -1;
    }
    //printf("%ld\n",tid);
    sleep(1);
    printf("我是 父 线程 \n");
    return 0;
}