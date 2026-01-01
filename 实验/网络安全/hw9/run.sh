#!/bin/bash

# 构建Docker镜像
echo "=== 构建Docker镜像 ==="
docker build -t shellcode-lab .

# 运行容器并测试
echo ""
echo "=== 运行shellcode测试 ==="
docker run --rm -it --platform linux/386 shellcode-lab /bin/bash -c "
echo '--- 测试1: C语言版本 ---'
./cat_passwd | head -5
echo ''
echo '--- 测试2: 汇编版本 ---'
./cat_passwd_asm | head -5
echo ''
echo '--- 测试3: Shellcode版本 ---'
./cat_passwd_shellcode | head -10
"
