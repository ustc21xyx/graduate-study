// gemm.cpp
// 本文件提供:
//  1. 单进程的gemm运算
//  2. 多进程的summa_gemm运算
// 你的任务是：
//  1. 使用openmp对gemm方法进行优化
//  2. 使用mpi对gemm方法进行优化
#include "summa.h"

void gemm(double *A, double *B, double *C, int M, int K, int N)
{
    // TODO: openmp优化
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < K; k++)
                MAT(C, i, j, M) += MAT(A, i, k, M) * MAT(B, k, j, K);
}

void summa_gemm(matrix &dist_A, matrix &dist_B, matrix &dist_C)
{
    // TODO: summa实现
    printf("summa_gemm not yet implemented\n");
    MPI_Abort(MPI_COMM_WORLD, 1);
}
