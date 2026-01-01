# CUDA程序设计：第七章 CUDA性能优化（二）

**课程信息**
- **课程**：并行程序设计 (COMP6201P.01)
- **讲师**：陈俊仕
- **时间**：2025 Fall
- **单位**：中国科学技术大学 计算机科学与技术学院

---

## 1. 内存合并 (Memory Coalescing)

### 1.1 概述
对全局内存（Global Memory）的合并访问是CUDA编程中最重要的性能考虑因素。
- Warp 中线程的加载/存储操作可以合并为一条指令。
- Warp 线程的并发访问将合并为一个或多个内存事务（Transaction）。
- 事务的数量等于为所有线程提供服务所需的 Cache 行数。

### 1.2 缓存机制 (Caching)
**L1 和 L2 Cache 对齐方式：**
- **L1 Cache**：128字节对齐。读取 128B 的倍数。
- **L2 Cache**：32字节对齐。读取 32B 的倍数。

**硬件架构差异：**
- **Fermi 架构**：允许全局内存 -> L1 缓存。
- **现代 GPU (>3.x, 除 3.5/3.7/5.2 外)**：
    - L1 保留用于 Local memory（局部内存）。
    - 全局内存走 **Global Memory -> L2 caching** 路径。
    - L1 缓存也可以进行 32 字节对齐访问。
    - **单位定义**：
        - 1 个扇区 (Sector) = 32 字节。
        - 1 个缓存行 (Cache-line) = 4 个扇区 = 128 字节（用于 L1、L2）。

### 1.3 合并场景分析 (Coalescence Scenarios)

| 场景描述 | 访问模式 | 总线利用率 (L1) | 说明 |
| :--- | :--- | :--- | :--- |
| **顺序对齐访问** | 32个线程请求32个对齐的4字节字（连续） | **100%** | Warp需要128字节，地址落在1个L1缓存行内。 |
| **乱序对齐访问** | 32个线程请求数据在1个缓存行内但未按序索引 | **100%** | 只要地址在同一个L1缓存行内，效率依然很高。 |
| **跨越缓存行** | 32个线程请求连续数据，但未对齐（跨2个缓存行） | **50%** | Warp需要128字节，但触发了2个缓存行传输（256字节）。 |
| **稀疏访问 (Stride 1)** | 所有32个线程请求同一个地址（4字节） | **3.125%** | Warp仅需4字节，但传输了128字节。 |
| **分散访问 (Random)** | 32个线程请求分散的地址，分布在 N 个缓存行 | **128 / (N * 128)** | 最坏情况。 |

**L2 缓存视角下的利用率：**
- 对于请求单个地址的情况：Warp需要4字节，L2传输32字节（1个扇区），利用率 **12.5%**。
- 对于分散访问（N个扇区）：利用率为 **128 / (N * 32)**。
- **跨越缓存行案例**：若数据位于 5 个 L2 扇区内，传输 160 字节，利用率为 **80%**。

---

## 2. 共享内存 (Shared Memory)

### 2.1 基础特性
- 充当用户可控制的 Cache（一级缓存）。
- 使用 `__shared__` 限定符声明。
- **作用域**：可被同一 Block 中的所有线程访问。
- **生命周期**：与 Block 的生命周期相同。
- **分配方式**：
    - 静态分配：`__shared__ float myVariable[32];`
    - 动态分配（内核启动时指定）：`extern __shared__ float myVar[];`

### 2.2 主要用途
- Block 内线程间通信。
- 缓存数据以减少冗余的全局内存访问。
- 改善全局内存的访问模式（如合并访问）。

### 2.3 存储结构
- 分为 **32 个 32位 Bank**。
- 不同 Bank 可同时被访问。
- 对同一 Bank 的不同地址请求会被**序列化**（Bank Conflict）。

---

## 3. 矩阵转置案例分析 (Matrix Transpose)

### 3.1 问题背景
矩阵转置本质上是并行的，每个元素独立。
- 输入：Matrix $A$
- 输出：Matrix $A^T$

### 3.2 实现对比

#### CPU 实现
复杂度 $O(n^2)$，速度较慢。
```cpp
for(int i = 0; i < rows; i++)
    for(int j = 0; j < cols; j++)
        transpose[i][j] = matrix[j][i];
```

