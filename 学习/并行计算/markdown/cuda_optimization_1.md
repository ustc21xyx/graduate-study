# CUDA程序设计：CUDA性能优化（一）

## 核心公式
**有效的数据并行方法 + 针对GPU架构的特殊优化 = 最优性能**

## 目录
1.  **最大化利用率**
    *   并行归约示例（Parallel Reduction）
    *   Warp 分割
2.  **最大化内存吞吐量**
    *   访存合并（Memory Coalescing）
    *   Bank 冲突
    *   SM 资源动态划分
3.  **最大化指令吞吐量**
    *   数据预取
    *   指令混合
    *   循环展开
    *   线程粒度

---

## 1. 最大化利用率

### 1.1 并行归约（Parallel Reduction）

**概念**：对数据进行求和等归约操作。
**基本思路**：树状归约结构。
*   例如：`0+1`, `2+3`, `4+5`, `6+7` -> `(0+1)+(2+3)`, `(4+5)+(6+7)` -> 最终结果。

#### 初始实现（存在分支发散问题）

**Kernel 代码片段 (Partial Code):**
```c
__shared__ float partialSum[];
// ... 加载数据到共享内存 ...
unsigned int t = threadIdx.x;
for (int stride = 1; stride < blockDim.x; stride *= 2) {
    __syncthreads();
    if (t % (2 * stride) == 0) {
        partialSum[t] += partialSum[t + stride];
    }
}
```

**问题分析**：
*   **第1轮 (stride=1)**: 线程 1, 3, 5, 7 不执行操作。
*   **第2轮 (stride=2)**: 线程 2, 6 也不执行操作。
*   **第3轮 (stride=4)**: 线程 4 也不执行操作。
*   **一般而言**：每次计算所需的线程数量都会减半。
*   **主要问题**：随着步幅（stride）增加，越来越多的线程处于空闲状态，导致 Warp 内部分支发散。

#### 改进实现（连续寻址）

**改进思路**：修改索引方式（Mirror indexing），使活跃线程保持连续。

**Kernel 代码片段 (Partial Code):**
```c
__shared__ float partialSum[];
// ... 加载数据到共享内存 ...
unsigned int t = threadIdx.x;
// 步幅从 blockDim.x / 2 开始递减
for (int stride = blockDim.x / 2; stride > 0; stride /= 2) {
    __syncthreads();
    if (t < stride) {
        partialSum[t] += partialSum[t + stride];
    }
}
```

**改进效果**：
*   **第1轮**: 线程 4, 5, 6, 7 不执行操作。此时只需要 n/2 个线程，可以仅启动一半的线程/块。
*   **第2轮**: 线程 2, 3 不执行操作。
*   **第3轮**: 线程 1 不执行操作。
*   **对比**：
    *   旧方案 (`t % (2*stride) == 0`)：活跃线程分散。
    *   新方案 (`t < stride`)：活跃线程在索引上是连续的。

### 1.2 Warp 分割

#### Warp 基础回顾
*   **定义**：Block 被划分为以 32 为单位的线程组，称为 Warp（线程束）。
*   **调度**：Warp 是最基本的调度单元。
*   **执行模式**：SIMT（单指令多线程），Warp 一直执行相同的指令。
*   **分支发散 (Divergent Branch)**：每个线程只能执行自己的代码路径。如果 Warp 内线程进入不同的分支，会导致串行执行，未执行该路径的线程需等待。

#### Warp 分割规则
*   **一维 Block**：
    *   `threadIdx.x`: 0 ~ 1023
    *   第 n 个 Warp 的起始线程 ID: `32n`
    *   第 n 个 Warp 的结束线程 ID: `32(n + 1) - 1`
    *   若块大小不是 32 的倍数，最后一个 Warp 会被填充。
*   **二维 Block**：
    *   优先增长 `threadIdx.x`。
    *   从 `threadIdx.y == 0` 行开始。
    *   线性化顺序 (Linearized order)。
*   **三维 Block**：
    *   从 `threadIdx.z == 0` 开始。
    *   分割为二维 Block 处理。

#### Warp 内的分支发散检测
1.  `if (threadIdx.x > 15) { ... }`: 给定 warpSize=32，存在发散（前半部分 false，后半部分 true）。
2.  `if (threadIdx.x > warpSize - 1) { ... }`: 给定 warpSize > 1，**不存在**发散（整个 Warp 0 都为 false，后续 Warp 可能全为 true）。

