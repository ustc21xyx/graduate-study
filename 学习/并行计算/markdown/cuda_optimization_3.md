# CUDA程序设计：CUDA性能优化（三）—— 归约算法 (Reduction)

**课程信息**
*   **课程**：并行程序设计 (COMP6201P.01)
*   **讲师**：陈俊仕
*   **时间**：2025 Fall
*   **单位**：中国科学技术大学 计算机科学与技术学院

---

## 1. 归约 (Reduction) 概述

### 1.1 定义
*   **Reduce**：对一个元素集合应用归约操作以得到结果的算法。
*   **示例**：
    *   `SUM(10, 13, 9, 14) = 10+13+9+14 = 46`
    *   `MAX(10, 13, 9, 14) = 14`

### 1.2 串行归约 vs 并行归约
| 特性 | 串行 Reduce (CPU) | 并行 Reduce (GPU) |
| :--- | :--- | :--- |
| **执行方式** | 遍历所有元素，每次迭代依赖前一次 | 树形结构归约 |
| **步数** | $N - 1$ | $\log_2 N$ |
| **复杂度** | $O(N)$ | $O(\log_2 N)$ |
| **适用性** | 小规模数据 | 大规模数组，通过多 Block 保持 SM 忙碌 |

### 1.3 GPU 并行归约的特点
*   **计算密度**：非计算密集型，每个线程仅需 1 个 Flop (1 个 Add)。
*   **瓶颈**：完全受内存带宽限制 (Memory Bandwidth Bound)。
*   **实现策略**：
    *   每个 Block 计算数组的一部分。
    *   **全局同步问题**：跨所有核心同步开销太大，不可行。
    *   **解决方案**：递归调用 Kernel。
        *   Level 0: 8 Blocks -> 输出部分结果
        *   Level 1: 1 Block -> 处理上一层的输出
    *   **Host 端流程**：单内核调用 (每个 Block 做 Reduce) -> CPU 做二次 Reduce (或再次 GPU 调用)。

---

## 2. 归约 Kernel 的基本结构
Kernel 通常分为 4 个部分：
1.  声明动态共享内存并计算索引。
2.  **将输入加载到共享内存中** (优化重点)。
3.  **在共享内存中进行 Reduce** (优化重点)。
4.  将每个块的结果复制到全局内存中。

---

## 3. 优化阶段详解

### Stage 0: 交错寻址 (Interleaved Addressing) - 基准版本

*   **实现逻辑**：
    *   步长 (stride) 每次翻倍 ($1, 2, 4, ...$)。
    *   使用取模运算符 `%` 判断线程是否活跃。
*   **代码核心 (Part 3)**：
    ```cpp
    // Reduce within block
    for(int c = 1; c < blockDim.x; c *= 2) {
        if (threadIdx.x % (2 * c) == 0) // 仅偶数倍索引工作
            smem[threadIdx.x] += smem[threadIdx.x + c];
        __syncthreads();
    }
    ```
*   **性能问题**：
    *   **交叉寻址**：内存访问不连续。
    *   **Warp 分歧 (Divergence)**：同一个 Warp 内有的线程执行，有的不执行。
    *   **大量指令**：取模运算开销大。

### Stage 1: 移除取模运算 (Remove Modulo)

*   **改进**：
    *   修改循环结构，移除 `%` 运算。
    *   通过索引映射让线程处理特定位置：`index = 2 * c * threadIdx.x`。
*   **代码核心 (Part 3)**：
    ```cpp
    for(int c = 1; c < blockDim.x; c *= 2) {
        int index = 2 * c * threadIdx.x;
        if (index < blockDim.x) // 移除了取模
            smem[index] += smem[index + c];
        __syncthreads();
    }
    ```
*   **结果**：
    *   减少了 Warp 分歧（早期迭代中 Warp 内线程行为更一致）。
    *   **新问题**：引入了 **存储体冲突 (Bank Conflicts)**。由于 stride 是 2 的幂次，多线程访问 Shared Memory 容易冲突。

### Stage 2: 顺序寻址 (Sequential Addressing) & 解决存储体冲突

*   **改进**：
    *   更改循环逻辑，使偏移量为剩余大小的一半。
    *   步长从 `blockDim.x / 2` 开始，每次减半。
    *   内存访问变为连续的 (Sequential)。
*   **代码核心 (Part 3)**：
    ```cpp
    // c 从 blockDim.x / 2 开始; c > 0; c 右移 1 位 (等同于除以 2)
    for(int c = blockDim.x / 2; c > 0; c >>= 1) {
        if (threadIdx.x < c)
            smem[threadIdx.x] += smem[threadIdx.x + c];
        __syncthreads();
    }
    ```
*   **优势**：
    *   解决了 Bank Conflicts。
    *   消除了初始阶段的 Warp 分歧（直到最后几个 Warp）。
*   **遗留问题**：
    *   随着迭代进行，活跃线程数减半：1/2 -> 1/4 -> 1/8...
    *   存在大量 **Warp 浪费 (Warp Wastage)**。

### Stage 3: 减少 Warp 浪费 (Reducing Warp Wastage) - 加载时相加

*   **思路**：
    *   每个 Block 仅启动一半的线程（消除最大浪费）。
    *   每个线程在从 Global Memory 加载到 Shared Memory 时，处理多个元素（增加工作量）。
    *   **Add on load**：加载数据的同时进行第一次加法。
*   **实现**：
    *   使用 `stage3_TILE` (最好是 2 的幂) 定义每个线程处理的元素个数。
    *   在 Part 2 (加载阶段) 进行循环展开。
