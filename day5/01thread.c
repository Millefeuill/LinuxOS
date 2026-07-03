#include <my_head.h>

void * test(void * arg){
    printf("我是 子 线程 \n");

}

int main(int argc, char const *argv[])
{
    pthread_t tid = 0;

    //创建线程      线程号  线程属性 线程处理函数  给线程处理函数传参
    int ret  =  pthread_create(&tid, NULL, test, NULL);
    if(ret != 0){
        printf("pthread_create error\n");
        return -1;
    }
    printf("%ld \n", tid);
    sleep(1);

    printf("我是 主 线程  \n");

    return 0;
}