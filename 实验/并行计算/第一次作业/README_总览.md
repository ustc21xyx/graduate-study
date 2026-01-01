# PP2025 并行计算第一次作业

## 📁 完整文件结构

```
第一次作业/
├── PP2025-第一次作业.pdf          # 作业题目
│
├── Problem 1: 计算题
│   ├── Problem1_答案.md           # 计算题答案文档
│   ├── generate_plots.py          # 图表生成脚本
│   ├── performance_curves.png     # 性能曲线图
│   └── max_nodes_analysis.png     # 最大节点数分析图
│
├── Problem 2: 编程题
│   ├── src/
│   │   ├── openmp/
│   │   │   ├── prefix_sum.cpp    # 前缀和 OpenMP版本
│   │   │   └── conv.cpp           # 高斯卷积 OpenMP版本
│   │   └── pthread/
│   │       ├── prefix_sum.cpp    # 前缀和 Pthreads版本
│   │       └── conv.cpp           # 高斯卷积 Pthreads版本
│   ├── bin/                       # 编译后的可执行文件
│   ├── Makefile                   # 编译脚本
│   └── Problem2_README.md         # 编程题说明文档
│
└── README_总览.md                  # 本文档
```

## ✅ 完成内容

### Problem 1: 计算题 ✓

- [x] **问题1**：理想情况下的强扩展性分析
- [x] **问题2**：扩大规模后的分析
- [x] **问题3**：引入通信开销的实际性能分析
- [x] **问题4**：满足最低并行效率约束 (P_max = 541)

### Problem 2: 编程题 ✓

- [x] **2A**: 前缀和并行化 (OpenMP + Pthreads)
- [x] **2B**: 高斯卷积并行化 (OpenMP + Pthreads)
- [x] 正确性验证通过
- [x] 支持macOS和Linux

## 🚀 快速开始

### Problem 1: 查看计算题答案

```bash
# 查看答案
open Problem1_答案.md

# 重新生成图表
python3 generate_plots.py
```

### Problem 2: 编译运行编程题

```bash
# 编译所有程序
make

# 运行前缀和测试（Pthreads版本）
./bin/prefix_sum_pthread 10000000 8

# 运行高斯卷积（Pthreads版本）
./bin/conv_pthread input.bmp output.bmp 5 8

# 查看详细说明
cat Problem2_README.md
```

## 📝 作业提交格式

按照作业要求，提交内容应包含：

```
SA25011001-张三-第一次作业.zip
├── SA25011001-张三-第一次作业.pdf    # 计算题+实验报告
└── src/
    ├── pthread/
    │   ├── conv.cpp
    │   └── prefix_sum.cpp
    └── openmp/
        ├── conv.cpp
        └── prefix_sum.cpp
```

## 🔧 环境要求

- **C++编译器**: g++ 或 clang++ (支持C++11)
- **OpenMP**: 需要支持OpenMP的编译器
  - Linux: g++ 4.2+
  - macOS: `brew install gcc`
- **Pthreads**: 内置支持
- **Python**: 3.x (用于生成图表)
- **Python库**: matplotlib, numpy

## 📖 详细文档

- [Problem 1 计算题答案](Problem1_答案.md) - 完整的数学推导和答案
- [Problem 2 编程题说明](Problem2_README.md) - 编译、运行和测试方法

## ✨ 技术亮点

### Problem 1
- ✓ 使用解析法求解不等式（非二分法）
- ✓ 完整的LaTeX数学公式
- ✓ 中文标签的性能曲线图
- ✓ 数值准确（P=1024理想加速比修正为461.808）

### Problem 2
- ✓ 高效的三阶段并行前缀和算法
- ✓ 自定义Barrier实现（macOS兼容）
- ✓ 完整的BMP图像处理（24位）
- ✓ 自动正确性验证
- ✓ 性能统计输出

## 🎯 关键结果

### Problem 1 主要结论

1. **理想加速比** (P=256): 196.402 (效率76.72%)
2. **实际加速比** (P=256): 194.063 (效率75.80%)
3. **最大节点数** (E≥60%): 541个节点
4. **主要瓶颈**: 固定串行时间（0.5秒）

### Problem 2 测试结果

**前缀和** (n=1000000, 4线程):
- 串行时间: 0.001秒
- 并行时间: 0.0007秒
- 加速比: 1.46
- 正确性: ✓ 通过

## 🐛 常见问题

**Q: macOS编译OpenMP版本失败？**
A: 安装homebrew gcc: `brew install gcc`

**Q: pthread_barrier相关错误？**
A: 已实现自定义Barrier，代码兼容macOS

**Q: BMP文件读取失败？**
A: 仅支持24位BMP格式

## 📊 性能测试建议

### 强扩展性测试
```bash
# 固定问题规模，增加线程数
for t in 1 2 4 8 16; do
    ./bin/prefix_sum_pthread 10000000 $t
done
```

### 弱扩展性测试
```bash
# 问题规模随线程数同比增长
for t in 1 2 4 8; do
    n=$((t * 1000000))
    ./bin/prefix_sum_pthread $n $t
done
```

## 📧 相关文件

- 作业题目: PP2025-第一次作业.pdf
- 计算题答案: Problem1_答案.md
- 编程题说明: Problem2_README.md
- 图表生成: generate_plots.py
- 编译脚本: Makefile