*   **代码核心 (Part 2)**：
    ```cpp
    // Part 2 (Stage 3)
    if(idx < n) {
        smem[threadIdx.x] = 0; // 初始化
        for(int c = 0; c < stage3_TILE; c++) {
            // 拷贝并累加
            if(idx + c * blockDim.x < n)
                smem[threadIdx.x] += d_idata[idx + c * blockDim.x];
        }
    }
    ```
*   **优势**：
    *   不增加 Global Memory 使用量。
    *   减少所需的 Shared Memory 量。
    *   提高指令级并行度，掩盖延迟。

### Stage 4: 最后一个 Warp 展开 (Last Warp Unroll)

*   **观察**：
    *   当活跃线程数 `c <= 32` 时，只剩下一个 Warp 在工作。
    *   Warp 内指令执行是同步的 (SIMD)，不需要 `__syncthreads()`。
    *   该阶段是 Warp 分歧发生的地方。
*   **改进**：
    *   将循环拆分为两部分：`c > 32` 和 `c <= 32`。
    *   对最后 32 个线程的操作进行完全展开 (Unroll)，移除循环控制指令。
    *   引入 `volatile` 关键字声明共享内存，防止编译器优化（重排或缓存），确保数据可见性。
*   **设备函数 `warpReduce`**：
    ```cpp
    __device__ void warpReduce(volatile float* smem, int tid) {
        smem[tid] += smem[tid + 32];
        smem[tid] += smem[tid + 16];
        smem[tid] += smem[tid + 8 ];
        smem[tid] += smem[tid + 4 ];
        smem[tid] += smem[tid + 2 ];
        smem[tid] += smem[tid + 1 ];
    }
    ```
*   **调用逻辑 (Part 3)**：
    ```cpp
    // 常规循环直到 32
    for(int c = blockDim.x / 2; c > 32; c >>= 1) {
        if (threadIdx.x < c)
            smem[threadIdx.x] += smem[threadIdx.x + c];
        __syncthreads();
    }
    // 最后一个 Warp 处理
    if (threadIdx.x < 32)
        warpReduce(smem, threadIdx.x);
    ```
*   **Cost/Save**：无额外消耗，节省了其他空闲 Warp 的无用工作（提前退出）。

### Stage 5: 完全展开 (Complete Unroll)

*   **思路**：
    *   如果在编译时知道 `blockSize`，可以完全展开所有循环，消除几乎所有分支和循环开销。
    *   GPU Block 大小通常限制为 512 或 1024，且为 2 的幂。
*   **解决方案**：使用 C++ 模板参数。
*   **代码核心**：
    ```cpp
    template <unsigned int blockSize>
    __global__ void reduce5(...) {
        // ... (加载部分) ...
        
        // 编译时已知 blockSize，只有符合条件的代码块会被编译进去
        if(blockSize >= 1024) {
            if(threadIdx.x < 512) { smem[tid] += smem[tid + 512]; } __syncthreads();
        }
        if(blockSize >= 512) {
            if(threadIdx.x < 256) { smem[tid] += smem[tid + 256]; } __syncthreads();
        }
        // ... 继续向下直到 warpReduce ...
        if(threadIdx.x < 32) warpReduce(smem, tid);
    }
    ```
*   **调用方式**：
    ```cpp
    reduce_stage5<blockSize><<<...>>>(...);
    ```
*   **优势**：所有红色标记的 `if` 条件在编译时评估，生成无分支的高效机器码。

---

## 4. 性能对比 (Performance)

针对 128M 元素的数据集：

| 阶段 (Stage) | 描述 | GTX 1080 Ti 带宽 (GB/s) | 相较 CPU 加速比 |
| :--- | :--- | :--- | :--- |
| **CPU (Baseline)** | AMD 1950X | 4.831 | 1.0 |
| **Stage 0** | 交错寻址 | 39.99 | 8.3 |
| **Stage 1** | 移除取模 | 69.09 | 14.3 |
| **Stage 2** | 顺序寻址 | 95.2 | 19.7 |
| **Stage 3** | 加载时相加 (2 elements/Th) | 155.9 | 32.3 |
| **Stage 4** | Warp 展开 | 264.2 | 54.7 |
| **Stage 5** | 完全展开 | **269.5** | **55.8** |

*(注：时间越低越好，带宽越高越好)*

---

## 5. 其他 C++ 优化技巧

### 5.1 指针与 Const
理解不同声明的区别：
*   `const float* x;` : 指向常量的指针 (Pointer to const float) - 内容不可改。
*   `float* const x;` : 常量指针 (Const pointer to float) - 指针地址不可改。
*   `const float* const x;` : 指向常量的常量指针 - 两者都不可改。

### 5.2 `__restrict__` 关键字
*   **作用**：向编译器保证该指针标记的内存区域是独占的，不会与其他指针重叠 (No pointer aliasing)。
*   **效果**：`a` 和 `b` 指向独立内存。
*   **优化**：允许编译器进行更激进的优化，删除相关的重叠检查。

---

## 6. 总结 (Conclusion)

### 核心知识点
*   **Warp 行为**：
    *   Block 线程数应为 Warp (32) 的倍数。
    *   尽量让 Warp 内线程锁定步调执行 (Lock-step)。
    *   处理 Warp 分歧 (Divergence)。
*   **性能特征识别**：
    *   内存合并 (Memory Coalescing)。
    *   存储体冲突 (Bank Conflicts)。
    *   延迟隐藏 (Latency Hiding)。
*   **优化方法论**：
    *   使用峰值指标 (GFLOP, Bandwidth) 指导优化。
    *   识别瓶颈 (内存 vs 计算 vs 指令)。
    *   算法优化 -> 循环展开 -> 模板元编程。

### 推荐阅读
*   CUDA Programming Guide
*   CUDA Best Practices Guide