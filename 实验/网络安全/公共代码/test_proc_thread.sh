#!/bin/bash
# 进程数/线程数配置对比测试
# 在总核心数固定的情况下，比较不同的进程-线程分配方式

echo "=============================================="
echo "     SUMMA 进程/线程配置对比测试"
echo "=============================================="

# 编译
echo ""
echo "=== 编译 ==="
mpicxx -fopenmp main.cpp matrix.cpp gemm.cpp -o summa -O3 -march=native
if [ $? -ne 0 ]; then
    echo "编译失败!"
    exit 1
fi

# 测试参数
MNK=2048          # 矩阵大小 (与强可扩展性测试一致)
SEED=123          # 随机种子
TOTAL_CORES=36    # 总核心数 (测试不同进程/线程组合)

# 结果文件
RESULT_FILE="proc_thread_results.csv"
LOG_FILE="proc_thread_log.txt"

# 记录测试环境
echo "=== 测试环境 ===" | tee ${LOG_FILE}
echo "日期: $(date)" | tee -a ${LOG_FILE}
echo "主机名: $(hostname)" | tee -a ${LOG_FILE}
echo "CPU: $(lscpu 2>/dev/null | grep 'Model name' | cut -d: -f2 | xargs || sysctl -n machdep.cpu.brand_string 2>/dev/null)" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "=== 测试配置 ===" | tee -a ${LOG_FILE}
echo "矩阵维度: ${MNK}x${MNK}" | tee -a ${LOG_FILE}
echo "总核心数: ${TOTAL_CORES}" | tee -a ${LOG_FILE}
echo "计算量: $(echo "scale=2; 2 * ${MNK}^3 / 10^9" | bc) GFLOP" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "总核心数,进程数,每进程线程数,P,Q,时间(秒),GFLOPS" > ${RESULT_FILE}

echo "=== 开始测试 ===" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}
echo "配置 (进程x线程)  | 进程网格 | 时间(秒)   | GFLOPS" | tee -a ${LOG_FILE}
echo "------------------|----------|------------|--------" | tee -a ${LOG_FILE}

GFLOP=$(echo "scale=6; 2 * ${MNK}^3 / 10^9" | bc)

# 测试不同的进程-线程组合 (总核心数 = 进程数 x 线程数 = 36)
# 格式: "进程数 线程数 P Q"
for config in \
    "1 36 1 1" \
    "4 9 2 2" \
    "9 4 3 3" \
    "36 1 6 6"; do

    NP=$(echo $config | awk '{print $1}')
    NT=$(echo $config | awk '{print $2}')
    P=$(echo $config | awk '{print $3}')
    Q=$(echo $config | awk '{print $4}')

    # 检查配置是否有效
    if [ $((NP * NT)) -ne ${TOTAL_CORES} ]; then
        echo "警告: 配置 ${NP}进程x${NT}线程 != ${TOTAL_CORES}核心, 跳过" | tee -a ${LOG_FILE}
        continue
    fi
    if [ $((P * Q)) -ne ${NP} ]; then
        echo "警告: ${P}x${Q} != ${NP}, 跳过" | tee -a ${LOG_FILE}
        continue
    fi

    export OMP_NUM_THREADS=${NT}

    # 运行3次取平均
    total_time=0
    for run in 1 2 3; do
        output=$(mpirun -n ${NP} ./summa ${MNK} ${P} ${Q} ${SEED} 2>/dev/null)
        time=$(echo "$output" | grep "耗时" | awk -F'：' '{print $2}')
        # 将科学计数法转换为普通小数
        time=$(printf "%.10f" $time)
        total_time=$(echo "$total_time + $time" | bc -l)
    done
    avg_time=$(echo "scale=6; $total_time / 3" | bc -l)
    gflops=$(echo "scale=2; $GFLOP / $avg_time" | bc -l)

    printf "%2d进程 x %2d线程 | %dx%d      | %.6f | %6.2f\n" $NP $NT $P $Q $avg_time $gflops | tee -a ${LOG_FILE}
    echo "${TOTAL_CORES},${NP},${NT},${P},${Q},${avg_time},${gflops}" >> ${RESULT_FILE}
done

echo "" | tee -a ${LOG_FILE}
echo "=== 测试完成 ===" | tee -a ${LOG_FILE}
echo "CSV结果: ${RESULT_FILE}" | tee -a ${LOG_FILE}
echo "完整日志: ${LOG_FILE}" | tee -a ${LOG_FILE}
