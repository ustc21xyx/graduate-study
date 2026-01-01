#!/bin/bash
# 正确性验证测试
# 开启DEBUG模式，验证并行结果与串行结果一致

echo "=============================================="
echo "       SUMMA 正确性验证测试"
echo "=============================================="

# 修改DEBUG为1并编译
echo ""
echo "=== 编译 (DEBUG模式) ==="
sed -i 's/#define DEBUG 0/#define DEBUG 1/' main.cpp
mpicxx -fopenmp main.cpp matrix.cpp gemm.cpp -o summa_debug -O3
if [ $? -ne 0 ]; then
    echo "编译失败!"
    sed -i 's/#define DEBUG 1/#define DEBUG 0/' main.cpp
    exit 1
fi

SEED=123
export OMP_NUM_THREADS=2

echo ""
echo "=== 开始验证 ==="
echo ""
echo "配置          | 矩阵大小 | max_diff"
echo "--------------|----------|------------"

all_pass=true

# 测试不同配置
for config in "1 1 128" "2 2 256" "1 4 256" "4 1 256" "2 2 512" "3 3 192"; do
    P=$(echo $config | awk '{print $1}')
    Q=$(echo $config | awk '{print $2}')
    MNK=$(echo $config | awk '{print $3}')
    NP=$((P * Q))

    output=$(mpirun -n ${NP} ./summa_debug ${MNK} ${P} ${Q} ${SEED} 2>/dev/null)
    max_diff=$(echo "$output" | grep "max_diff" | awk -F'= ' '{print $2}')

    # 检查是否通过 (max_diff应该接近0)
    pass="PASS"
    if [ -z "$max_diff" ]; then
        pass="FAIL (无输出)"
        all_pass=false
    else
        # 转换科学计数法并比较
        diff_val=$(printf "%.10f" $max_diff)
        is_fail=$(awk "BEGIN {print ($diff_val > 1e-6) ? 1 : 0}")
        if [ "$is_fail" -eq 1 ]; then
            pass="FAIL"
            all_pass=false
        fi
    fi

    printf "%dx%d (%2d进程) | %4d     | %s (%s)\n" $P $Q $NP $MNK "$max_diff" "$pass"
done

# 恢复DEBUG为0
sed -i 's/#define DEBUG 1/#define DEBUG 0/' main.cpp
rm -f summa_debug

echo ""
if [ "$all_pass" = true ]; then
    echo "=== 所有测试通过! ==="
else
    echo "=== 部分测试失败! ==="
fi
