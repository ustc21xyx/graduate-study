# CUDA 程序设计 - 第六章：CUDA 编程（二）

**课程信息**
*   **课程名称：** 并行程序设计 (COMP6201P.01)
*   **讲师：** 陈俊仕
*   **时间：** 2025 Fall
*   **单位：** 中国科学技术大学 计算机科学与技术学院

---

## 1. 线程调度 (Thread Scheduling)

### 1.1 GPU 架构演进与规格
NVIDIA GPU 架构随着时间推移不断演进，SM (Streaming Multiprocessor) 的能力也在变化。

*   **G80 架构 (Tesla):** 首个支持 CUDA 的现代 GPU 芯片。
    *   **规格：** 16 个 SMs，每个 SM 有 8 个 SPs (Streaming Processors)，共 128 SPs。
    *   **SM 承载能力：** 每个 SM 最多 768 个线程。
    *   **调度示例：**
        *   6 个 blocks $\times$ 128 threads
        *   3 个 blocks $\times$ 256 threads
        *   1 个 block $\times$ 512 threads
    *   **并发能力：** 16 SMs $\times$ 768 threads = 12,288 个在飞 (In flight) 线程。

*   **GT200 架构:**
    *   **规格：** 30 个 SMs，每个 SM 有 8 个 SPs，共 240 SPs。
    *   **SM 承载能力：** 每个 SM 最多 1024 个线程或 8 个 blocks。
    *   **调度示例：**
        *   8 个 blocks $\times$ 128 threads
        *   4 个 blocks $\times$ 256 threads
        *   1 个 block $\times$ 1024 threads
    *   **并发能力：** 30 SMs $\times$ 1024 threads = 30,720 个线程；30 SMs $\times$ 8 blocks = 240 blocks。

*   **Fermi 架构 (GF110):**
    *   **规格：** 16 个 SMs，每个 SM 有 32 个 Cores。
    *   **SM 承载能力：** 48 个 warps 或 1536 个线程。
    *   **并发能力：** 24,576 个线程。
    *   **架构特点：**
        *   **Giga Thread Engine:** 管理所有工作。
        *   **GPC (Graphics Processing Cluster):** 包含多个 SM 和一个 Raster Engine（栅格引擎）。
        *   **Raster Engine:** 负责将 3D 几何图元转换为 2D 像素，卸载 SM 负担。

*   **Kepler 架构 (GK110, 如 GTX780Ti):**
    *   **SMX (Next Gen SM):**
        *   192 个单精度 CUDA cores
        *   64 个双精度单元
        *   32 个特殊函数单元 (SFU)
        *   32 个加载/存储单元 (LD/ST)

### 1.2 调度机制与计算

**Chip 级别与 SM 级别调度示例 (基于 G80):**
假设启动一个 kernel，包含 100 个 blocks，每个 block 64 个线程。
*   **硬件限制：** Max 512 threads/block, Max 768 threads/SM。
*   **Chip 级调度：**
    *   每个 SM 最多可调度 Block 数 = $768 / 64 = 12$ blocks。
*   **SM 级调度：**
    *   12 blocks = 768 threads = 24 warps。
    *   Warp 调度程序启动：8 threads -> 8 threads -> 8 threads -> 8 threads (循环执行)。

### 1.3 线程束 (Warps)

*   **定义：**
    *   硬件上连续的 32 个“通道 (lanes)”组成的组。
    *   每个 block 包含若干个 warps。
    *   Warp 不会跨 block 重叠。
*   **调度与执行单元：**
    *   GPU 调度的基本单位是 **Warp** 而非单个 thread。
    *   **SIMT (单指令多线程):** 同一 warp 内的所有线程在此时钟周期执行相同的指令。
    *   **零开销上下文切换：** 所有资源驻留在 SM 上，直到执行完成。
*   **Block 大小建议：** 保持线程数为 32 的倍数，否则 block 最后一个 warp 会有浪费。

**Warp 执行细节 (Latency Hiding):**
*   **硬件视角：** 即使 warp 有 32 个线程，如果 SM 只有 8 个 SP (如 G80)，则无法同时执行。
    *   需要 4 个周期 (cycles) 来发射/执行一个 warp 的指令 (8 threads $\times$ 4 cycles)。
*   **延迟隐藏 (Latency Hiding):** 利用足够的 warps 使 GPU 在等待内存读取或长指令时保持忙碌。
    *   **计算示例：**
        *   Kernel 特性：1 次全局内存读取 (200 cycles)，4 个独立的乘/加操作 (每 warp 耗时 16 cycles)。
        *   需要掩盖 200 cycles。
        *   所需额外 warps = $\lceil 199 / 16 \rceil = \lceil 12.43 \rceil = 13$ 个 warps。

**分支发散 (Divergence):**
*   如果 warp 内的线程进入不同的分支 (如 `if-else`)：
    *   硬件会序列化执行 (Serialize)。
    *   先执行 `if` 分支 (不满足条件的线程被禁用/masked)。
    *   再执行 `else` 分支。
    *   最后重新汇聚 (Reconverge)。
    *   这会显著降低性能。

