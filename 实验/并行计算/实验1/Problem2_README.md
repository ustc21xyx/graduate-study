# Problem 2: 编程题说明

## 📁 文件结构

```
第一次作业/
├── src/
│   ├── openmp/
│   │   ├── prefix_sum.cpp    # Problem 2A OpenMP版本
│   │   └── conv.cpp           # Problem 2B OpenMP版本
│   └── pthread/
│       ├── prefix_sum.cpp    # Problem 2A Pthreads版本
│       └── conv.cpp           # Problem 2B Pthreads版本
├── bin/                      # 编译后的可执行文件
├── Makefile                  # 编译脚本
└── Problem2_README.md        # 本文档
```

## 🚀 编译方法

### 方式1: 使用Makefile（推荐）

```bash
# 编译所有程序
make

# 清理编译结果
make clean

# 查看帮助
make help
```

### 方式2: 手动编译

**OpenMP版本:**
```bash
g++ -O3 -std=c++11 -fopenmp src/openmp/prefix_sum.cpp -o bin/prefix_sum_omp
g++ -O3 -std=c++11 -fopenmp src/openmp/conv.cpp -o bin/conv_omp
```

**Pthreads版本:**
```bash
g++ -O3 -std=c++11 -pthread src/pthread/prefix_sum.cpp -o bin/prefix_sum_pthread
g++ -O3 -std=c++11 -pthread src/pthread/conv.cpp -o bin/conv_pthread
```

## 💻 运行方法

### Problem 2A: 前缀和

**OpenMP版本:**
```bash
./bin/prefix_sum_omp <n> <num_threads>
# 示例: ./bin/prefix_sum_omp 10000000 8
```

**Pthreads版本:**
```bash
./bin/prefix_sum_pthread <n> <num_threads>
# 示例: ./bin/prefix_sum_pthread 10000000 8
```

**参数说明:**
- `n`: 数组长度
- `num_threads`: 线程数

### Problem 2B: 高斯卷积

**OpenMP版本:**
```bash
./bin/conv_omp <input_file> <output_file> <k> <num_threads>
# 示例: ./bin/conv_omp input.bmp output.bmp 5 8
```

**Pthreads版本:**
```bash
./bin/conv_pthread <input_file> <output_file> <k> <num_threads>
# 示例: ./bin/conv_pthread input.bmp output.bmp 5 8
```

**参数说明:**
- `input_file`: 输入BMP图像文件
- `output_file`: 输出BMP图像文件
- `k`: 卷积核大小（如5表示5x5卷积核）
- `num_threads`: 线程数

## 🔧 环境要求

### OpenMP版本

- **Linux**: g++ 4.2+ (内置OpenMP支持)
- **macOS**: 需要安装支持OpenMP的g++
  ```bash
  brew install gcc
  # 然后使用 g++-13 或 g++-12 编译
  ```
- **Windows**: MinGW-w64 或 Visual Studio

### Pthreads版本

- **Linux/macOS**: 内置支持
- **Windows**: 需要安装pthread库

## 📊 性能测试示例

### 前缀和强扩展性测试
```bash
# 固定问题规模n=10000000，改变线程数
for t in 1 2 4 8 16; do
    echo "Threads: $t"
    ./bin/prefix_sum_pthread 10000000 $t
done
```

### 前缀和弱扩展性测试
```bash
# 问题规模随线程数同比增长
for t in 1 2 4 8 16; do
    n=$((t * 1000000))
    echo "Threads: $t, n: $n"
    ./bin/prefix_sum_pthread $n $t
done
```

## 🎯 算法设计

### Problem 2A: 并行前缀和

**算法思路:**
1. **分块**: 将数组分成num_threads块
2. **局部前缀和**: 每个线程独立计算其负责块的局部前缀和
3. **块和计算**: 收集每个块的最后一个元素（块和）
4. **块和前缀和**: 串行计算块和的前缀和
5. **全局调整**: 每个线程将前面所有块的和加到自己块的所有元素上

**时间复杂度:**
- 串行: O(n)
- 并行: O(n/p + p)，其中p为线程数

### Problem 2B: 并行高斯卷积

**算法思路:**
1. **卷积核生成**: 生成k×k的高斯卷积核并归一化
2. **并行卷积**: 每个线程处理图像的一部分行
3. **边界处理**: 使用clamp策略处理边界像素

**时间复杂度:**
- 串行: O(n × m × k²)，其中n×m为图像尺寸
- 并行: O((n × m × k²)/p)，其中p为线程数

## 📝 注意事项

1. **macOS兼容性**: 本实现使用自定义Barrier替代pthread_barrier（macOS不支持）
2. **BMP格式**: 仅支持24位BMP图像
3. **内存对齐**: BMP图像行数据需要4字节对齐
4. **数值溢出**: 前缀和使用long long避免溢出

## ✅ 验证方法

两个程序都包含正确性验证：
- 前缀和: 对比并行结果与串行结果
- 卷积: 输出串行和并行的执行时间对比

## 🐛 故障排除

### 编译错误: "unsupported option '-fopenmp'"
- macOS系统clang不支持OpenMP
- 解决方案: 安装gcc (`brew install gcc`)

### 运行错误: "无法打开文件"
- 检查输入文件路径是否正确
- BMP文件必须是24位格式

### 并行效率低
- 问题规模太小，线程开销超过计算开销
- 建议: 增大问题规模或减少线程数