#### 并行归约中的 Warp 优化
*   **目标**：好的分割可以让 Warp 尽早完工（Retire），从而释放 SM 时钟周期供其他 Warp 调度。
*   **对比两种归约方式 (假设 warpSize = 2)**：
    *   **旧方式 (stride 1, 2, 4...)**:
        *   1st pass: 4 个 Warp 发生发散。
        *   2nd pass: 2 个 Warp 发生发散，2 个 Warp 还是发散状态（0 warps retired）。
        *   3rd pass: 1 个 Warp 发生发散，仍然效率低。
    *   **新方式 (stride ...4, 2, 1 - 连续线程)**:
        *   1st pass: 2 个 Warp 完成任务 (Retired)，剩余 Warp 0 发散。
        *   2nd pass: 1 个 Warp 完成任务 (Retired)。
        *   **结论**：新方式能让 Warp 尽早退出，提高硬件资源利用率。
    *   *注意*：当剩余元素个数 <= warpSize 时，依然存在发散。

---

## 2. 最大化内存吞吐量

### 2.1 访存合并 (Memory Coalescing)

**背景**：Global memory 的带宽远低于计算能力，需通过从 DRAM 请求大容量、连续的位置来实现峰值带宽。

**策略**：将 Warp 中的连续读取合并为单个读取事务。
1.  以可合并的方式将全局内存读入共享内存。
2.  然后以最大带宽随机访问共享内存（需注意 Bank 冲突）。

**访问模式对比** (假设矩阵在全局内存中按行主序 row-major 存储)：
*   **模式 A (一列接一列)**：
    *   单个线程读取递增的、连续的内存地址。
    *   **并行视角**：相邻线程（如 T0, T1...）访问的地址是不连续的（跨度为宽度）。
    *   **结果**：非合并访问，带宽利用率低。
*   **模式 B (一行接一行)**：
    *   相邻线程读取递增的、连续的内存地址。
    *   **结果**：合并访问 (Coalesced access)，性能最优。

### 2.2 Bank 冲突 (Bank Conflicts)

#### 共享内存架构
*   **Bank (存储体)**：共享内存被分为多个 Banks（Fermi 及更新架构为 32 个）。
*   **带宽**：每个 Bank 每个时钟周期可以服务一个 32 位地址。
*   **映射**：连续的 32-bit 字被分配给连续的 Bank。`Bank = Address % 32`。

#### 冲突定义
*   **Bank 冲突**：多个线程在同一周期访问同一个 Bank 的**不同地址**。
*   **后果**：访问被串行化 (Serialized)，导致性能下降。

#### 访问模式分析
*   **Fast Path (无冲突)**：一个 Warp 内的所有线程访问不同的 Bank。
*   **Fast Path 2 (广播)**：多个线程访问**相同**的地址。数据会被广播给请求的线程。
*   **Slow Path (冲突)**：多个线程访问同一个 Bank 的**不同**地址。

#### 案例分析 (Stride 对冲突的影响)
*   **Stride = 1 (线性地址)**: `Thread 0 -> Bank 0`, `Thread 1 -> Bank 1` ... 无冲突。
*   **随机 1:1 置换**: 无冲突。
*   **Stride = 2**: `Thread 0 -> Bank 0`, `Thread 1 -> Bank 2` ... `Thread 16 -> Bank 0` (与 T0 冲突)。导致 2 路冲突。
*   **Stride = 8**: 导致 8 路冲突。
*   **Stride = 32**: 最坏情况，所有线程访问 Bank 0。

#### 解决冲突技巧：Padding
*   **代码示例**: `__shared__ float shared[256]; float f = shared[index + s * threadIdx.x];`
*   **问题**: 当 `s` (stride) 是偶数甚至 32 的倍数时，容易发生冲突。
*   **解决方法**: 增加 padding，例如声明 `shared[256 + padding]` 或调整索引计算，使得原本映射到同一 Bank 的索引错开。

### 2.3 SM 资源动态划分 (SM Resource Partitioning)

