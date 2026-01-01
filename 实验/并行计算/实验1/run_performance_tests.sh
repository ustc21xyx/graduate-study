#!/bin/bash

# 性能测试脚本
# 测试前缀和和高斯卷积的强扩展性

echo "======================================"
echo "Problem 2 Performance Testing"
echo "======================================"
echo ""

# 创建结果目录
mkdir -p results

# 测试参数
ARRAY_SIZE=100000000  # 前缀和数组大小
THREADS=(1 2 4 8 16)

echo "1. 前缀和强扩展性测试 (OpenMP)"
echo "--------------------------------------"
echo "Array size: $ARRAY_SIZE"
echo ""

for t in "${THREADS[@]}"; do
    echo "测试线程数: $t"
    ./bin/prefix_sum_omp $ARRAY_SIZE $t | tee -a results/prefix_sum_omp_results.txt
    echo ""
done

echo "2. 前缀和强扩展性测试 (Pthreads)"
echo "--------------------------------------"
for t in "${THREADS[@]}"; do
    echo "测试线程数: $t"
    ./bin/prefix_sum_pthread $ARRAY_SIZE $t | tee -a results/prefix_sum_pthread_results.txt
    echo ""
done

echo "3. 高斯卷积强扩展性测试 (OpenMP)"
echo "--------------------------------------"
echo "Image size: 200x200, Kernel: 5x5"
echo ""

for t in "${THREADS[@]}"; do
    echo "测试线程数: $t"
    ./bin/conv_omp test_input.bmp test_output_omp.bmp 5 $t | tee -a results/conv_omp_results.txt
    echo ""
done

echo "4. 高斯卷积强扩展性测试 (Pthreads)"
echo "--------------------------------------"
for t in "${THREADS[@]}"; do
    echo "测试线程数: $t"
    ./bin/conv_pthread test_input.bmp test_output_pthread.bmp 5 $t | tee -a results/conv_pthread_results.txt
    echo ""
done

echo "======================================"
echo "测试完成！结果已保存到 results/ 目录"
echo "======================================"
