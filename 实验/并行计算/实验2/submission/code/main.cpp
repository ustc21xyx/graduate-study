// main.cpp
// 本文件提供测试框架
#include "summa.h"
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define MB 64
#define KB 64
#define NB 64
#define DEBUG 0

void rand_matrix(double *mat, int m, int n)
{
    for (int i = 0; i < m * n; i++)
        mat[i] = rand() % 100 - 50;
}
void clear_matrix(double *mat, int m, int n)
{
    memset(mat, 0, m * n * sizeof(double));
}
double get_time()
{
    timeval time;
    gettimeofday(&time, NULL);
    return time.tv_sec + time.tv_usec * 1e-6;
}

double compare(double *mat0, double *mat1, int size)
{
    double max_diff = 0;
    for (int i = 0; i < size; i++)
    {
        double diff = mat0[i] - mat1[i];
        if (diff < 0)
            diff = -diff;
        if (diff > max_diff)
            max_diff = diff;
    }
    return max_diff;
}

void print_mat(double *data, int m, int n)
{
    printf("---------------------\n");
    for (int y = 0; y < m; y++)
    {
        for (int x = 0; x < n; x++)
            printf("%.1f ", MAT(data, y, x, m));
        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int rank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    // 读取命令行参数
    if (argc < 4)
    {
        if (rank == 0)
        {
            printf("usage: mpirun -n <P*Q> ./summa <mnk> <P> <Q> [seed]\n");
            printf("example: mpirun -n 4 ./summa 1024 2 2 123\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    int m, n, k, P, Q, p, q;
    m = n = k = atoi(argv[1]);
    P = atoi(argv[2]);
    Q = atoi(argv[3]);
    int seed = (argc > 4) ? atoi(argv[4]) : time(NULL);
    srand(seed);

    if (P <= 0 || Q <= 0 || nprocs != P * Q)
    {
        if (rank == 0)
            printf("error: require -n == P*Q, got -n=%d, P=%d, Q=%d\n", nprocs, P, Q);
        MPI_Abort(MPI_COMM_WORLD, 2);
    }

    // 初始化二维MPI进程网格: rank = p*Q + q
    p = rank / Q;
    q = rank % Q;
    MPI_Comm row_comm, col_comm;
    MPI_Comm_split(MPI_COMM_WORLD, p, q, &row_comm);
    MPI_Comm_split(MPI_COMM_WORLD, q, p, &col_comm);

    // 初始化矩阵
    double *A, *B, *C_serial, *C_parallel;
    if (rank == 0)
    {
        A = new double[m * k];
        B = new double[k * n];
        C_serial = new double[m * n];
        C_parallel = new double[m * n];
        rand_matrix(A, m, k);
        rand_matrix(B, k, n);
        clear_matrix(C_serial, m, n);
        clear_matrix(C_parallel, m, n);
    }
    else
        A = B = C_serial = C_parallel = nullptr;

    // 计算矩阵乘法 (summa并行)
    matrix dist_A(m, k, MB, KB, row_comm, col_comm, A);
    matrix dist_B(k, n, KB, NB, row_comm, col_comm, B);
    matrix dist_C(m, n, MB, NB, row_comm, col_comm, C_parallel);
    // distribute与gather不计入运算耗时
    double start = get_time();
    summa_gemm(dist_A, dist_B, dist_C);
    double duration = get_time() - start;
    if (rank == 0)
        printf("summa矩阵乘耗时：%.3e\n", duration);
    dist_C.gather(C_parallel);

// 计算矩阵乘法 (串行)
// 仅用于Debug阶段的结果验证，测试加速比时应使用P=Q=1作为串行baseline
#if DEBUG
    if (rank == 0)
    {
        gemm(A, B, C_serial, m, k, n);
        double max_diff = compare(C_serial, C_parallel, m * n);
        printf("max_diff = %.3e\n", max_diff);
    }
#endif

    // Finalize
    if (rank == 0)
    {
        delete[] A;
        delete[] B;
        delete[] C_serial;
        delete[] C_parallel;
    }
    MPI_Finalize();
    return 0;
}
