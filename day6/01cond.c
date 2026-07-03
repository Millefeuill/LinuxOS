#include <my_head.h>

//定义一个锁 条件变量
pthread_mutex_t lock;
pthread_cond_t cond;

//生产者
void * test1(void *arg){
    while (1)
    {
        sleep(3);

        //上锁
        pthread_mutex_lock(&lock);
#if 0
        printf("我是生产者线程 %ld 生产了 一个发动机 \n", pthread_self());
        //3S 生产一个发动机 
        pthread_cond_signal(&cond);
#else
        printf("我是生产者线程 %ld 生产了 n个发动机 \n", pthread_self());
        pthread_cond_broadcast(&cond);
#endif

        //解锁
        pthread_mutex_unlock(&lock);
    }
    

}

//消费者
void * test2(void *arg){

    while(1){
        //获取锁
        pthread_mutex_lock(&lock);

        //完成前置的任务 初始化  喷漆
        printf("我是消费者线程 %ld 已经完成了前置的任务 正在等待发动机 \n", pthread_self());
        pthread_cond_wait(&cond, &lock);

        //后续任务 
        printf("我是消费者线程 %ld 已经获取到发动机 完成全部任务 \n", pthread_self());

        //解锁
        pthread_mutex_unlock(&lock);

    }
    
}

int main(int argc, char const *argv[])
{
    //初始化条件变量 锁
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    //创建线程
    pthread_t tid1, tid2, tid3, tid4, tid5;

    if(pthread_create(&tid1, NULL, test1, NULL) != 0){
        exit(-1);
    }
    if(pthread_create(&tid2, NULL, test2, NULL) != 0){
        exit(-1);
    }
    if(pthread_create(&tid3, NULL, test2, NULL) != 0){
        exit(-1);
    }
    if(pthread_create(&tid4, NULL, test2, NULL) != 0){
        exit(-1);
    }
    if(pthread_create(&tid5, NULL, test2, NULL) != 0){
        exit(-1);
    }


    pthread_join(tid1, NULL);
    
    
    return 0;
}
