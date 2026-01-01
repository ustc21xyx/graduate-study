// 学号: SA25011091
// 姓名: 徐云翔
// 日期: 2025-10-14

#include "image.h"
#include <chrono>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define REPS 16
#include "stdlib.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// -------------------BEGIN IMAGE--------------------------------
pixel *at(image img, int y, int x)
{
    return &img.data[y * img.width + x];
}

image load_img(char *filename)
{
    image img;
    int channels;
    img.data = (pixel *)stbi_load(filename, &img.width, &img.height, &channels, 3);
    if (!img.data)
    {
        fprintf(stderr, "Error: failed to load image %s\n", filename);
        exit(1);
    }
    return img;
}

void write_img(char *filename, image img)
{
    if (!stbi_write_png(filename, img.width, img.height, 3, img.data, img.width * 3))
    {
        fprintf(stderr, "Error: failed to write image %s\n", filename);
        exit(1);
    }
}

image empty_img(int width, int height)
{
    image img;
    img.width = width;
    img.height = height;
    img.data = (pixel *)malloc(sizeof(pixel) * width * height);
    return img;
}

void free_img(image img)
{
    stbi_image_free(img.data);
}
// -------------------END IMAGE--------------------------------

double *kernel_gen(int k)
{
    double *kernel = (double *)malloc(sizeof(double) * k * k);
    double sigma = 0.3 * ((k - 1) * 0.5 - 1) + 0.8;
    int half = k / 2;
    double sum = 0.0;

    for (int y = -half; y <= half; y++)
    {
        for (int x = -half; x <= half; x++)
        {
            double value = exp(-(x * x + y * y) / (2 * sigma * sigma));
            kernel[(y + half) * k + (x + half)] = value;
            sum += value;
        }
    }

    for (int i = 0; i < k * k; i++)
        kernel[i] /= sum;

    return kernel;
}

int clamp(int x, int low, int high)
{
    if (x < low)
        return low;
    if (x > high)
        return high;
    return x;
}

// 线程数据结构
typedef struct
{
    image input;
    image output;
    double *kernel;
    int k;
    int start_row;
    int end_row;
} conv_thread_data_t;

// 线程工作函数
void *conv_worker(void *arg)
{
    conv_thread_data_t *data = (conv_thread_data_t *)arg;
    image input = data->input;
    image output = data->output;
    double *kernel = data->kernel;
    int k = data->k;
    int half = k / 2;
    int w = input.width;
    int h = input.height;
    int start_row = data->start_row;
    int end_row = data->end_row;

    pixel *p;
    // 遍历分配给该线程的行
    for (int py = start_row; py < end_row; py++)
    {
        for (int px = 0; px < w; px++)
        {
            double r, g, b;
            r = g = b = 0;
            // 卷积计算
            for (int dy = -half; dy <= half; dy++)
            {
                for (int dx = -half; dx <= half; dx++)
                {
                    int y = clamp(py + dy, 0, h - 1);
                    int x = clamp(px + dx, 0, w - 1);
                    p = at(input, y, x);
                    double amplitude = kernel[(dy + half) * k + (dx + half)];
                    r += p->r * amplitude;
                    g += p->g * amplitude;
                    b += p->b * amplitude;
                }
            }
            p = at(output, py, px);
            p->r = clamp((int)r, 0, 255);
            p->g = clamp((int)g, 0, 255);
            p->b = clamp((int)b, 0, 255);
        }
    }

    return NULL;
}

// ===================================================================
// 并行高斯卷积实现（使用Pthread）
// 功能：clamp边界条件的高斯卷积
// 参数：
//   input: 输入图像
//   output: 输出图像
//   k: 高斯核大小(奇数)
//   num_threads: 线程数量
// ===================================================================
void conv_image(image input, image output, int k, int num_threads)
{
    int h = input.height;

    // 边界情况处理
    if (num_threads <= 0 || h <= 0)
    {
        return;
    }

    // 生成高斯卷积核
    double *kernel = kernel_gen(k);

    // 如果只有一个线程，使用串行版本
    if (num_threads == 1)
    {
        conv_thread_data_t data;
        data.input = input;
        data.output = output;
        data.kernel = kernel;
        data.k = k;
        data.start_row = 0;
        data.end_row = h;
        conv_worker(&data);
        free(kernel);
        return;
    }

    // 创建线程和线程数据
    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    conv_thread_data_t *thread_data = (conv_thread_data_t *)malloc(num_threads * sizeof(conv_thread_data_t));

    // 按行划分任务
    int rows_per_thread = (h + num_threads - 1) / num_threads;

    for (int i = 0; i < num_threads; i++)
    {
        thread_data[i].input = input;
        thread_data[i].output = output;
        thread_data[i].kernel = kernel;
        thread_data[i].k = k;
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i + 1) * rows_per_thread < h ? (i + 1) * rows_per_thread : h;

        pthread_create(&threads[i], NULL, conv_worker, &thread_data[i]);
    }

    // 等待所有线程完成
    for (int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // 清理资源
    free(kernel);
    free(threads);
    free(thread_data);
}
// ------------------------------------------------------------------------------

int main(int argc, char *argv[])
{
    if (argc != 5)
    {
        fprintf(stderr, "Usage: %s input.png output.png k num_threads\n", argv[0]);
        return 1;
    }

    int k = atoi(argv[3]);
    int num_threads = atoi(argv[4]);
    if (k <= 0 || k % 2 == 0)
    {
        fprintf(stderr, "Error: k must be a positive odd integer\n");
        return 1;
    }
    image input = load_img(argv[1]);
    image output = empty_img(input.width, input.height);

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < REPS; i++)
        conv_image(input, output, k, num_threads);
    auto end = std::chrono::high_resolution_clock::now();
    double time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / REPS / 1e6;
    printf("k: %d\n", k);
    printf("image size: %d x %d\n", input.width, input.height);
    printf("num_threads: %d\n", num_threads);
    printf("average time: %.3lf seconds\n", time);

    write_img(argv[2], output);
    free_img(input);
    free_img(output);
    return 0;
}
