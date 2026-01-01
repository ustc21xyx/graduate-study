#!/bin/bash

# 创建提交包
STUDENT_ID="SA25011091"
STUDENT_NAME="徐云翔"
SUBMISSION_NAME="${STUDENT_ID}-${STUDENT_NAME}-第一次作业"

echo "创建提交包: ${SUBMISSION_NAME}.zip"

# 创建临时目录
TEMP_DIR="submission_temp"
rm -rf $TEMP_DIR
mkdir -p $TEMP_DIR/src/openmp
mkdir -p $TEMP_DIR/src/pthread

# 复制源代码
cp src/openmp/prefix_sum.cpp $TEMP_DIR/src/openmp/
cp src/openmp/conv.cpp $TEMP_DIR/src/openmp/
cp src/pthread/prefix_sum.cpp $TEMP_DIR/src/pthread/
cp src/pthread/conv.cpp $TEMP_DIR/src/pthread/

# 创建压缩包
cd $TEMP_DIR
zip -r "../${SUBMISSION_NAME}.zip" src/
cd ..

# 清理
rm -rf $TEMP_DIR

echo "✓ 压缩包已创建: ${SUBMISSION_NAME}.zip"
ls -lh "${SUBMISSION_NAME}.pdf" "${SUBMISSION_NAME}.zip"
