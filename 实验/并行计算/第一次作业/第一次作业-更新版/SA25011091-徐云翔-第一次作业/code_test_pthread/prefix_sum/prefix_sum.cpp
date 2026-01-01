// 学号: SA25011091
// 姓名: 徐云翔
// 日期: 2025-10-14

#include <chrono>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define REPS 16

// 函数声明
void PrefixSumParallel(double *input, double *output, int n, int num_threads);
void PrefixSumSerial(double *input, double *output, int n);
double ValidateResults(double *result1, double *result2, int n);
void GenerateRandomArray(double *array, int n, int seed);

// 自定义Barrier结构（macOS不支持pthread_barrier）
typedef struct
{
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int count;
    int threshold;
    int generation;
} Barrier;

// Barrier初始化
void barrier_init(Barrier *barrier, int count)
{
    pthread_mutex_init(&barrier->mutex, NULL);
    pthread_cond_init(&barrier->cond, NULL);
    barrier->count = 0;
    barrier->threshold = count;
    barrier->generation = 0;
}

// Barrier等待
void barrier_wait(Barrier *barrier)
{
    pthread_mutex_lock(&barrier->mutex);
    int gen = barrier->generation;
    barrier->count++;

    if (barrier->count >= barrier->threshold)
    {
        barrier->count = 0;
        barrier->generation++;
        pthread_cond_broadcast(&barrier->cond);
    }
    else
    {
        while (gen == barrier->generation)
        {
            pthread_cond_wait(&barrier->cond, &barrier->mutex);
        }
    }
    pthread_mutex_unlock(&barrier->mutex);
}

// Barrier销毁
void barrier_destroy(Barrier *barrier)
{
    pthread_mutex_destroy(&barrier->mutex);
    pthread_cond_destroy(&barrier->cond);
}

// 线程数据结构
typedef struct
{
    double *input_array;
    double *output_array;
    int start_index;
    int end_index;
    int thread_id;
    int num_threads;
    double *block_sums;  // 用于存储每个块的总和
    Barrier *barrier;   // 屏障同步
} thread_data_t;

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

    printf("=== 并行前缀和测试 ===\n");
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

// 线程工作函数
void *prefix_sum_worker(void *arg)
{
    thread_data_t *data = (thread_data_t *)arg;
    double *input = data->input_array;
    double *output = data->output_array;
    int start = data->start_index;
    int end = data->end_index;
    int tid = data->thread_id;
    double *block_sums = data->block_sums;
    Barrier *barrier = data->barrier;

    // 阶段1: 计算局部前缀和
    if (start < end)
    {
        output[start] = input[start];
        for (int i = start + 1; i < end; i++)
        {
            output[i] = output[i - 1] + input[i];
        }
        // 存储当前块的最后一个元素（块总和）
        block_sums[tid] = output[end - 1];
    }
    else
    {
        block_sums[tid] = 0;
    }

    // 同步点1: 等待所有线程完成局部前缀和计算
    barrier_wait(barrier);

    // 阶段2: 线程0计算块和的前缀和
    if (tid == 0)
    {
        for (int i = 1; i < data->num_threads; i++)
        {
            block_sums[i] += block_sums[i - 1];
        }
    }

    // 同步点2: 等待块和前缀和计算完成
    barrier_wait(barrier);

    // 阶段3: 每个线程（除了第一个）将前面所有块的累积和加到自己的结果上
    if (tid > 0)
    {
        double adjustment = block_sums[tid - 1];
        for (int i = start; i < end; i++)
        {
            output[i] += adjustment;
        }
    }

    return NULL;
}

// ============================================================================
// 并行前缀和实现（使用Pthread）
// 功能: 使用Pthread实现并行前缀和算法
// 参数:
//   input: 输入数组
//   output: 输出数组（前缀和结果）
//   n: 数组长度
//   num_threads: 线程数量
// ============================================================================
void PrefixSumParallel(double *input, double *output, int n, int num_threads)
{
    // 边界情况处理
    if (num_threads <= 0 || n <= 0)
    {
        return;
    }

    if (num_threads == 1)
    {
        PrefixSumSerial(input, output, n);
        return;
    }

    // 1. 创建并初始化barrier
    Barrier barrier;
    barrier_init(&barrier, num_threads);

    // 2. 分配block_sums数组，存储每个块的总和
    double *block_sums = (double *)malloc(num_threads * sizeof(double));

    // 3. 创建线程和线程数据
    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    thread_data_t *thread_data = (thread_data_t *)malloc(num_threads * sizeof(thread_data_t));

    // 4. 划分任务并创建线程
    int chunk_size = (n + num_threads - 1) / num_threads; // 向上取整

    for (int i = 0; i < num_threads; i++)
    {
        thread_data[i].input_array = input;
        thread_data[i].output_array = output;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1) * chunk_size < n ? (i + 1) * chunk_size : n;
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = num_threads;
        thread_data[i].block_sums = block_sums;
        thread_data[i].barrier = &barrier;

        pthread_create(&threads[i], NULL, prefix_sum_worker, &thread_data[i]);
    }

    // 5. 等待所有线程完成
    for (int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // 6. 清理资源
    barrier_destroy(&barrier);
    free(block_sums);
    free(threads);
    free(thread_data);
}
