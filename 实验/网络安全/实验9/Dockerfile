# 使用32位Ubuntu镜像
FROM i386/ubuntu:16.04

# 安装必要工具
RUN apt-get update && apt-get install -y \
    gcc \
    gdb \
    vim \
    && rm -rf /var/lib/apt/lists/*

# 设置工作目录
WORKDIR /work

# 复制源代码
COPY *.c /work/

# 编译所有程序
RUN gcc -fno-stack-protector -z execstack -o cat_passwd cat_passwd.c && \
    gcc -fno-stack-protector -z execstack -o cat_passwd_asm cat_passwd_asm.c && \
    gcc -fno-stack-protector -z execstack -o cat_passwd_shellcode cat_passwd_shellcode.c

CMD ["/bin/bash"]