---

## 2. 线程同步 (Thread Synchronization)

### 2.1 机制
*   **指令：** `__syncthreads()`
*   **作用域：** 同一个 block 内的线程。
*   **行为：** 线程调用此函数时会等待，直到该 block 中所有线程都到达该点，然后才继续执行。
*   **用途：** 协调内存访问（如共享内存读写），防止数据竞争。

### 2.2 执行流程可视化
假设 Block 内有 Warp 0 和 Warp 1，Warp Size = 2 (简化模型)。
1.  **Time 0-1:** Warp 0 执行并到达 `__syncthreads()`。
2.  **Time 1:** Warp 0 在屏障处阻塞 (Stall)，等待 Warp 1。
3.  **Time 2-3:** Warp 1 执行并到达 `__syncthreads()`。
4.  **Time 3:** 所有线程到达屏障。
5.  **Time 4-5:** 所有线程继续执行后续指令。

### 2.3 重要原则
1.  **相似的执行时间：** 线程间执行时间应相似，长耗时的线程会导致其他线程长时间 Stall，降低效率。
2.  **仅块内同步：**
    *   保证 block 内线程驻留在同一 SM 上。
    *   CUDA 模型中，跨 block 的执行是无序的，无法直接同步。
3.  **避免在分支中使用：**
    *   **死锁风险：** 如果 `__syncthreads()` 位于 `if` 分支中，且不是所有线程都满足该条件，未进入分支的线程将永远不会到达屏障，导致整个 block 挂起 (Hang)。
    *   **例外：** 只有当算法能保证 block 内所有**活动**线程都会命中同一个 `__syncthreads()` 时才可使用。

---

## 3. CUDA 内存模型 (Memory Model)

### 3.1 内存类型概览

| 内存类型 | 存储位置 | 作用域 | 生命周期 | 访问权限 | 特点 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **寄存器 (Registers)** | 片上 (On-chip) | Thread | Kernel | R/W | 最快，私有，数量有限 |
| **局部内存 (Local)** | DRAM (Global) | Thread | Kernel | R/W | 溢出存储，慢 (但在 L2 缓存) |
| **共享内存 (Shared)** | 片上 (On-chip) | Block | Kernel | R/W | 块内共享，极快，需同步 |
| **全局内存 (Global)** | DRAM | Grid | Application | R/W | 容量大，慢，所有线程可见 |
| **常量内存 (Constant)** | DRAM | Grid | Application | R (Device) | 有缓存，广播机制 |

### 3.2 详细说明

1.  **寄存器 (Registers):**
    *   每个 SM 有物理限制 (如 G80 为 8K/SM)。
    *   **占用计算：** 8K / 768 threads $\approx$ 10 registers/thread。
    *   **影响：** 如果每个线程使用的寄存器过多，会减少 SM 上能同时运行的 block/warp 数量 (Occupancy 下降)。
    *   内置变量 (`threadIdx`, `blockIdx` 等) 存储在特殊寄存器中。

2.  **局部内存 (Local Memory):**
    *   用于存放寄存器溢出 (Spill) 的数据或无法确定索引的数组。
    *   物理上存储在 Global Memory，速度慢 (但在 Kepler 及以后有 L2 缓存)。
    *   **代价：** 增加内存流量，增加指令数。

3.  **共享内存 (Shared Memory):**
    *   **用途：** 块内通信，作为用户可控的高速缓存 (User-managed cache)。
    *   **G80 限制：** 16 KB/SM。
    *   **计算示例：** 16 KB / 8 blocks = 2 KB/block。如果每个 block 需要 5KB，则 SM 只能承载更少的 blocks。
    *   **Bank Conflict:** 分为 32 个 bank，如果 warp 内多个线程访问同一 bank 的不同地址，访问会串行化。

4.  **全局内存 (Global Memory):**
    *   **特性：** 长延迟 (数百 cycles)，高带宽但比片上慢。
    *   **带宽示例：** G80 (86.4 GB/s) vs RTX 4090 (1008 GB/s)。
    *   **访问模式：** 随机访问会导致性能严重下降 (需要合并访问 Coalescing)。

5.  **常量内存 (Constant Memory):**
    *   **容量：** 64 KB。
    *   **特性：** 当所有线程读取同一地址时，触发广播机制 (极快)。
    *   **Host 操作：**
        *   `cudaMemcpyToSymbol()`
        *   `cudaGetSymbolAddress()`
        *   声明：`__constant__ float constData[256];`

### 3.3 变量声明对照表

| 变量声明 | 存储器 | 作用域 | 生命周期 |
| :--- | :--- | :--- | :--- |
| 非数组自动变量 | Register | Thread | Kernel |
| 自动数组变量 | Local | Thread | Kernel |
| `__shared__ int var;` | Shared | Block | Kernel |
| `__device__ int var;` | Global | Grid | Application |
| `__constant__ int var;` | Constant | Grid | Application |

---

