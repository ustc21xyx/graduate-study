#!/bin/bash
# 综合测试脚本 - 运行所有性能测试
# 在Ubuntu上使用: bash test_all.sh

echo "=============================================="
echo "       SUMMA 综合性能测试"
echo "=============================================="
echo ""
echo "本脚本将依次运行:"
echo "  1. 正确性验证"
echo "  2. 强可扩展性测试"
echo "  3. 弱可扩展性测试"
echo "  4. 进程/线程配置对比测试"
echo ""
echo "预计耗时: 10-30分钟 (取决于硬件)"
echo ""
echo "按 Enter 继续..."
read

START_TIME=$(date +%s)

# 1. 正确性验证
echo ""
echo "########################################"
echo "#     1/4 正确性验证                   #"
echo "########################################"
bash test_correctness.sh
if [ $? -ne 0 ]; then
    echo "正确性验证失败，终止测试"
    exit 1
fi

echo ""
echo "按 Enter 继续下一项测试..."
read

# 2. 强可扩展性测试
echo ""
echo "########################################"
echo "#     2/4 强可扩展性测试               #"
echo "########################################"
bash test_strong_scaling.sh

echo ""
echo "按 Enter 继续下一项测试..."
read

# 3. 弱可扩展性测试
echo ""
echo "########################################"
echo "#     3/4 弱可扩展性测试               #"
echo "########################################"
bash test_weak_scaling.sh

echo ""
echo "按 Enter 继续下一项测试..."
read

# 4. 进程/线程配置对比测试
echo ""
echo "########################################"
echo "#     4/4 进程/线程配置对比测试        #"
echo "########################################"
bash test_proc_thread.sh

END_TIME=$(date +%s)
DURATION=$((END_TIME - START_TIME))

echo ""
echo "=============================================="
echo "       所有测试完成!"
echo "=============================================="
echo ""
echo "总耗时: ${DURATION} 秒"
echo ""
echo "生成的结果文件:"
echo "  CSV数据:"
echo "    - strong_scaling_results.csv"
echo "    - weak_scaling_results.csv"
echo "    - proc_thread_results.csv"
echo ""
echo "  完整日志:"
echo "    - strong_scaling_log.txt"
echo "    - weak_scaling_log.txt"
echo "    - proc_thread_log.txt"
