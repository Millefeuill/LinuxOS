// relationship.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

/* 全局变量，用于观察进程/线程间的数据共享行为 */
int g_val = 100;

/* 线程执行函数 */
void *thread_func(void *arg) {
    int id = *(int *)arg;
    printf("[线程 %d] 修改前 g_val = %d\n", id, g_val);
    g_val += id;          // 修改全局变量
    printf("[线程 %d] 修改后 g_val = %d\n", id, g_val);
    return NULL;
}

int main() {
    pid_t pid;
    pthread_t t1, t2;
    int id1 = 10, id2 = 20;

    printf("=== 初始 g_val = %d ===\n\n", g_val);

    /* ---------- 1. 进程对比：fork ---------- */
    pid = fork();
    if (pid == 0) {
        /* 子进程 */
        printf("[子进程] 修改前 g_val = %d\n", g_val);
        g_val = 200;
        printf("[子进程] 修改后 g_val = %d\n", g_val);
        printf("[子进程] 子进程退出\n\n");
        exit(0);
    } else if (pid > 0) {
        /* 父进程等待子进程结束 */
        wait(NULL);
        printf("[父进程] 子进程结束后 g_val = %d\n", g_val);
        printf("父进程中的 g_val 未被修改，因为进程地址空间独立。\n\n");
    } else {
        perror("fork");
        exit(1);
    }

    /* ---------- 2. 线程对比：pthread ---------- */
    printf("=== 创建线程前 g_val = %d ===\n", g_val);

    pthread_create(&t1, NULL, thread_func, &id1);
    pthread_create(&t2, NULL, thread_func, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("=== 所有线程结束后 g_val = %d ===\n", g_val);
    printf("线程共享进程地址空间，所以 g_val 被累加修改了。\n");

    return 0;
}