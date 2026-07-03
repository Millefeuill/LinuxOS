#include <my_head.h>
sem_t sem_a, sem_b, sem_c;

void *fun_a()
{
    while (1)
    {
        /* code */
        sem_wait(&sem_a);
        printf("a\n");
        sleep(1);
        sem_post(&sem_b);
    }
}
void *fun_b()
{
    while (1)
    {
        /* code */
        sem_wait(&sem_b);
        printf("bb\n");
        sleep(1);
        sem_post(&sem_c);
    }
}
void *fun_c()
{
    while (1)
    {
        /* code */
        sem_wait(&sem_c);
        printf("ccc\n");
        sleep(1);
        sem_post(&sem_a);
    }
}

int main(int argc, char const *argv[])
{
    /* code */

    sem_init(&sem_a, 0, 0);
    sem_init(&sem_b, 0, 0);
    sem_init(&sem_c, 0, 0);
    pthread_t tid_a, tid_b, tid_c;
    pthread_create(&tid_a, NULL, fun_a, NULL);
    pthread_create(&tid_b, NULL, fun_b, NULL);
    pthread_create(&tid_c, NULL, fun_c, NULL);
    sem_post(&sem_a);
    pthread_join(tid_a, NULL);
    pthread_join(tid_b, NULL);
    pthread_join(tid_c, NULL);
    return 0;
}
