#!/bin/bash
# 弱可扩展性测试: 问题规模随进程数增加
# Weak Scaling: 每个进程处理的数据量固定，增加进程数时总问题规模也增加

echo "=============================================="
echo "       SUMMA 弱可扩展性测试 (Weak Scaling)"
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
BASE_SIZE=512     # 单进程时的矩阵大小
SEED=123          # 随机种子
THREADS=2         # 每进程线程数 (36进程×2线程=72<80物理核心)
export OMP_NUM_THREADS=${THREADS}

# 结果文件
RESULT_FILE="weak_scaling_results.csv"
LOG_FILE="weak_scaling_log.txt"

# 记录测试环境
echo "=== 测试环境 ===" | tee ${LOG_FILE}
echo "日期: $(date)" | tee -a ${LOG_FILE}
echo "主机名: $(hostname)" | tee -a ${LOG_FILE}
echo "CPU: $(lscpu 2>/dev/null | grep 'Model name' | cut -d: -f2 | xargs || sysctl -n machdep.cpu.brand_string 2>/dev/null)" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "=== 测试配置 ===" | tee -a ${LOG_FILE}
echo "基准矩阵大小 (1进程): ${BASE_SIZE}x${BASE_SIZE}" | tee -a ${LOG_FILE}
echo "每进程线程数: ${THREADS}" | tee -a ${LOG_FILE}
echo "弱可扩展性: 矩阵大小 = ${BASE_SIZE} * P (保持每进程数据量固定)" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}

echo "进程数,P,Q,矩阵大小,时间(秒),弱可扩展效率(%)" > ${RESULT_FILE}

echo "=== 开始测试 ===" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}
echo "进程配置      | 矩阵大小  | 时间(秒)   | 效率(%)" | tee -a ${LOG_FILE}
echo "--------------|-----------|------------|--------" | tee -a ${LOG_FILE}

baseline_time=0

# 测试不同进程配置 (保持每进程工作量大致相同)
# 矩阵大小 = BASE_SIZE * P，保持每进程本地数据量相同

for config in "1 1 512" "2 2 1024" "3 3 1536" "4 4 2048" "5 5 2560" "6 6 3072"; do
    P=$(echo $config | awk '{print $1}')
    Q=$(echo $config | awk '{print $2}')
    MNK=$(echo $config | awk '{print $3}')
    NP=$((P * Q))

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

    # 记录基准时间
    if [ $NP -eq 1 ]; then
        baseline_time=$avg_time
    fi

    # 弱可扩展效率 = T1 / Tp (理想情况为100%)
    weak_eff=$(echo "scale=1; 100 * $baseline_time / $avg_time" | bc -l)

    printf "%dx%d (%2d进程) | %4dx%4d | %.6f | %5.1f\n" $P $Q $NP $MNK $MNK $avg_time $weak_eff | tee -a ${LOG_FILE}
    echo "${NP},${P},${Q},${MNK},${avg_time},${weak_eff}" >> ${RESULT_FILE}
done

echo "" | tee -a ${LOG_FILE}
echo "=== 测试完成 ===" | tee -a ${LOG_FILE}
echo "CSV结果: ${RESULT_FILE}" | tee -a ${LOG_FILE}
echo "完整日志: ${LOG_FILE}" | tee -a ${LOG_FILE}
echo "" | tee -a ${LOG_FILE}
echo "注: 弱可扩展效率=T1/Tp，理想值为100%" | tee -a ${LOG_FILE}
