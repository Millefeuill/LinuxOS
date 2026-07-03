#include <my_head.h>
//没问题！这种“大纲式”的代码模板非常适合用来复习和手写练习。我为你把代码骨架和注释分离了，你可以直接复制这个模板去填空：
// 1. 定义线程A的执行函数（Joinable状态，需要被回收）
// 参数必须是 void *，返回值也必须是 void *
void *thread_a_func(void *arg)
{
    // 1.1 打印当前线程ID (提示：使用 pthread_self())
    printf("[线程A]:开始执行3s...线程号:%lu\n", (unsigned long)pthread_self());
    // 1.2 模拟耗时操作 (提示：使用 sleep())

    sleep(3);
    printf("[线程A]:已完成任务,准备退出\n");

    // 1.3 准备返回值，并结束线程 (提示：使用 return)
    char* result="线程A任务完成\n";
    return (void *)result;
}

// 2. 定义线程B的执行函数（Detached状态，后台默默执行）
void *thread_b_func(void *arg)
{
    // 2.1 核心操作：线程自我分离 (提示：使用 pthread_detach 和 pthread_self())
    pthread_detach(pthread_self());
    // 2.2 打印当前线程ID
    printf("[线程B]:开始执行,已自我分离,后台进行...线程号:%lu\n", (unsigned long)pthread_self());
    // 2.3 模拟后台循环任务 (提示：使用 for 循环和 sleep())
    for (int i = 1;i <= 5; i++)
    {
        printf("[线程B]:正在处理后台任务B...(%ds/5s)\n",i);
        sleep(1);
    }
    printf("[线程B]:已完成任务\n");
    // 2.4 结束线程
}
void *thread_c_func(void *arg)
{
    // 2.1 核心操作：线程自我分离 (提示：使用 pthread_detach 和 pthread_self())
    pthread_detach(pthread_self());
    // 2.2 打印当前线程ID
    printf("[线程C]:开始执行,已自我分离,后台进行...线程号:%lu\n", (unsigned long)pthread_self());
    // 2.3 模拟后台循环任务 (提示：使用 for 循环和 sleep())
    for (int i = 1;i <= 2; i++)
    {
        printf("[线程C]:正在处理后台任务C...(%ds/2s)\n",i);
        sleep(1);
    }
    printf("[线程C]:已完成任务\n");
    // 2.4 结束线程
}
int main()
{
    // 3. 声明两个线程句柄 (提示：使用 pthread_t 类型)
    pthread_t tid_a;
    pthread_t tid_b;
    pthread_t tid_c;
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
    // 6. 主线程阻塞等待线程A完成，并接收返回值 (提示：使用 pthread_join)
    void* result_a;
    printf("[主线程]:正在等待线程A完成任务...\n");
    pthread_join(tid_a,&result_a);
    // 7. 打印收到的返回值
    printf("[主线程]:收到线程A的返回值: %s\n",(char*)result_a);
    // 8. 主线程结束 (注意：思考一下这里如果直接 return 0 会对线程B产生什么影响？)
    printf("[主线程]:主线程即将退出,没有执行完的线程会被强制杀死\n");
    return 0;
}