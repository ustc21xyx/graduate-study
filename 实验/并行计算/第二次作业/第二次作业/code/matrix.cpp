#include "summa.h"
#include <cstring>
#include <algorithm>

// 计算进程在某个维度上持有的本地大小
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

matrix::matrix(int m_, int n_, int mb_, int nb_, MPI_Comm row_comm_, MPI_Comm col_comm_, double *source_data)
{
    m = m_;
    n = n_;
    mb = mb_;
    nb = nb_;
    row_comm = row_comm_;
    col_comm = col_comm_;
    MPI_Comm_size(col_comm, &P);
    MPI_Comm_size(row_comm, &Q);
    MPI_Comm_rank(col_comm, &p);
    MPI_Comm_rank(row_comm, &q);

    // 计算本地维度
    local_m = compute_local_dim(m, mb, P, p);
    local_n = compute_local_dim(n, nb, Q, q);

    // 分配本地存储
    data = new double[local_m * local_n]();

    // 获取全局rank
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    int num_row_blocks = (m + mb - 1) / mb;
    int num_col_blocks = (n + nb - 1) / nb;

    if (world_rank == 0) {
        // rank0: 分发数据给所有进程
        for (int dest_p = 0; dest_p < P; dest_p++) {
            for (int dest_q = 0; dest_q < Q; dest_q++) {
                int dest_rank = dest_p * Q + dest_q;
                int dest_local_m = compute_local_dim(m, mb, P, dest_p);
                int dest_local_n = compute_local_dim(n, nb, Q, dest_q);

                double *send_buf = new double[dest_local_m * dest_local_n]();

                // 填充要发送的数据（列优先存储）
                int local_col = 0;
                for (int bj = dest_q; bj < num_col_blocks; bj += Q) {
                    int col_start = bj * nb;
                    int col_end = std::min(col_start + nb, n);
                    int block_cols = col_end - col_start;

                    int local_row = 0;
                    for (int bi = dest_p; bi < num_row_blocks; bi += P) {
                        int row_start = bi * mb;
                        int row_end = std::min(row_start + mb, m);
                        int block_rows = row_end - row_start;

                        // 复制这个块的数据
                        for (int jj = 0; jj < block_cols; jj++) {
                            for (int ii = 0; ii < block_rows; ii++) {
                                MAT(send_buf, local_row + ii, local_col + jj, dest_local_m) =
                                    MAT(source_data, row_start + ii, col_start + jj, m);
                            }
                        }
                        local_row += block_rows;
                    }
                    local_col += block_cols;
                }

                if (dest_rank == 0) {
                    // 自己的数据直接复制
                    memcpy(data, send_buf, dest_local_m * dest_local_n * sizeof(double));
                } else {
                    MPI_Send(send_buf, dest_local_m * dest_local_n, MPI_DOUBLE, dest_rank, 0, MPI_COMM_WORLD);
                }
                delete[] send_buf;
            }
        }
    } else {
        // 其他进程：接收数据
        MPI_Recv(data, local_m * local_n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
}

void matrix::gather(double *dst_data)
{
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    int num_row_blocks = (m + mb - 1) / mb;
    int num_col_blocks = (n + nb - 1) / nb;

    if (world_rank == 0) {
        // rank0: 收集所有进程的数据
        for (int src_p = 0; src_p < P; src_p++) {
            for (int src_q = 0; src_q < Q; src_q++) {
                int src_rank = src_p * Q + src_q;
                int src_local_m = compute_local_dim(m, mb, P, src_p);
                int src_local_n = compute_local_dim(n, nb, Q, src_q);

                double *recv_buf;
                if (src_rank == 0) {
                    recv_buf = data;
                } else {
                    recv_buf = new double[src_local_m * src_local_n];
                    MPI_Recv(recv_buf, src_local_m * src_local_n, MPI_DOUBLE, src_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                }

                // 将收到的数据放回正确位置
                int local_col = 0;
                for (int bj = src_q; bj < num_col_blocks; bj += Q) {
                    int col_start = bj * nb;
                    int col_end = std::min(col_start + nb, n);
                    int block_cols = col_end - col_start;

                    int local_row = 0;
                    for (int bi = src_p; bi < num_row_blocks; bi += P) {
                        int row_start = bi * mb;
                        int row_end = std::min(row_start + mb, m);
                        int block_rows = row_end - row_start;

                        // 复制这个块的数据
                        for (int jj = 0; jj < block_cols; jj++) {
                            for (int ii = 0; ii < block_rows; ii++) {
                                MAT(dst_data, row_start + ii, col_start + jj, m) =
                                    MAT(recv_buf, local_row + ii, local_col + jj, src_local_m);
                            }
                        }
                        local_row += block_rows;
                    }
                    local_col += block_cols;
                }

                if (src_rank != 0) {
                    delete[] recv_buf;
                }
            }
        }
    } else {
        // 其他进程：发送数据给rank0
        MPI_Send(data, local_m * local_n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    }
}

matrix::~matrix()
{
    if (data)
        delete[] data;
}
