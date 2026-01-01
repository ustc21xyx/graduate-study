#include "summa.h"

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
    // TODO: 将source_data发送至各进程的data
    data = nullptr;
    printf("matrix::matrix not yet implemented\n");
    MPI_Abort(MPI_COMM_WORLD, 1);
}

void matrix::gather(double *dst_data)
{
    // TODO: 将分布式matrix的data数据合并至rank0的dst_data
    printf("matrix::gather not yet implemented\n");
    MPI_Abort(MPI_COMM_WORLD, 1);
}

matrix::~matrix()
{
    // TODO: 释放matrix资源
    if (data)
        delete[] data;
}
