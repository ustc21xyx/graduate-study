# CUDA 程序设计（一）学习笔记

**课程信息**
- **课程**：并行程序设计 (COMP6201P.01)
- **章节**：第六章 CUDA 编程（一）
- **讲师**：陈俊仕 (中国科学技术大学 计算机科学与技术学院)
- **时间**：2025 Fall

---

## 1. 异构计算 (Heterogeneous Computing)

### 1.1 基本概念
*   **Host (主机端)**：通常指 CPU。
    *   执行串行代码 (Serial Code)。
    *   使用 C/C++ 或其他语言编程。
    *   拥有独立的系统内存 (CPU Memory)。
*   **Device (设备端)**：通常指 GPU。
    *   执行并行代码 (Parallel Code)。
    *   使用扩展的 C/C++ 编程。
    *   拥有独立的板载内存 (GPU Memory)。
    *   擅长大规模数据并行处理。

### 1.2 异构计算一般流程
1.  **数据拷贝**：从 CPU 内存将数据拷贝到 GPU 内存 (通过 PCI Bus)。
2.  **执行内核**：加载 GPU 代码 (Kernel) 并执行，在片上缓存/处理数据。
3.  **结果回传**：将计算结果从 GPU 内存拷贝回 CPU 内存。

### 1.3 关键术语：Kernel (内核)
*   **定义**：数据并行函数 (Data parallel function)。
*   **特性**：
    *   调用内核会在设备上创建轻量级线程。
    *   由硬件负责创建、执行和调度线程。
*   **编译与加载**：
    *   由 `nvcc` 编译器编译成 PTX 中间代码或特定架构的二进制 (`cubin`)。
    *   Kernel 代码嵌入在应用程序的可执行文件中。
    *   **首次加载机制**：
        *   懒加载 (Lazy Loading)：第一次调用该 Kernel 时加载。
        *   模块加载：加载包含所有 Kernel 的整个模块。
        *   JIT 编译：如有必要，将 PTX 编译为 `cubin`。
        *   代码缓存：缓存 Kernel 以备再次使用。

---

## 2. CUDA 编程基础

### 2.1 Hello World 示例

```cpp
__global__ void mykernel(void) { }

int main() {
    mykernel<<<1, 1>>>();
    printf("Hello, World!\n");
    return 0;
}
```

*   **`__global__` 关键字**：
    *   表明函数在设备 (Device) 上执行。
    *   表明函数在主机 (Host) 端被调用。
    *   `nvcc` 会分离 Host 和 Device 代码，分别调用相应的编译器处理。
*   **`<<<...>>>` 运算符**：
    *   内核启动 (Kernel Launch) 标记。
    *   参数 (例如 `<<<1, 1>>>`) 配置设备上执行代码的计算与存储资源 (Grid 和 Block 的维度)。

### 2.2 函数声明修饰符

| 关键字 | 执行位置 (Executed on) | 调用位置 (Callable from) | 说明 |
| :--- | :--- | :--- | :--- |
| `__global__` | Device | Host | 必须返回 `void` |
| `__device__` | Device | Device | 默认情况下内联 (inline) |
| `__host__` | Host | Host | 普通 C++ 函数 |
| `__host__ __device__` | Host & Device | Host & Device | 编译两个版本，可在两端运行 |

*注意：`__global__ __host__` 组合是无效的。*

**设备端代码限制**：
*   不要使用静态 (`static`) 变量。
*   尽量少用 `malloc()` (计算能力 > 3.0 支持，但应谨慎使用)。

### 2.3 数学运算函数
*   支持 C/C++ 标准库数学函数 (如 `pow`, `sqrt`, `exp`, `sin`, `cos`, `round`)，提供单/双精度版本。
*   **Intrinsic device functions (内建函数)**：
    *   以 `__` 为前缀 (如 `__sinf`, `__exp`, `__fdividef`)。
    *   特点：指令更少，速度更快，但精度较低。

---

## 3. CUDA 内存管理

主机与设备内存是**独立**的实体。

### 3.1 指针规则
*   **设备指针**：指向 GPU 内存。可在 Host 代码中传递，但在 Host 代码中**不可解引用**。
*   **主机指针**：指向 CPU 内存。可在 Device 代码中传递，但在 Device 代码中**不可解引用**。