**资源限制** (以 G80/Fermi/Kepler 为例)：
| 资源 | G80 Limits | Fermi Limits | Kepler Limits |
| :--- | :--- | :--- | :--- |
| Thread block slots | 8 | 8 | 16 |
| Thread slots | 768 | 1536 | 2048 |
| Registers | 32KB | 32 KB | 64KB |
| Shared memory | 16KB | 48KB | 48KB |

**权衡 (Trade-off)**：
*   **占用率 (Occupancy)** = 活动 Warp / 最大可能 Warp。
*   **寄存器压力**：更多的寄存器/线程 -> 每个 Block 能跑的线程变少 或 每个 SM 能跑的 Block 变少 -> 降低并行性。
*   **性能悬崖**：资源使用量微小的增加可能导致并行性急剧下降（例如刚好超过寄存器限制导致 Block 数量减半）。
*   **平衡**：程序员需要在占用率和每个线程使用的资源之间取得平衡。
    *   低占用率 = 较少的延迟隐藏能力。
    *   但高占用率并不总是意味着更好的性能（如果资源争用过大）。

**辅助工具**：CUDA 提供了 `cudaOccupancyMaxActiveBlocksPerMultiprocessor` 等函数帮助计算最佳配置。

---

## 3. 最大化指令吞吐量

### 3.1 数据预取 (Data Prefetching)

**原理**：在全局内存读取指令和使用该数据的指令之间插入独立的指令，利用指令级并行隐藏内存延迟。

**示例代码对比**：
*   **无预取**:
    ```c
    float m = Md[i]; // 读取
    float f = a * b + c * d; // 与 m 无关的计算
    float f2 = m * f; // 使用 m (如果读取未完成，流水线停顿)
    ```
*   **预取应用 (分片矩阵乘法)**:
    1.  在处理当前 Tile (Shared Memory) 数据之前，先发起下一个 Tile (Global Memory -> Register) 的加载指令。
    2.  利用计算当前 Tile 的时间掩盖加载下一个 Tile 的延迟。
    3.  代码结构：
        ```c
        // 1. 加载第一个 Tile 到寄存器
        for (...) {
            // 2. 将寄存器数据存入共享内存
            __syncthreads();
            // 3. 预取：加载下一个 Tile 到寄存器 (利用后续计算隐藏延迟)
            // 4. 计算当前 Tile 的点积 (Accumulate dot product)
            __syncthreads();
        }
        ```

### 3.2 循环展开 (Loop Unrolling)

**目的**：
1.  减少循环控制指令的开销（更新计数器、分支跳转）。
2.  增加每次迭代中的指令数量，利于指令调度和混合。

**示例**:
*   **原始循环**: 每次迭代包含 1次乘法、1次加法、更新计数器、分支判断。只有 1/3 是浮点计算。
*   **展开后**:
    ```c
    Pvalue += Ms[ty][0] * Ns[0][tx] +
              Ms[ty][1] * Ns[1][tx] +
              ...
              Ms[ty][15] * Ns[15][tx];
    ```
    *   不再需要循环计数和分支。
    *   如果索引是常量，甚至可以移除地址算术指令。

**实现方式**:
*   手动展开。
*   使用编译器指令：`#pragma unroll BLOCK_SIZE`。

### 3.3 线程粒度 (Thread Granularity)

**问题**：一个线程应该做多少工作？
*   **并行归约**：归约 2 个元素？
*   **矩阵乘法**：计算 Pd 的 1 个元素？

**优化案例 (矩阵乘法)**：
*   让一个线程计算 Pd 的 **2个** 元素（例如同一行的两个相邻元素）。
*   **优点**：
    *   这两个元素需要同一行 Md 的数据。
    *   Md 的数据只需从全局内存加载一次，被两个计算复用。
    *   **将全局内存访问减少 1/4**。
    *   增加了无关指令（Independent instructions）的数量，利于隐藏延迟。
*   **代价**：
    *   新 Kernel 需要使用更多的寄存器和共享内存。

---

## 总结
*   GPU 编程的核心在于优化。
*   **三大支柱**：
    1.  最大化利用率 (Utilization)
    2.  最大化内存吞吐量 (Memory Throughput)
    3.  最大化指令吞吐量 (Instruction Throughput)
*   需要在**每个线程的计算量**和**每个线程使用的资源**之间找到平衡点。