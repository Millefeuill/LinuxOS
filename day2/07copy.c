#include <my_head.h>
#define buf_len 1024

int main(int argc, char const *argv[])
{
    /* code */
    if (argc != 3)
    {
        return -1;
    }
    FILE *fp_src = fopen(argv[1], "r");
    FILE *fp_dest = fopen(argv[2], "w+");
    if (fp_src == NULL)
    {
        printf("source file open error\n");
        return -1;
    }
    if (fp_dest == NULL)
    {
        printf("destination file open error\n");
        return -1;
    }
    int file_char;
    while (file_char = fgetc(fp_src), file_char != EOF)
    {
        fputc(file_char, fp_dest);
    }
    fclose(fp_src);
    fclose(fp_dest);
    return 0;
}