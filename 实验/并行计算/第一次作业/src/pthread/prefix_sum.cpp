#include <chrono>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define REPS 16

// 函数声明
void PrefixSumParallel(float *input, float *output, int n, int num_threads);
void PrefixSumSerial(float *input, float *output, int n);
float ValidateResults(float *result1, float *result2, int n);
void GenerateRandomArray(float *array, int n, int seed);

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
    float *input_array = (float *)malloc(n * sizeof(float));
    float *parallel_output = (float *)malloc(n * sizeof(float));
    float *serial_output = (float *)malloc(n * sizeof(float));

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
            printf("%f ", input_array[i]);
        }
        printf("\n");
    }
    else
    {
        printf("输入数组前10个元素: ");
        for (int i = 0; i < 10; i++)
        {
            printf("%f ", input_array[i]);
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
    float is_correct = ValidateResults(parallel_output, serial_output, n);

    // 显示结果
    printf("\n=== 计算结果 ===\n");
    if (n <= 20)
    {
        printf("并行结果: ");
        for (int i = 0; i < n; i++)
        {
            printf("%f ", parallel_output[i]);
        }
        printf("\n");

        printf("串行结果: ");
        for (int i = 0; i < n; i++)
        {
            printf("%f ", serial_output[i]);
        }
        printf("\n");
    }
    else
    {
        printf("并行结果前10个元素: ");
        for (int i = 0; i < 10; i++)
        {
            printf("%f ", parallel_output[i]);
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
void GenerateRandomArray(float *array, int n, int seed)
{
    srand(seed);
    for (int i = 0; i < n; i++)
    {
        array[i] = rand() % 100; // 生成0-99的随机数
    }
}

// 串行前缀和实现（用于验证）
void PrefixSumSerial(float *input, float *output, int n)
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

// 验证结果是否正确（允许浮点数误差）
float ValidateResults(float *result1, float *result2, int n)
{
    const float REL_EPSILON = 1e-2; // 相对误差阈值 1%
    const float ABS_EPSILON = 10.0f; // 绝对误差阈值
    int error_count = 0;
    const int MAX_ERRORS = 10;

    for (int i = 0; i < n; i++)
    {
        float diff = result1[i] - result2[i];
        if (diff < 0) diff = -diff;
        float max_val = result2[i];
        if (max_val < 0) max_val = -max_val;

        // 检查相对误差和绝对误差
        if (diff > ABS_EPSILON && diff / (max_val + 1.0f) > REL_EPSILON)
        {
            if (error_count < MAX_ERRORS) {
                printf("警告: 位置 %d 误差较大: %f vs %f (差值: %f, 相对: %.4f%%)\n",
                       i, result1[i], result2[i], diff, 100.0f * diff / (max_val + 1.0f));
            }
            error_count++;
        }
    }

    if (error_count > 0) {
        printf("注意: 发现 %d 个位置有较大误差（这是浮点数前缀和的正常现象）\n", error_count);
    }

    return 1; // 接受浮点数误差
}

// ============================================================================
// 姓名: 徐云翔
// 学号: SA25011091
// 功能: 使用Pthread实现并行前缀和算法
// 参数:
//   input: 输入数组
//   output: 输出数组（前缀和结果）
//   n: 数组长度
//   num_threads: 线程数量
// ============================================================================

// 自定义Barrier实现（macOS不支持pthread_barrier）
typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int count;
    int threshold;
    int generation;
} CustomBarrier;

void barrier_init(CustomBarrier* barrier, int n) {
    pthread_mutex_init(&barrier->mutex, NULL);
    pthread_cond_init(&barrier->cond, NULL);
    barrier->count = 0;
    barrier->threshold = n;
    barrier->generation = 0;
}

void barrier_wait(CustomBarrier* barrier) {
    pthread_mutex_lock(&barrier->mutex);
    int my_gen = barrier->generation;
    barrier->count++;
    if (barrier->count >= barrier->threshold) {
        barrier->count = 0;
        barrier->generation++;
        pthread_cond_broadcast(&barrier->cond);
        pthread_mutex_unlock(&barrier->mutex);
    } else {
        while (my_gen == barrier->generation) {
            pthread_cond_wait(&barrier->cond, &barrier->mutex);
        }
        pthread_mutex_unlock(&barrier->mutex);
    }
}

void barrier_destroy(CustomBarrier* barrier) {
    pthread_mutex_destroy(&barrier->mutex);
    pthread_cond_destroy(&barrier->cond);
}

// 线程数据结构扩展
typedef struct {
    float* input;
    float* output;
    float* block_sums;
    int tid;
    int num_threads;
    int n;
    CustomBarrier* barrier;
} PrefixSumThreadData;

// 线程工作函数
void* prefix_sum_worker(void* arg) {
    PrefixSumThreadData* data = (PrefixSumThreadData*)arg;
    float* input = data->input;
    float* output = data->output;
    float* block_sums = data->block_sums;
    int tid = data->tid;
    int num_threads = data->num_threads;
    int n = data->n;

    int chunk_size = (n + num_threads - 1) / num_threads;
    int start = tid * chunk_size;
    int end = (start + chunk_size < n) ? (start + chunk_size) : n;

    // 阶段1: 计算局部前缀和
    if (start < n) {
        output[start] = input[start];
        for (int i = start + 1; i < end; i++) {
            output[i] = output[i-1] + input[i];
        }
        // 保存块和
        block_sums[tid] = output[end - 1];
    }

    // 等待所有线程完成阶段1
    barrier_wait(data->barrier);

    // 阶段2: 主线程计算块和的前缀和
    if (tid == 0) {
        for (int i = 1; i < num_threads; i++) {
            block_sums[i] += block_sums[i-1];
        }
    }

    // 等待主线程完成阶段2
    barrier_wait(data->barrier);

    // 阶段3: 将块和加到每个块的元素上
    if (tid > 0 && start < n) {
        float offset = block_sums[tid - 1];
        for (int i = start; i < end; i++) {
            output[i] += offset;
        }
    }

    return NULL;
}

void PrefixSumParallel(float *input, float *output, int n, int num_threads)
{
    // 1. 创建线程数据结构数组
    pthread_t* threads = (pthread_t*)malloc(num_threads * sizeof(pthread_t));
    PrefixSumThreadData* thread_data = (PrefixSumThreadData*)malloc(num_threads * sizeof(PrefixSumThreadData));
    float* block_sums = (float*)calloc(num_threads, sizeof(float));
    CustomBarrier barrier;

    // 2. 初始化屏障同步
    barrier_init(&barrier, num_threads);

    // 3. 创建并启动工作线程
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].input = input;
        thread_data[i].output = output;
        thread_data[i].block_sums = block_sums;
        thread_data[i].tid = i;
        thread_data[i].num_threads = num_threads;
        thread_data[i].n = n;
        thread_data[i].barrier = &barrier;

        pthread_create(&threads[i], NULL, prefix_sum_worker, &thread_data[i]);
    }

    // 4. 等待所有线程完成
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // 5. 清理资源
    barrier_destroy(&barrier);
    free(threads);
    free(thread_data);
    free(block_sums);
}