### 3.2 常用 API (类似 C 语言)

#### `cudaMalloc()`
在设备端全局内存 (Global Memory) 申请空间。
```cpp
float *deviceMemory = NULL;
// 申请空间大小，单位为字节
int size = width * height * sizeof(float);
// 注意需传入指针的地址 (void**)
cudaMalloc((void**)&deviceMemory, size);
```

#### `cudaFree()`
释放 `cudaMalloc` 申请的内存空间。
```cpp
cudaFree(deviceMemory);
```

#### `cudaMemcpy()`
在主机和设备之间传输数据。
```cpp
// 原型
cudaMemcpy(void *dst, const void *src, size_t count, enum cudaMemcpyKind kind);
```
**传输方向 (kind)**：
1.  **Host to Device**:
    ```cpp
    cudaMemcpy(devicePtr, hostPtr, size, cudaMemcpyHostToDevice);
    ```
2.  **Device to Host**:
    ```cpp
    cudaMemcpy(hostPtr, devicePtr, size, cudaMemcpyDeviceToHost);
    ```
3.  **Device to Device**:
    ```cpp
    cudaMemcpy(destPtr, sourcePtr, size, cudaMemcpyDeviceToDevice);
    ```
4.  **Host to Host**: `cudaMemcpyHostToHost`

---

## 4. CUDA 执行模型：线程层次 (Blocks and Threads)

GPU 计算的核心是大规模并行处理，通过并行执行 $N$ 次 Kernel 来代替循环。

### 4.1 层次结构

1.  **Grid (网格)**
    *   对应单个 Kernel 的启动。
    *   由一维、二维或三维的 **Block** 组成。
    *   大小由内置变量 `gridDim` 表示。
    *   索引由内置变量 `blockIdx` 表示。
2.  **Block (线程块)**
    *   一组协同工作的线程。
    *   由一维、二维或三维的 **Thread** 组成。
    *   Grid 中所有 Block 的线程数量是一样的。
    *   大小由内置变量 `blockDim` 表示。
    *   索引由内置变量 `threadIdx` 表示。
    *   限制：每个 Block 最多 1024 个线程 (现代 GPU)。
    *   **硬件映射**：一个 Block 驻留在同一个 SM (Streaming Multiprocessor) 上，共享该核的存储器。
3.  **Thread (线程)**
    *   最小执行单元。
    *   拥有唯一的 Thread ID。

### 4.2 索引计算 (Indexing)

通过内置变量组合计算全局唯一的线程 ID 或内存索引。

*   **1D Grid & 1D Block**:
    `ID = blockIdx.x * blockDim.x + threadIdx.x`
*   **2D Block 内部索引**:
    `Thread ID = threadIdx.x + threadIdx.y * blockDim.x`
*   **3D Block 内部索引**:
    `Thread ID = threadIdx.x + threadIdx.y * blockDim.x + threadIdx.z * blockDim.x * blockDim.y`
*   **2D Grid & 2D Block (映射到 1D 内存)**:
    ```cpp
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    int idx = y * N + x; // N 为宽度
    ```

### 4.3 同步与独立性
*   **Block 内部**：线程可以同步 (`__syncthreads()`)，可以访问共享存储器 (Shared Memory)。
*   **Block 之间**：彼此独立执行 (任意顺序：并行或串行)。**Block 之间不能直接同步**。
*   **可扩展性 (Scalability)**：由于 Block 相互独立，同一份代码可以在不同数量 SM 的 GPU 上运行，硬件自动调度 Block。

---

## 5. 实例分析

### 5.1 向量加法 (Vector Addition)

**Kernel 代码**:
```cpp
__global__ void add(int *a, int *b, int *c) {
    // 利用线程索引处理不同元素
    int idx = threadIdx.x; 
    c[idx] = a[idx] + b[idx];
}
```

