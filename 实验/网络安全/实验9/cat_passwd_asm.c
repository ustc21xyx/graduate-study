/*
 * cat_passwd_asm.c
 * 用汇编代码实现cat /etc/passwd的功能
 *
 * execve系统调用号: 11 (0xb)
 * 寄存器设置:
 *   eax = 11 (execve系统调用号)
 *   ebx = 指向"/bin/cat"的指针
 *   ecx = 指向参数数组的指针 (name数组)
 *   edx = 0 (环境变量为NULL)
 *
 * 内存布局 (栈从高地址向低地址增长):
 *   "/bin/cat\0"  (8+1=9字节, 需要补齐到12字节: "/bin/cat\0\0\0\0" 或用 "////bin/cat")
 *   "//etc/passwd\0" (12+1=13字节)
 *   name[0] -> 指向"/bin/cat"
 *   name[1] -> 指向"//etc/passwd"
 *   name[2] -> NULL
 */

void cat_passwd_asm()
{
    __asm__(
        /* 清零edx，作为NULL和字符串结束符 */
        "xor    %edx, %edx;"

        /* 构造字符串 "//etc/passwd" 并压栈 */
        /* "//etc/passwd" = 0x64777373 0x61702f63 0x74652f2f */
        /* 逆序: "dwss" "ap/c" "te//" */
        "push   %edx;"              /* 字符串结束符 \0 */
        "push   $0x64777373;"       /* "dwss" -> "sswd" */
        "push   $0x61702f63;"       /* "ap/c" -> "c/pa" */
        "push   $0x74652f2f;"       /* "te//" -> "//et" */
        "mov    %esp, %esi;"        /* esi = 指向"//etc/passwd"的指针 */

        /* 构造字符串 "/bin/cat" 并压栈 */
        /* "/bin/cat" = 需要8字节，补齐到12字节用 "////bin/cat" */
        /* "////bin/cat" = 0x7461632f 0x6e69622f 0x2f2f2f2f */
        /* 实际用 "/bin//cat" 更简洁 = 0x7461632f 0x2f6e6962 0x2f2f2f2f */
        /* 或者直接用 "/bin/cat" 8字节 */
        "push   %edx;"              /* 字符串结束符 \0 */
        "push   $0x7461632f;"       /* "tac/" -> "/cat" */
        "push   $0x6e69622f;"       /* "nib/" -> "/bin" */
        "mov    %esp, %ebx;"        /* ebx = 指向"/bin/cat"的指针 */

        /* 构造name数组: name[0]=ebx, name[1]=esi, name[2]=NULL */
        "push   %edx;"              /* name[2] = NULL */
        "push   %esi;"              /* name[1] = 指向"//etc/passwd" */
        "push   %ebx;"              /* name[0] = 指向"/bin/cat" */
        "mov    %esp, %ecx;"        /* ecx = 指向name数组的指针 */

        /* 设置eax为execve系统调用号11 */
        "lea    0xb(%edx), %eax;"   /* eax = 0 + 11 = 11, 避免出现\x00 */

        /* 触发系统调用 */
        "int    $0x80;"
    );
}

int main(int argc, char *argv[])
{
    cat_passwd_asm();
    return 0;
}
