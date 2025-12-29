#include <stdio.h>
#include <stdlib.h>  /

int main() {
    
    const char *write_str = "hello world";
    FILE *fp = NULL;

  
    fp = fopen("f1.txt", "w");
    // 错误判断：文件打开失败
    if (fp == NULL) {
        perror("fopen failed (write mode)");  // 打印具体错误信息
        exit(EXIT_FAILURE);  // 异常退出程序
    }

    // 写入字符串到文件
    int write_ret = fputs(write_str, fp);
    // 错误判断：写入失败
    if (write_ret == EOF) {
        perror("fputs failed");
        fclose(fp);  // 关闭已打开的文件，避免资源泄漏
        exit(EXIT_FAILURE);
    }

    // 关闭文件（写入模式）
    int close_ret1 = fclose(fp);
    // 错误判断：文件关闭失败
    if (close_ret1 != 0) {
        perror("fclose failed (write mode)");
        exit(EXIT_FAILURE);
    }
    fp = NULL;  // 置空文件指针，避免野指针

    // ===================== 第二步：读取文件并打印 =====================
    // 定义缓冲区存储读取的内容（足够容纳目标字符串及结束符）
    char read_buf[1024] = {0};  // 初始化缓冲区为全0

    // 打开文件（"r"模式：只读，文件不存在则打开失败）
    fp = fopen("f1.txt", "r");
    // 错误判断：文件打开失败
    if (fp == NULL) {
        perror("fopen failed (read mode)");
        exit(EXIT_FAILURE);
    }

    // 从文件读取内容到缓冲区（fgets：读取一行或指定长度，自动添加'\0'）
    char *read_ret = fgets(read_buf, sizeof(read_buf), fp);
    // 错误判断：读取失败或文件为空
    if (read_ret == NULL) {
        perror("fgets failed or file is empty");
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    // 打印读取到的内容
    printf("从f1.txt中读取的内容：%s\n", read_buf);

    // 关闭文件（读取模式）
    int close_ret2 = fclose(fp);
    // 错误判断：文件关闭失败
    if (close_ret2 != 0) {
        perror("fclose failed (read mode)");
        exit(EXIT_FAILURE);
    }
    fp = NULL;

    return 0;  // 程序正常结束
}