#pragma once
#include <cstddef>
#include <mpi.h>
#include <omp.h>

#define MAT(mat, i, j, ld) ((mat)[(j) * (ld) + (i)])

class matrix
{
  public:
    // 矩阵维度
    int m, n;
    // 分块大小
    int mb, nb;
    // 进程网格大小
    int P, Q;
    // 进程在网格内的位置
    int p, q;
    // 持有的本地切片维度总和 (由前面的参数计算得到)
    int local_m, local_n;
    // 持有的本地切片数据 (列优先)
    double *data;
    MPI_Comm row_comm;
    MPI_Comm col_comm;

    // source_data是位于rank0的源数据，是一个m_*n_的二维数组(列优先)
    matrix(int m_, int n_, int mb_, int nb_, MPI_Comm row_comm_, MPI_Comm col_comm_, double *source_data = nullptr);
    ~matrix();

    // 将数据集中至rank0
    void gather(double *dst_data);
};

// C += A * B的单进程实现
// 其中A, B, C分别是m*k, k*n, m*n的本地数组
void gemm(double *A, double *B, double *C, int M, int K, int N);

// C += A * B的多进程实现
// 使用MPI通信以及
void summa_gemm(matrix &dist_A, matrix &dist_B, matrix &dist_C);