**Host 代码流程**:
1.  定义 Host 变量 `a, b, c` 和 Device 指针 `d_a, d_b, d_c`。
2.  `cudaMalloc` 分配设备内存。
3.  初始化 Host 数据。
4.  `cudaMemcpy` (HostToDevice) 将 `a, b` 拷贝至 `d_a, d_b`。
5.  启动 Kernel: `add<<<1, N>>>(d_a, d_b, d_c);` (假设 1 个 Block，N 个线程)。
6.  `cudaMemcpy` (DeviceToHost) 将 `d_c` 结果拷回 `c`。
7.  `free` 和 `cudaFree` 释放内存。

### 5.2 SAXPY (Single Precision A·X + Y)

**数学公式**: $Z = A \cdot X + Y$ (逐元素)

**Kernel 实现**:
```cpp
__global__ void saxpy(int n, float a, const float *x, const float *y, float *z) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    // 边界检查，防止越界
    if (i < n) {
        z[i] = a * x[i] + y[i];
    }
}
```
*注：输入缓冲使用 `const` 修饰表示只读。*

**Host 调用**:
```cpp
int N = 1 << 20; // 1 Million elements
// ... 内存分配 ...
// 拷贝 X 和 Y 到设备 (Z 不需要拷贝，因为它是输出，只需分配空间)
cudaMemcpy(d_x, x, size, cudaMemcpyHostToDevice);
cudaMemcpy(d_y, y, size, cudaMemcpyHostToDevice);

// 启动 Kernel: 4096 blocks * 256 threads = 1M threads
saxpy<<<4096, 256>>>(N, 2.0, d_x, d_y, d_z);

// 拷贝结果回主机
cudaMemcpy(z, d_z, size, cudaMemcpyDeviceToHost);
```
**性能**：相较于 256 线程的 CPU 版本，GPU 可实现 20-25 倍加速。

### 5.3 矩阵乘法 (Matrix Multiplication)

**目标**: 计算 $P = M \times N$ (假定均为 $Width \times Width$ 方阵)。
**复杂度**: $O(Width^3)$。1000x1000 矩阵涉及 10 亿次乘加运算。

**GPU 实现策略 (Naive 版本)**:
1.  **分配内存**: Host 端 P, M, N；Device 端 `devP`, `devM`, `devN`。
2.  **拷贝数据**: M 和 N 拷贝至 Device。
3.  **Kernel 实现**:
    *   每个线程计算 P 中的一个元素。
    *   使用 2D 线程索引映射到矩阵坐标 `(tx, ty)`。
    ```cpp
    __global__ void MatrixMultiplyKernel(const float* devM, const float* devN, float* devP, int width) {
        int tx = threadIdx.x;
        int ty = threadIdx.y;
        float pValue = 0;
        
        // 计算点积：遍历行和列
        for (int k = 0; k < width; k++) {
            float m = devM[ty * width + k]; // 访问 M 的行
            float n = devN[k * width + tx]; // 访问 N 的列
            pValue += m * n;
        }
        // 写回结果
        devP[ty * width + tx] = pValue;
    }
    ```
4.  **启动 Kernel**:
    ```cpp
    dim3 threads(width, width); // 一个 Block 包含所有线程 (仅适用于小矩阵)
    dim3 blocks(1, 1);
    MatrixMultiplyKernel<<<blocks, threads>>>(devM, devN, devP, width);
    ```
5.  **拷贝回结果 & 释放内存**。

**当前实现的局限性**:
*   **内存访问效率低**: 大量的 Global Memory 访问 (每次循环都要读内存)。
*   **规模限制**: 受限于 Block 最大线程数 (1024)。如果 `width > 32`，单个 Block 无法容纳 $width \times width$ 个线程。
*   **假设限制**: 仅处理方阵。

---

## 6. 总结与思考
*   CUDA 编程核心是将串行代码转换为 Host 控制 + Device 并行计算的模式。
*   内存管理 (Malloc/Memcpy) 是异构计算的基础开销。
*   Grid-Block-Thread 层次结构提供了灵活的并行映射和硬件可扩展性。
*   边界检查 (Boundary Check) 在处理非对齐数据大小时至关重要。
*   朴素的矩阵乘法虽然并行度高，但受限于显存带宽和 Block 大小限制，需要进一步优化 (如使用 Shared Memory 分块优化，后续章节内容)。