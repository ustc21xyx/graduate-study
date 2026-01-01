## summa矩阵乘法代码框架说明

源码包含一个头文件`summa.h`，提供分布式矩阵的数据结构定义`class matrix`。此外源码还包含三个`.cpp`文件：

- `main.cpp`：提供测试框架，包含二维MPI进程网格初始化、命令行参数解析等功能。
- `matrix.cpp`: 提供分布式矩阵的distribute功能`matrix::matrix`与gather函数`matrix::gather`。
- `gemm.cpp`：提供单节点矩阵乘函数`gemm`与分布式矩阵乘函数`summa_gemm`，其中`gemm`提供单线程实现。

你需要实现/优化上述提到的几个函数，以实现完整的summa矩阵乘算法。部分函数不提供初始实现，直接运行会抛出`not yet implemented`错误。

在实现上述函数后，运行`. run.sh`以运行代码并测试性能。

你可以通过将`main.cpp`中的`#define DEBUG 0`修改为`#define DEBUG 1`以测试并行算法的正确性。

