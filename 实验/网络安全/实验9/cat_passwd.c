/*
 * cat_passwd.c
 * 用cat命令打开/etc/passwd的C程序
 * 功能等价于: cat /etc/passwd
 */
#include <stdio.h>
#include <unistd.h>

void cat_passwd()
{
    char *name[3];
    name[0] = "/bin/cat";
    name[1] = "//etc/passwd";  // 使用//etc/passwd使长度为12字节，便于对齐
    name[2] = NULL;
    execve(name[0], name, NULL);
}

int main(int argc, char *argv[])
{
    cat_passwd();
    return 0;
}
