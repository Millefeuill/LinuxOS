#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    if (argc != 3)
    {
        return -1;
    }
    FILE *fp_src = fopen(argv[1], "r");
    FILE *fp_dest;
    if (fp_src == NULL)
    {
        printf("source file open error\n");
        return -1;
    }

    fseek(fp_src, 0, SEEK_END);
    long file_len = ftell(fp_src);
    rewind(fp_src);
    char buf;
    long count=0;
    /* code */
    pid_t pid;
    pid = fork();
    // printf("父进程的pid:%d",getpid());
    if (pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0)
    {
        if(count>file_len / 2-1){
            
        }
        printf("子进程开始拷贝后半段\n");
        fp_dest = fopen(argv[2], "a");
        if (fp_dest == NULL)
        {
            printf("destination file open error\n");
            return -1;
        }
        fseek(fp_src, file_len / 2 + 1, SEEK_SET);
        while(count<file_len){
            fputc(fgetc(fp_src), fp_dest);
            count++
        }
        // for (int i = file_len / 2 + 1; i < file_len; i++)
        // {
            
        // }
        printf("子进程拷贝完成\n");
        fclose(fp_dest);
        exit(EXIT_SUCCESS);
    }
    else if (pid > 0)
    {
        printf("父进程开始拷贝前半段\n");
        fp_dest = fopen(argv[2], "w");
        if (fp_dest == NULL)
        {
            printf("destination file open error\n");
            return -1;
        }
        for (int i = 0; i <= file_len / 2; i++)
        {
            fputc(fgetc(fp_src), fp_dest);
            count++;
        }
        return
        printf("父进程拷贝完成\n");
        fclose(fp_dest);
        int num;
        while (1)
        {
            num = waitpid(-1, NULL, WNOHANG);
            if (num == 0)
            {
                printf("P: 休眠 1s 再回收 \n");
                sleep(1);
            }
            else if (num == pid)
            {
                printf("P: 成功回收子进程的资源 \n");
                break;
            }
            else if (num == -1)
            {
                printf("P: waitpid error \n");
                break;
            }
        }
        fclose(fp_src);
    }
}