#### 朴素 GPU 实现 (Naive GPU Transpose)
每个元素启动 1 个线程，直接进行全局到全局的复制。
```cpp
__global__ void matrixTranspose(float *_a, float *_b) {
    int i = blockIdx.x * blockDim.x + threadIdx.x; // col
    int j = blockIdx.y * blockDim.y + threadIdx.y; // row
    
    int index_in = j * sizeX + i; // (i, j) from matrix A
    int index_out = i * sizeY + j; // transposed index
    
    b[index_out] = a[index_in]; 
}
```

#### 性能瓶颈分析
- **读操作 (`_a`)**：聚合的内存访问（Coalesced），性能好。
    - 线程读取行数据，内存地址连续。
- **写操作 (`_b`)**：非聚合的内存访问（Uncoalesced），性能差。
    - 线程写入列数据，内存地址跨度大（Stride = 矩阵宽度）。
    - 导致极低的总线利用率。

---

## 4. 基于共享内存的优化

### 4.1 优化思路
利用共享内存作为缓冲区，将“非聚合写”转换为“聚合写”。
1.  **读**：以合并访问方式从 Global Memory 读取数据到 Shared Memory。
2.  **转置**：在 Shared Memory 内部进行转置。
3.  **写**：以合并访问方式从 Shared Memory 写入 Global Memory。

### 4.2 代码实现
```cpp
__global__ void matrixTransposeShared(const float *_a, float *_b){
    __shared__ float mat[BLOCK_SIZE_Y][BLOCK_SIZE_X];
    
    int bx = blockIdx.x * BLOCK_SIZE_X;
    int by = blockIdx.y * BLOCK_SIZE_Y;
    
    // 输入索引
    int i = bx + threadIdx.x; 
    int j = by + threadIdx.y; 
    
    // 输出索引（转置后的块索引和线程索引）
    int ti = by + threadIdx.x; 
    int tj = bx + threadIdx.y; 
    
    // 1. 读取到共享内存 (合并读取)
    if(i < sizeX && j < sizeY)
        mat[threadIdx.y][threadIdx.x] = a[j * sizeX + i];
        
    __syncthreads(); // 等待所有数据拷贝完成
    
    // 2. 从共享内存写回全局内存 (合并写入)
    // 注意：这里从 shared memory 读取时进行了转置
    if(tj < sizeY && ti < sizeX)
        b[tj * sizeY + ti] = mat[threadIdx.x][threadIdx.y];
}
```

---

## 5. Bank 冲突 (Bank Conflicts)

### 5.1 基本概念
- 共享内存被划分为 32 个 Bank。
- 连续的 32-bit 字被映射到连续的 Bank 中（$Address \% 32$）。
- **无冲突**：Warp 中的线程访问不同的 Bank。
- **冲突 (Conflict)**：Warp 中多个线程访问同一个 Bank 的不同地址。会导致请求被序列化，降低并行度。
- **广播 (Broadcast)**：Warp 中多个线程访问同一个 Bank 的**相同**地址。不会冲突，数据被广播。

### 5.2 访问模式示例
- **步长为 1 (Stride 1)**：`tid` 访问 `Bank[tid]` -> 无冲突。
- **步长为 2 (Stride 2)**：`tid` 访问 `Bank[tid * 2]` -> 2路冲突 (2-way conflict)。
- **步长为 32 (Stride 32)**：所有线程访问 Bank 0 -> 32路冲突 (32-way conflict)，最差情况。

### 5.3 转置中的 Bank 冲突
在上述共享内存转置代码中：
- **写入共享内存时**：`mat[threadIdx.y][threadIdx.x]`。
    - 按行写入，无冲突。
- **从共享内存读取时**：`mat[threadIdx.x][threadIdx.y]`。
    - 线程读取列数据。
    - 当 `BLOCK_SIZE_X = 32` 时，同一列的元素（`mat[0][0], mat[1][0]...`）全都位于 **Bank 0**。
    - 导致 **32路 Bank 冲突**。

### 5.4 解决方案：Padding (填充)
通过在声明共享内存时增加一列空元素，改变映射关系。

**修改前：**
- `__shared__ float smem[32][32];`
- 索引映射：`Index = y * 32 + x` -> `Bank = (y * 32 + x) % 32 = x`。
- 对于同一列（x固定，y变化），Bank 始终为 x，导致冲突。

