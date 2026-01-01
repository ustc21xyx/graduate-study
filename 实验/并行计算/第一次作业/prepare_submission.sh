#!/bin/bash

# 准备提交文件脚本
# 根据作业要求准备提交包

STUDENT_ID="SA25011001"
STUDENT_NAME="张三"
SUBMISSION_NAME="${STUDENT_ID}-${STUDENT_NAME}-第一次作业"

echo "======================================"
echo "准备作业提交文件"
echo "======================================"
echo ""

# 创建临时目录
TEMP_DIR="submission_temp"
rm -rf $TEMP_DIR
mkdir -p $TEMP_DIR

echo "1. 复制源代码文件..."
mkdir -p $TEMP_DIR/src/openmp
mkdir -p $TEMP_DIR/src/pthread

cp src/openmp/prefix_sum.cpp $TEMP_DIR/src/openmp/
cp src/openmp/conv.cpp $TEMP_DIR/src/openmp/
cp src/pthread/prefix_sum.cpp $TEMP_DIR/src/pthread/
cp src/pthread/conv.cpp $TEMP_DIR/src/pthread/

echo "   ✓ 已复制 4 个源文件"

echo ""
echo "2. 检查文件结构..."
echo ""
echo "提交包结构预览："
echo "├── ${SUBMISSION_NAME}.pdf (需要手动生成)"
echo "└── src/"
echo "    ├── openmp/"
echo "    │   ├── conv.cpp"
echo "    │   └── prefix_sum.cpp"
echo "    └── pthread/"
echo "        ├── conv.cpp"
echo "        └── prefix_sum.cpp"
echo ""

echo "3. 统计代码行数..."
echo ""
for file in $TEMP_DIR/src/openmp/*.cpp $TEMP_DIR/src/pthread/*.cpp; do
    lines=$(wc -l < "$file")
    echo "   $(basename $(dirname $file))/$(basename $file): $lines 行"
done

echo ""
echo "4. 创建压缩包..."
cd $TEMP_DIR
zip -r "../${SUBMISSION_NAME}.zip" src/
cd ..

echo "   ✓ 已创建 ${SUBMISSION_NAME}.zip"

echo ""
echo "======================================"
echo "准备工作完成！"
echo "======================================"
echo ""
echo "接下来的步骤："
echo "1. 将 实验报告.md 转换为 PDF"
echo "   - 方法1: 使用 pandoc 或在线Markdown转PDF工具"
echo "   - 方法2: 用 Typora/VSCode 导出PDF"
echo ""
echo "2. 将PDF重命名为: ${SUBMISSION_NAME}.pdf"
echo ""
echo "3. 最终提交文件："
echo "   - ${SUBMISSION_NAME}.pdf (计算题+实验报告)"
echo "   - ${SUBMISSION_NAME}.zip (源代码)"
echo ""
echo "4. 上传到科大云盘"
echo ""

# 清理临时目录
rm -rf $TEMP_DIR

echo "临时文件已清理"
echo "======================================"