## 4. 更快的内存传输：锁页内存 (Pinned Memory)

### 4.1 问题背景
*   主机 (Host) 到设备 (Device) 的传输受 PCIe 总线限制 (如 PCIe 3.0 x16 $\approx$ 16 GB/s)。
*   实际带宽通常远低于理论值 (约 4-6 GB/s)，远慢于 GPU 显存带宽。
*   默认 `malloc` 分配的是**可分页 (Pageable)** 内存。
    *   GPU 无法直接访问主机可分页内存 (因为 OS 可能移动物理页)。
    *   驱动程序需要先将数据复制到内部临时缓冲区 (Pinned)，导致额外开销。

### 4.2 解决方案
*   **锁页内存 (Pinned/Page-locked Memory):** 操作系统保证内存页不被换出，物理地址固定。
*   GPU 可通过 DMA 直接访问锁页内存，减少一次 CPU 复制，提高 PCIe 利用率。
*   **API:**
    *   分配：`cudaMallocHost((void**)&ptr, bytes)`
    *   释放：`cudaFreeHost(ptr)`
*   **性能对比：** 锁页内存传输带宽 (e.g., 12 GB/s) 显著高于可分页内存 (e.g., 4-6 GB/s)。

---

## 5. 案例研究：矩阵乘法优化 (Matrix Multiplication)

### 5.1 朴素实现 (Naive Implementation)
*   **Kernel 逻辑：** 每个线程计算结果矩阵 $P$ 的一个元素 $P_{row, col}$。
    *   线程读取 $M$ 的一行和 $N$ 的一列。
    *   `P[row][col] = sum(M[row][k] * N[k][col])`
*   **问题：**
    1.  **全局内存访问过多：** 对于 $1000 \times 1000$ 的矩阵，每个元素需要读取 2000 次全局内存。总读取量是 $M$ 和 $N$ 元素总数的 1000 倍。
    2.  **带宽受限：** 算术强度低，性能受限于 Global Memory 带宽。
    3.  **块大小限制：** 受限于 MAX_THREADS_PER_BLOCK。

### 5.2 瓦片化/分块优化 (Tiled Matrix Multiplication)
*   **核心思想：** 利用 **Shared Memory** 减少全局内存访问。
*   **方法：**
    *   将矩阵划分为小块 (Tiles)，尺寸为 `TILE_WIDTH`。
    *   每个 Block 负责计算 $P$ 的一个子矩阵 (Tile)。
    *   每个 Thread 负责加载 $M$ 和 $N$ 的一个元素到 Shared Memory，然后参与计算。

### 5.3 算法步骤 (Kernel 内部循环)
1.  **分配 Shared Memory:** `__shared__ float sM[][]`, `__shared__ float sN[][]`。
2.  **分阶段 (Phase) 执行：** 循环变量 `m` 遍历 tiles。
    *   **加载数据：** 每个线程从 Global Memory 读取 $M$ 和 $N$ 的对应元素，存入 Shared Memory `sM` 和 `sN`。
        *   索引映射：`sM[ty][tx] = devM[...]`
    *   **同步：** `__syncthreads()`。保证 Tile 内所有数据加载完毕。
    *   **计算：** 在 Shared Memory 上进行点积累加。
        *   `for (int k=0; k<TILE_WIDTH; ++k) pValue += sM[ty][k] * sN[k][tx];`
    *   **同步：** `__syncthreads()`。保证所有线程完成计算，防止下一轮加载覆盖当前数据。
3.  **写回：** 将累加结果 `pValue` 写入 Global Memory `devP`。

### 5.4 性能与参数选择
*   **减少访问：** 全局内存访问减少了 `TILE_WIDTH` 倍 (例如 16x16 tile，减少 16 倍)。
*   **TILE_WIDTH 选择限制：**
    *   **Shared Memory 大小：** 每个 Block 需要 $2 \times \text{TILE\_WIDTH}^2 \times 4$ bytes。
        *   G80 (16KB/SM): 若 TILE_WIDTH=16 (2KB)，则限制较小；若太大则无法运行。
    *   **线程数限制：** $\text{TILE\_WIDTH}^2 \le$ Max Threads per Block (512 or 1024)。
*   **G80 示例：**
    *   TILE_WIDTH = 16 (256 线程/block)。
    *   占用极少 Global Memory 带宽，性能不再受带宽限制。

---

## 6. 总结

### 6.1 CUDA 层次结构
*   **硬件层：** GPU -> GPC -> SM -> SP (CUDA Core)。
*   **线程层：** Grid -> Block -> Warp -> Thread。
*   **内存层：** Global -> L2 -> L1/Shared -> Registers。

### 6.2 核心要点
*   理解 Warp 调度和 SIMT 及其对分支的影响。
*   使用 `__syncthreads()` 保证块内同步和数据一致性。
*   优先使用寄存器和 Shared Memory 以减少 Global Memory 访问。
*   使用锁页内存 (Pinned Memory) 优化主机-设备传输。
*   通过 Tiling 技术优化矩阵运算等访存密集型算法。