**修改后：**
- `__shared__ float smem[32][33];`
- 索引映射：`Index = y * 33 + x` -> `Bank = (y * 33 + x) % 32 = (y + x) % 32`。
- 对于同一列（x固定，y变化），Bank 随 y 变化，不再冲突。

**无冲突代码片段：**
```cpp
// 仅修改声明部分
__shared__ float mat[BLOCK_SIZE_Y][BLOCK_SIZE_X + 1];
// 其余逻辑保持不变
```

---

## 6. 循环展开 (Loop Unrolling)

### 6.1 优化原理
- **增加 ILP (指令级并行)**：让每个线程处理更多元素，使线程更加饱和。
- **减少开销**：减少索引计算和循环控制指令的占比。
- **Warp 调度**：内核可以同时执行 2 条独立的指令。

### 6.2 实现策略
- 保持块（Block）数量和共享内存大小不变。
- 减少每个块中的线程数（例如按因子 `SIDE` 减少）。
- 每个线程负责复制/处理多个元素（使用循环）。
- 使用 `#pragma unroll` 指示编译器展开循环。

### 6.3 代码示例
```cpp
template<int TILE, int SIDE> // 例如 TILE = 32, SIDE = 8
__global__ void matrixTransposeUnrolled(const float* a, float* b) {
    // 分配带 Padding 的共享内存
    __shared__ float mat[TILE][TILE + 1];

    // 计算输入索引
    int x = blockIdx.x * TILE + threadIdx.x;
    int y = blockIdx.y * TILE + threadIdx.y;

    // 1. 读取到共享内存 (每个线程处理多行)
    #pragma unroll
    for (int k = 0; k < TILE; k += SIDE) {
        if (x < sizeX && y + k < sizeY)
            mat[threadIdx.y + k][threadIdx.x] = a[((y + k) * sizeX) + x];
    }
    
    __syncthreads();

    // 计算输出索引
    x = blockIdx.y * TILE + threadIdx.x;
    y = blockIdx.x * TILE + threadIdx.y;

    // 2. 写回全局内存
    #pragma unroll
    for (int k = 0; k < TILE; k += SIDE) {
        if (x < sizeY && y + k < sizeX)
            b[(y + k) * sizeY + x] = mat[threadIdx.x][threadIdx.y + k];
    }
}
```
*注：此配置下，Threads/Block 减少为 `TILE * SIDE` (需调整 block 维度)，原课件示意为每个线程处理多行数据。*

---

## 7. 性能对比 (Performance Results)

### 测试案例：4k x 4k 矩阵转置

#### 平台 1: GTX 1650 Laptop (带宽 128 GB/s)
| 实现版本 | 时间 (ms) | 带宽 (GB/s) | 相对 CPU 加速比 | 相对上一步提升 |
| :--- | :--- | :--- | :--- | :--- |
| **CPU (i9 9750H)** | 104.1 | 1.29 | - | - |
| **Naive GPU** | 2.7 | 48.85 | 38.55x | - |
| **Coalesced Memory (共享内存)** | 2.0 | 65.89 | 52.05x | 1.35x |
| **No Bank Conflicts (Padding)** | 1.2 | 109.9 | 86.75x | 1.66x |
| **Loop Unrolling** | 1.2 | 108.9 | 86.75x | 1.0x (瓶颈在带宽) |

#### 平台 2: NVIDIA A100 (带宽 1.6 TB/s)
| 实现版本 | 时间 (ms) | 带宽 (GB/s) | 相对 CPU 加速比 | 相对上一步提升 |
| :--- | :--- | :--- | :--- | :--- |
| **CPU (AMD 1950X)** | 47.0 | 5.684 | - | - |
| **Naive GPU** | 1.06 | 293.7 | 44x | - |
| **Coalesced Memory** | 0.51 | 606.7 | 92x | 2.07x |
| **No Bank Conflicts** | 0.30 | 1034 | 157x | 1.70x |
| **Loop Unrolling** | 0.23 | 1327 | 204x | 1.30x |

**结论**：
- **内存合并**是提升最明显的优化。
- **消除 Bank 冲突**在共享内存密集型操作中至关重要。
- **循环展开**在高端 GPU (如 A100) 上能进一步挖掘性能，但在带宽受限的 GPU (如 1650) 上可能受限于物理带宽上限。