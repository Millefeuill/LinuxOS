#include <my_head.h>
#define buf_len 1024

typedef struct file
{
    char const *file_src;
    char const *file_dest;
    long length;
}file_t;

long file(char const *file_src,char const *file_dest){
    int fd_src = open(file_src, O_RDONLY);
    if(fd_src==-1){
        printf("open source file error\n");
        return 0;
    }
    long file_len = lseek(fd_src, 0, SEEK_END);
    int fd_dest=open(file_dest,O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(fd_dest==-1){
        printf("open destination file error\n");
        return 0;
    }
    return file_len;
}

void *copy(char const *file_src,char const *file_dest,long offset,long file_len)
{
    int fd_src = open(file_src, O_RDONLY);
    if(fd_src==-1){
        printf("copy open source file error\n");
        return 0;
    }
    lseek(fd_src,offset,SEEK_SET);
    int fd_dest=open(file_dest,O_WRONLY);
    if(fd_dest==-1){
        printf("copy open destination file error\n");
        return 0;
    }
    lseek(fd_dest,offset,SEEK_SET);
    char buf[buf_len];
    long total = 0;
    long copy_len;
    while (1)
    {   
        copy_len = read(fd_src, buf, buf_len);
        total += copy_len;
        if (total < file_len)
        {
            write(fd_dest,buf,copy_len);
        }
        else
        {
            write(fd_dest,buf,file_len-(total-copy_len));
            break;
        }
    }

}

void *copy_next(void *arg)
{
    file_t* file_struct=(file_t*)arg;
    printf("[子线程]:开始拷贝\n");
    copy(file_struct->file_src,file_struct->file_dest,file_struct->length/2,file_struct->length-file_struct->length/2);
    printf("[子线程]:后半部分文件已拷贝\n");
}

int main(int argc, char const *argv[])
{
    /* code */
    if(argc!=3){
        printf("argc error\n");
        return -1;
    }
    printf("[主线程]:开始拷贝\n");
    long length=file(argv[1],argv[2]);
    copy(argv[1],argv[2],0,length/2);
    printf("[主线程]:前半部分文件已拷贝\n");
    file_t file_arg={argv[1],argv[2],length};
    pthread_t tid;
    

    pthread_create(&tid, NULL, copy_next, &file_arg);
    printf("[主线程]:等待子线程完成拷贝\n");
    pthread_join(tid, NULL);
    printf("[主线程]:完成拷贝\n");    
    return 0;
}
