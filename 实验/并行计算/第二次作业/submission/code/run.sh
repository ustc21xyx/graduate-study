#!/bin/bash
# Prefer system OpenMPI over conda OpenMPI (more stable wrapper/compiler defaults).
MPICXX="${MPICXX:-/usr/bin/mpicxx}"
MPIRUN="${MPIRUN:-/usr/bin/mpirun}"
if [ ! -x "$MPICXX" ]; then MPICXX="$(command -v mpicxx)"; fi
if [ ! -x "$MPIRUN" ]; then MPIRUN="$(command -v mpirun)"; fi

# ---------------------------在此处调整运行参数-----------------------------------
# 进程网格维度
P=2
Q=2
PQ=$((P * Q))
# 每进程的线程数
export OMP_NUM_THREADS=2
# 矩阵维度 (应为分块大小64的倍数)
MNK=1024
# 随机种子
SEED=123

# ---------------------------------编译-------------------------------------------
echo "=== 编译 SUMMA ==="
"${MPICXX}" -fopenmp main.cpp matrix.cpp gemm.cpp -o summa -O3
if [ $? -ne 0 ]; then
    echo "编译失败!"
    exit 1
fi
echo "编译成功!"

# ---------------------------------运行-------------------------------------------
echo ""
echo "=== 运行配置 ==="
echo "进程网格: ${P}x${Q} = ${PQ} 进程"
echo "每进程线程数: ${OMP_NUM_THREADS}"
echo "矩阵维度: ${MNK}x${MNK}"
echo ""
echo "=== 开始运行 ==="
"${MPIRUN}" -n ${PQ} ./summa ${MNK} ${P} ${Q} ${SEED}
