#include <my_head.h>
sem_t sem_a;
sem_t sem_b;
sem_t sem_c;
void *thread_a_func(void *arg)
{
    while (1)
    {
        sem_wait(&sem_a);
        printf("a\n");
        sleep(1);
        sem_post(&sem_b);
    }
}

// 2. 定义线程B的执行函数（Detached状态，后台默默执行）
void *thread_b_func(void *arg)
{
    while (1)
    {
        sem_wait(&sem_b);
        printf("b\n");
        sleep(1);
        sem_post(&sem_c);
    }
}
void *thread_c_func(void *arg)
{
    while (1)
    {
        sem_wait(&sem_c);
        printf("c\n");
        sleep(1);
        sem_post(&sem_a);
    }
}
int main()
{
    // 3. 声明两个线程句柄 (提示：使用 pthread_t 类型)
    pthread_t tid_a;
    pthread_t tid_b;
    pthread_t tid_c;
    sem_init(&sem_a, 0, 0);
    sem_init(&sem_b, 0, 0);
    sem_init(&sem_c, 0, 0);

    // 4. 创建线程A (提示：使用 pthread_create，第二个参数传 NULL)
    if (pthread_create(&tid_a, NULL, thread_a_func, NULL) != 0)
    {
        perror("thread a error\n");
        return -1;
    }
    // 5. 创建线程B (提示：使用 pthread_create)
    if (pthread_create(&tid_b, NULL, thread_b_func, NULL) != 0)
    {
        perror("thread b error\n");
        return -1;
    }
    if (pthread_create(&tid_c, NULL, thread_c_func, NULL) != 0)
    {
        perror("thread b error\n");
        return -1;
    }
    sem_post(&sem_a);
    pthread_join(tid_a, NULL);
    pthread_join(tid_b, NULL);
    pthread_join(tid_c, NULL);
    return 0;
}