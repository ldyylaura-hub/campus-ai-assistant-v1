#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char buffer[100];
    const char *filename = "f1.txt";

    // 1. 打开文件用于写入
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("打开文件写入失败");
        return 1;
    }

    // 2. 将字符串 "hello world" 写入文件
    if (fprintf(fp, "hello world") < 0) {
        perror("写入文件失败");
        fclose(fp);
        return 1;
    }

    // 写入完成后关闭文件
    fclose(fp);
    printf("成功写入字符串到 %s\n", filename);

    // 3. 重新打开文件用于读取
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("打开文件读取失败");
        return 1;
    }

    // 4. 读取文件内容并打印到屏幕
    // 使用 fgets 读取一行
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("从文件读出的内容: %s\n", buffer);
    } else {
        if (ferror(fp)) {
            perror("读取文件出错");
        } else {
            printf("文件为空或已到达文件末尾\n");
        }
    }

    // 读取完成后关闭文件
    fclose(fp);

    return 0;
}
