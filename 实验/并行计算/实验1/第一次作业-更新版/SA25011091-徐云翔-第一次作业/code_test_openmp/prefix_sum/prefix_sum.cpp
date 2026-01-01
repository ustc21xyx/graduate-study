// 学号: SA25011091
// 姓名: 徐云翔
// 日期: 2025-10-14

#include <chrono>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define REPS 16

// 函数声明
void PrefixSumParallel(double *input, double *output, int n, int num_threads);
void PrefixSumSerial(double *input, double *output, int n);
double ValidateResults(double *result1, double *result2, int n);
void GenerateRandomArray(double *array, int n, int seed);

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("用法: %s <数组长度> <线程数> [随机种子]\n", argv[0]);
        printf("示例: %s 1000000 4 123\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);           // 数组长度
    int num_threads = atoi(argv[2]); // 线程数
    int seed = (argc > 3) ? atoi(argv[3]) : time(NULL);

    if (n <= 0 || num_threads <= 0)
    {
        printf("错误: 数组长度和线程数必须大于0\n");
        return 1;
    }

    if (num_threads > n)
    {
        printf("警告: 线程数大于数组长度，将线程数设置为数组长度\n");
        num_threads = n;
    }

    // 分配内存
    double *input_array = (double *)malloc(n * sizeof(double));
    double *parallel_output = (double *)malloc(n * sizeof(double));
    double *serial_output = (double *)malloc(n * sizeof(double));

    if (!input_array || !parallel_output || !serial_output)
    {
        printf("错误: 内存分配失败\n");
        return 1;
    }

    // 生成随机数组
    GenerateRandomArray(input_array, n, seed);

    printf("=== 并行前缀和测试 (OpenMP版本) ===\n");
    printf("数组长度: %d\n", n);
    printf("线程数: %d\n", num_threads);
    printf("随机种子: %d\n", seed);

    // 显示前10个输入元素（如果数组很大）
    if (n <= 20)
    {
        printf("输入数组: ");
        for (int i = 0; i < n; i++)
        {
            printf("%.2f ", input_array[i]);
        }
        printf("\n");
    }
    else
    {
        printf("输入数组前10个元素: ");
        for (int i = 0; i < 10; i++)
        {
            printf("%.2f ", input_array[i]);
        }
        printf("...\n");
    }

    // 并行计算
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < REPS; i++)
        PrefixSumParallel(input_array, parallel_output, n, num_threads);
    auto end = std::chrono::high_resolution_clock::now();
    double parallel_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / REPS / 1e6;

    // 串行计算（用于验证）
    start = std::chrono::high_resolution_clock::now();
    PrefixSumSerial(input_array, serial_output, n);
    end = std::chrono::high_resolution_clock::now();
    double serial_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1e6;

    // 验证结果
    double is_correct = ValidateResults(parallel_output, serial_output, n);

    // 显示结果
    printf("\n=== 计算结果 ===\n");
    if (n <= 20)
    {
        printf("并行结果: ");
        for (int i = 0; i < n; i++)
        {
            printf("%.2f ", parallel_output[i]);
        }
        printf("\n");

        printf("串行结果: ");
        for (int i = 0; i < n; i++)
        {
            printf("%.2f ", serial_output[i]);
        }
        printf("\n");
    }
    else
    {
        printf("并行结果前10个元素: ");
        for (int i = 0; i < 10; i++)
        {
            printf("%.2f ", parallel_output[i]);
        }
        printf("...\n");
    }

    printf("\n=== 性能分析 ===\n");
    printf("并行计算时间: %.6f 秒\n", parallel_time);
    printf("串行计算时间: %.6f 秒\n", serial_time);
    printf("加速比: %.2fx\n", serial_time / parallel_time);
    printf("正确性验证: %s\n", is_correct ? "通过" : "失败");

    // 性能分析建议
    if (num_threads > 1)
    {
        double efficiency = (serial_time / parallel_time) / num_threads * 100;
        printf("并行效率: %.1f%%\n", efficiency);

        if (efficiency < 50)
        {
            printf("建议: 尝试优化负载均衡或减少同步开销\n");
        }
    }

    // 释放内存
    free(input_array);
    free(parallel_output);
    free(serial_output);

    return is_correct ? 0 : 1;
}

// 生成随机数组
void GenerateRandomArray(double *array, int n, int seed)
{
    srand(seed);
    for (int i = 0; i < n; i++)
    {
        array[i] = rand() % 100; // 生成0-99的随机数
    }
}

// 串行前缀和实现（用于验证）
void PrefixSumSerial(double *input, double *output, int n)
{
    if (n > 0)
    {
        output[0] = input[0];
        for (int i = 1; i < n; i++)
        {
            output[i] = output[i - 1] + input[i];
        }
    }
}

// 验证结果是否正确
double ValidateResults(double *result1, double *result2, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (result1[i] != result2[i])
        {
            printf("错误: 位置 %d 不匹配: %.15f != %.15f\n", i, result1[i], result2[i]);
            return 0;
        }
    }
    return 1;
}

// ============================================================================
// 并行前缀和实现（使用OpenMP）
// 功能: 使用OpenMP实现并行前缀和算法
// 参数:
//   input: 输入数组
//   output: 输出数组（前缀和结果）
//   n: 数组长度
//   num_threads: 线程数量
// ============================================================================
void PrefixSumParallel(double *input, double *output, int n, int num_threads)
{
    if (num_threads <= 0 || n <= 0)
    {
        return;
    }

    if (num_threads == 1)
    {
        PrefixSumSerial(input, output, n);
        return;
    }

    omp_set_num_threads(num_threads);

    // 分配块和数组
    double *block_sums = (double *)malloc(num_threads * sizeof(double));

    // 阶段1: 并行计算每个块的局部前缀和
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int chunk_size = (n + num_threads - 1) / num_threads;
        int start = tid * chunk_size;
        int end = (start + chunk_size < n) ? (start + chunk_size) : n;

        if (start < end)
        {
            output[start] = input[start];
            for (int i = start + 1; i < end; i++)
            {
                output[i] = output[i - 1] + input[i];
            }
            block_sums[tid] = output[end - 1];
        }
        else
        {
            block_sums[tid] = 0;
        }
    }

    // 阶段2: 串行计算块和的前缀和
    for (int i = 1; i < num_threads; i++)
    {
        block_sums[i] += block_sums[i - 1];
    }

    // 阶段3: 并行调整每个块的值
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        if (tid > 0)
        {
            int chunk_size = (n + num_threads - 1) / num_threads;
            int start = tid * chunk_size;
            int end = (start + chunk_size < n) ? (start + chunk_size) : n;

            double adjustment = block_sums[tid - 1];
            for (int i = start; i < end; i++)
            {
                output[i] += adjustment;
            }
        }
    }

    free(block_sums);
}
