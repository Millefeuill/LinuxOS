#include <my_head.h>
#define buf_len 1024

long file(char const *file_src, char const *file_dest)
{
    int fd_src = open(file_src, O_RDONLY);
    if (fd_src == -1)
    {
        printf("open source file error\n");
        return 0;
    }
    long file_len = lseek(fd_src, 0, SEEK_END);
    int fd_dest = open(file_dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest == -1)
    {
        printf("open destination file error\n");
        return 0;
    }
    //遗漏关闭文件
    close(fd_src);
    close(fd_dest);
    return file_len;
}

void copy(char const *file_src, char const *file_dest, long offset, long file_len)
{
    int fd_src = open(file_src, O_RDONLY);
    if (fd_src == -1)
    {
        printf("copy open source file error\n");
    }
    lseek(fd_src, offset, SEEK_SET);
    int fd_dest = open(file_dest, O_WRONLY);
    if (fd_dest == -1)
    {
        printf("copy open destination file error\n");
    }
    lseek(fd_dest, offset, SEEK_SET);
    char buf[buf_len];
    long total = 0;
    long copy_len;
    while (1)
    {
        copy_len = read(fd_src, buf, buf_len);
        total += copy_len;
        if (total < file_len)
        {
            write(fd_dest, buf, copy_len);
        }
        else
        {
            write(fd_dest, buf, file_len - (total - copy_len));
            break;
        }
    }
}

int main(int argc, char const *argv[])
{
    /* code */
    if (argc != 3)
    {
        printf("argc error\n");
        return -1;
    }
    long length = file(argv[1], argv[2]);
    pid_t pid;
    pid = fork();
    if (pid < 0)
    {
        printf("pid error");
        return -1;
    }
    else if (pid == 0)
    {
        printf("[子进程]:开始拷贝\n");
        copy(argv[1], argv[2], length / 2, length - length / 2);
        printf("[子进程]:后半部分文件已拷贝\n");
    }
    else if (pid > 0)
    {

        printf("[主进程]:开始拷贝\n");
        copy(argv[1], argv[2], 0, length / 2);
        printf("[主进程]:前半部分文件已拷贝\n");
        int status;
        waitpid(-1, &status, 0);
    }
    return 0;
}
