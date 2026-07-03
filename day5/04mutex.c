#include <my_head.h>

pthread_mutex_t lock;

int money = 1000;

void *test1(void *arg)
{

    while (1)
    {
        sleep(1);
        pthread_mutex_lock(&lock); // 上锁
        if (money >= 50)
        {

            money -= 50;
            printf("laoma     取走  50 元 剩余 %d \n", money);
            pthread_mutex_unlock(&lock); // 解锁
        }
        else
        {
            printf("laoma 取钱 失败 \n");
            pthread_mutex_unlock(&lock); // 解锁
            break;
        }
    }
}

void *test2(void *arg)
{
    while (1)
    {
        sleep(1);
        pthread_mutex_lock(&lock); // 上锁
        if (money >= 100)
        {
            money -= 100;
            printf("zhangsan 取走  100 元 剩余 %d \n", money);
            pthread_mutex_unlock(&lock); // 解锁
        }
        else
        {
            printf("zhangsan 取钱 失败 \n");
            pthread_mutex_unlock(&lock); // 解锁
            break;
        }
    }
}

int main(int argc, char const *argv[])
{
    pthread_mutex_init(&lock, NULL);

    pthread_t tid1, tid2, tid3;

    int ret = 0;
    if ((ret = pthread_create(&tid1, NULL, test1, NULL) != 0))
    {
        exit(-1);
    }
    if ((ret = pthread_create(&tid2, NULL, test2, NULL) != 0))
    {
        return (-1);
    }

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    pthread_mutex_destroy(&lock);

    return 0;
}