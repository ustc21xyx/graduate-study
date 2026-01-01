// gemm.cpp
// 本文件提供:
//  1. 单进程的gemm运算
//  2. 多进程的summa_gemm运算
#include "summa.h"
#include <cstring>
#include <algorithm>

void gemm(double *A, double *B, double *C, int M, int K, int N)
{
    // A,B,C均为列主序；让i作为最内层能保证对A/C是连续访问。
    // 并行化j维度，避免写C的竞争（每个线程负责不同列）。
    #pragma omp parallel for schedule(static)
    for (int j = 0; j < N; j++) {
        for (int k = 0; k < K; k++) {
            double b_kj = MAT(B, k, j, K);
            for (int i = 0; i < M; i++) {
                MAT(C, i, j, M) += MAT(A, i, k, M) * b_kj;
            }
        }
    }
}

// 计算进程在某个维度上持有的本地大小（与matrix.cpp中相同）
static int compute_local_dim(int global_dim, int block_size, int num_procs, int my_rank)
{
    int num_blocks = (global_dim + block_size - 1) / block_size;
    int local_dim = 0;
    for (int b = my_rank; b < num_blocks; b += num_procs) {
        int block_start = b * block_size;
        int block_end = std::min(block_start + block_size, global_dim);
        local_dim += (block_end - block_start);
    }
    return local_dim;
}

// 获取第block_idx个块（在进程proc_rank持有的块中）在本地数据中的偏移
static int get_local_block_offset(int global_dim, int block_size, int num_procs, int proc_rank, int block_idx)
{
    int offset = 0;
    int count = 0;
    int num_blocks = (global_dim + block_size - 1) / block_size;
    for (int b = proc_rank; b < num_blocks; b += num_procs) {
        if (count == block_idx) break;
        int block_start = b * block_size;
        int block_end = std::min(block_start + block_size, global_dim);
        offset += (block_end - block_start);
        count++;
    }
    return offset;
}

// 获取全局块索引对应的实际块大小
static int get_block_size(int global_dim, int block_size, int global_block_idx)
{
    int block_start = global_block_idx * block_size;
    int block_end = std::min(block_start + block_size, global_dim);
    return block_end - block_start;
}

void summa_gemm(matrix &dist_A, matrix &dist_B, matrix &dist_C)
{
    // SUMMA算法: C += A * B
    // A: m x k, B: k x n, C: m x n
    // 按k维度的块进行迭代

    int P = dist_C.P;
    int Q = dist_C.Q;
    int p = dist_C.p;
    int q = dist_C.q;

    int m = dist_C.m;
    int n = dist_C.n;
    int k = dist_A.n;  // A的列数 = B的行数

    int mb = dist_C.mb;
    int nb = dist_C.nb;
    int kb = dist_A.nb;  // A的列块大小 = B的行块大小

    int num_k_blocks = (k + kb - 1) / kb;

    // 分配广播缓冲区
    // A的一个块列的本地部分: local_m x kb
    // B的一个块行的本地部分: kb x local_n
    int max_kb = kb;  // 最后一个块可能更小
    double *A_buf = new double[dist_C.local_m * max_kb]();
    double *B_buf = new double[max_kb * dist_C.local_n]();

    // 按k维度的块迭代
    for (int kk = 0; kk < num_k_blocks; kk++) {
        int actual_kb = get_block_size(k, kb, kk);

        // 确定哪个进程列持有A的第kk个块列
        int owner_q = kk % Q;
        // 确定哪个进程行持有B的第kk个块行
        int owner_p = kk % P;

        // 计算这个进程在owner_q列中，A的第kk块列是第几个本地块
        int local_k_block_in_A = kk / Q;
        // 计算这个进程在owner_p行中，B的第kk块行是第几个本地块
        int local_k_block_in_B = kk / P;

        // --- 行广播A的块列 ---
        if (q == owner_q) {
            // 我持有A的这个块列，需要提取并广播
            // A的块列在本地数据中的列偏移
            int col_offset = get_local_block_offset(k, kb, Q, owner_q, local_k_block_in_A);

            // 从本地A数据提取块列到A_buf
            for (int jj = 0; jj < actual_kb; jj++) {
                for (int ii = 0; ii < dist_A.local_m; ii++) {
                    MAT(A_buf, ii, jj, dist_A.local_m) = MAT(dist_A.data, ii, col_offset + jj, dist_A.local_m);
                }
            }
        }
        // 在行方向广播A_buf
        MPI_Bcast(A_buf, dist_A.local_m * actual_kb, MPI_DOUBLE, owner_q, dist_C.row_comm);

        // --- 列广播B的块行 ---
        if (p == owner_p) {
            // 我持有B的这个块行，需要提取并广播
            // B的块行在本地数据中的行偏移
            int row_offset = get_local_block_offset(k, kb, P, owner_p, local_k_block_in_B);

            // 从本地B数据提取块行到B_buf
            for (int jj = 0; jj < dist_B.local_n; jj++) {
                for (int ii = 0; ii < actual_kb; ii++) {
                    MAT(B_buf, ii, jj, actual_kb) = MAT(dist_B.data, row_offset + ii, jj, dist_B.local_m);
                }
            }
        }
        // 在列方向广播B_buf
        MPI_Bcast(B_buf, actual_kb * dist_B.local_n, MPI_DOUBLE, owner_p, dist_C.col_comm);

        // --- 本地矩阵乘法 ---
        gemm(A_buf, B_buf, dist_C.data, dist_C.local_m, actual_kb, dist_C.local_n);
    }

    delete[] A_buf;
    delete[] B_buf;
}
