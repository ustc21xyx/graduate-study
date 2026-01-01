#!/bin/bash
# 强可扩展性测试: 固定问题规模，增加进程数
# Strong Scaling: 固定矩阵大小，观察增加进程数时性能变化

echo "=============================================="
echo "       SUMMA 强可扩展性测试 (Strong Scaling)"
echo "=============================================="

# 编译
echo ""
echo "=== 编译 ==="
mpicxx -fopenmp main.cpp matrix.cpp gemm.cpp -o summa -O3
if [ $? -ne 0 ]; then
    echo "编译失败!"
    exit 1
fi

# 测试参数
MNK=4096          # 固定矩阵大小
SEED=123          # 随机种子
THREADS=4         # 每进程线程数
export OMP_NUM_THREADS=${THREADS}

# 结果文件
RESULT_FILE="strong_scaling_results.csv"
LOG_FILE="strong_scaling_log.txt"

# 记录测试环境
echo "=== 测试环境 ===" | tee ${LOG_FILE}
echo "日期: $(date)" | tee -a ${LOG_FILE}
echo "主机名: $(hostname)" | tee -a ${LOG_FILE}
echo "CPU: $(lscpu 2>/dev/null | grep 'Model name' | cut -d: -f2 | xargs || sysctl -n machdep.cpu.brand_string 2>/dev/null)" | tee -a ${LOG_FILE}
echo "MPI版本: $(mpirun --version 2>&1 | head -1)" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "=== 测试配置 ===" | tee -a ${LOG_FILE}
echo "矩阵维度: ${MNK}x${MNK}" | tee -a ${LOG_FILE}
echo "每进程线程数: ${THREADS}" | tee -a ${LOG_FILE}
echo "计算量: $(awk "BEGIN {printf \"%.2f\", 2 * ${MNK}^3 / 10^9}") GFLOP" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "进程数,P,Q,时间(秒),加速比,并行效率(%)" > ${RESULT_FILE}

echo "=== 开始测试 ===" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}
echo "进程配置      | 时间(秒)   | 加速比 | 效率(%)" | tee -a ${LOG_FILE}
echo "--------------|------------|--------|--------" | tee -a ${LOG_FILE}

baseline_time=0

# 测试不同进程配置 (1, 2, 4, 9, 16, 25, 36进程)
for config in "1 1" "1 2" "2 1" "2 2" "3 3" "4 4" "5 5" "6 6"; do
    P=$(echo $config | awk '{print $1}')
    Q=$(echo $config | awk '{print $2}')
    NP=$((P * Q))

    # 运行3次取平均
    total_time=0
    for run in 1 2 3; do
        output=$(mpirun -n ${NP} ./summa ${MNK} ${P} ${Q} ${SEED} 2>/dev/null)
        time=$(echo "$output" | grep "耗时" | awk -F'：' '{print $2}')
        # 转换科学计数法为普通小数
        time=$(printf "%.10f" $time)
        total_time=$(awk "BEGIN {print $total_time + $time}")
    done
    avg_time=$(awk "BEGIN {printf \"%.6f\", $total_time / 3}")

    # 记录基准时间
    if [ $NP -eq 1 ]; then
        baseline_time=$avg_time
    fi

    # 计算加速比和效率
    speedup=$(awk "BEGIN {printf \"%.2f\", $baseline_time / $avg_time}")
    efficiency=$(awk "BEGIN {printf \"%.1f\", 100 * $baseline_time / ($avg_time * $NP)}")

    printf "%dx%d (%2d进程) | %.6f | %6.2f | %5.1f\n" $P $Q $NP $avg_time $speedup $efficiency | tee -a ${LOG_FILE}
    echo "${NP},${P},${Q},${avg_time},${speedup},${efficiency}" >> ${RESULT_FILE}
done

echo "" | tee -a ${LOG_FILE}
echo "=== 测试完成 ===" | tee -a ${LOG_FILE}
echo "CSV结果: ${RESULT_FILE}" | tee -a ${LOG_FILE}
echo "完整日志: ${LOG_FILE}" | tee -a ${LOG_FILE}
