# ---------------------------在此处调整运行参数-----------------------------------
# 进程网格维度
P=2
Q=2
PQ=$(expr $P \* $Q)
# 每进程的线程数
export OMP_NUM_THREADS=2
# 矩阵维度
export MNK=2
# 随机种子
export SEED=123

# ---------------------------------运行-------------------------------------------
export OMPI_MCA_btl_openib_warn_no_device_params_found=0
mpicxx -fopenmp main.cpp matrix.cpp gemm.cpp -o summa
mpirun -n ${PQ} ./summa ${MNK} ${P} ${Q} ${SEED}
