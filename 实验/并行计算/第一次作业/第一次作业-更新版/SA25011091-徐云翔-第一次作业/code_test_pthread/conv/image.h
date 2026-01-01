#ifndef __PP_CONV__
#define __PP_CONV__

typedef struct
{
    unsigned char r, g, b;
} pixel;

// 图像格式： 左上角为原点，行优先存储的数组
typedef struct
{
    int width, height;
    pixel *data;
} image;

// 读写/卸载图像
image load_img(char *filename);
void write_img(char *filename, image img);
image empty_img(int width, int height);
void free_img(image img);

pixel *at(image img, int y, int x);

// 生成k*k高斯核(k*k二维double数组，任意主序)，其中k是正奇数
double *kernel_gen(int k);
// 你需要优化的函数，使用n个线程进行k阶高斯卷积
void conv_image(image input, image output, int k, int n);

#endif
