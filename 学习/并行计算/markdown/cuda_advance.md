# CUDA 程序设计
## 第八章：CUDA 高级特性

### 讲师：陈俊仕 (2025 Fall)
**计算机科学与技术学院**

---

# 主题 (Topics)
*   CUDA 统一内存 (CUDA Unified Memory)
*   零拷贝 (Zero Copy)
*   CUDA 流 (CUDA Streams)
*   CUDA 图 (CUDA Graph)
*   原子函数 (Atomic Functions)
*   Warp 函数 (Warp Functions)
*   CUDA 动态并行 (CUDA Dynamic Parallelism)
*   独立线程调度 (Independent Thread Scheduling)
*   协作组 (Cooperative Groups)

---

# 1. CUDA 统一内存 (CUDA Unified Memory)

## 概念
*   消除深度拷贝。
*   本质上是一个内存管理器。
*   允许对主机 (Host) 和设备 (Device) 使用单个指针。

## 使用方法
1.  **分配空间**：使用 `cudaMallocManaged`。
2.  **释放空间**：使用 `cudaFree`。
3.  **全局变量**：使用 `__managed__` 定义。
4.  **同步**：需要增加 `cudaDeviceSynchronize` 进行 CPU-GPU 同步。

### 代码示例：标准流程
```cpp
float *x, *y;
// 分配统一内存 -- CPU 或 GPU 均可访问
cudaMallocManaged(&x, N * sizeof(float));
cudaMallocManaged(&y, N * sizeof(float));

// 在主机上初始化 x 和 y 数组
for (int i = 0; i < N; i++) {
    x[i] = i;
    y[i] = i * i;
}

// 启动 Kernel
kernel<<<numBlocks, blockSize>>>(N, x, y);

// 在访问主机数据前等待 GPU 完成
cudaDeviceSynchronize();

// 在主机上使用 x 和 y
// 释放内存
cudaFree(x); cudaFree(y);
```
*注意：没有了 `cudaMemcpy()`，但需要显式的 CPU-GPU 同步。*

### 其他使用方式
*   **使用 `malloc()`**：在系统支持分配内存的情况下（需 `cudaDeviceSynchronize`）。
*   **使用 stack**：直接在栈上分配变量（需支持系统分配内存）。
*   **使用 `__managed__`**：定义全局变量。

## 硬件架构演变
| 架构 | 特性 |
| :--- | :--- |
| **Kepler / Maxwell** | 没有显著优势。无法同时访问，需要同步调用以确保数据同步。 |
| **Pascal / Volta / Turing 及之后** | 通过硬件加速页错误处理和地址转换 (例如 Page Migration Engine)。<br>地址转换服务 (ATS)：允许 GPU 直接访问 CPU 的页表。<br>允许 CPU/GPU 同时访问内存。<br>允许 GPU “超额”使用内存 (Out-of-core 计算)。 |

## 要点
*   简化 CUDA 代码编写。
*   **同步！！！** 涉及主机端操作时必须同步。
*   适用于 Pascal 和更新的 Linux。
*   适用于多 GPU 环境。
*   原来的内存管理 API 调用仍然可用。
*   如果需要，可以编写自己的内存管理器。

---

# 2. 零拷贝 (Zero Copy)

## 适用场景
*   SoC (Tegra / Jetson)，融合架构 GPUs。
*   CPU 和 GPU 位于同一芯片上，共享单个内存模块。

## 原理
*   将主机内存映射到设备。
*   直接通过 PCIe 访问，无需显式内存传输。
*   无需 `cudaMalloc` 等操作。
*   CUDA kernel 可以直接访问主机内存。

## 性能考量
*   数据通过 PCIe 读取，受 PCIe 带宽限制（最高 16GB/s）。
*   相比之下，全局内存读取限制 > 200GB/s。
*   **结论**：对于大多数桌面应用程序，没有真正的性能优势（除非是 out-of-core 执行的情况）。
*   **SoC 优势**：在 Jetson 等 SoC 上，CPU 和 GPU 具有统一物理内存。如果使用标准 Pipeline（cudaMalloc + cudaMemcpy），会在同一物理内存上创建 2 个副本，产生拷贝开销。Zero Copy 可消除此开销。

## Zero Copy Pipeline 实现

### 步骤 1：设置与分配
```cpp
// 设置标志以启用零拷贝访问
cudaSetDeviceFlags(cudaDeviceMapHost);

float* h_in = NULL;
float* h_out = NULL;

// 使用 CUDA 分配调用分配主机内存
cudaHostAlloc((void **)&h_in, sizeIn, cudaHostAllocMapped);
cudaHostAlloc((void **)&h_out, sizeOut, cudaHostAllocMapped);
```

### 步骤 2：获取指针与执行
```cpp
float *d_out, *d_in;
// 从主机内存获取设备指针。无需分配或 memcpy
cudaHostGetDevicePointer((void **)&d_in, (void *)h_in , 0);
cudaHostGetDevicePointer((void **)&d_out, (void *)h_out, 0);

// 启动 GPU kernel
kernel<<<blocks, threads>>>(d_out, d_in);

// 无需拷回 d_out
// 在主机上继续使用 h_out 处理
// 仅释放主机映射指针
cudaFreeHost(h_in);
cudaFreeHost(h_out);
```

## 总结
*   Kernel 代码保持不变。
*   更改主机和设备内存的分配方式。
*   指针使用方式不变。
*   **SoC 上无性能开销**：无重复内存，无同步或数据拷贝。
*   需使用映射固定内存 (pinned memory)。

---

# 3. 流与并发 (Streams & Concurrency)

## 标准 CUDA 流程 vs 并发
*   **标准流程 (Serial)**：Copy(H2D) -> Kernel -> Copy(D2H)。不断重复，设备利用率低。
*   **并发 (Concurrent)**：重叠 Kernel 执行与数据拷贝 (D2H/H2D)。
    *   例如：在执行 Kernel 的同时进行下一次数据的 H2D 拷贝和上一次结果的 D2H 拷贝。
    *   可获得显著性能提升 (例如 1.33x)。

## 流 (Stream) 的概念
*   按顺序执行的 CUDA 命令队列。
*   体现“任务级”并行性 (task-level)。
*   流内部命令按序执行，不同流之间可乱序或同时执行。

## 默认流 (Stream 0)
*   若未指定流，使用默认流。
*   **同步特性**：在 GPU 上始终是同步的。在执行默认流调用之前，GPU 上任何流的所有先前操作都需完成（相当于 `cudaDeviceSynchronize()`）。
*   *注意：CUDA 7+ 允许为每个主机线程使用单独的默认流。*

## 实现并发的要求
1.  在不同的 stream 中启动相应的 CUDA 操作。
2.  **异步 Memcpy**：使用 `cudaMemcpyAsync`。
3.  **Pinned Memory**：异步 H2D 或 D2H 需要使用页锁定内存 (Page-locked memory)。
    *   使用 `cudaMallocHost()` 或 `cudaHostAlloc()`。
    *   若使用分页内存 (pagable memory)，将导致同步执行。

## API 操作

### 创建与销毁
```cpp
cudaStream_t stream1;
cudaStreamCreate(&stream1);
// 执行工作
cudaStreamDestroy(stream1); // 阻塞直到命令完成
```

### 异步内存拷贝
```cpp
cudaMemcpyAsync(void* dst, const void* src, size_t count, cudaMemcpyKind kind, cudaStream_t stream = 0);
```

### 内核启动
```cpp
Kernel<<<blocks, threads, sharedMemPerBlock, stream>>>(args);
```

## 同步机制 (Synchronization)

### 显式同步
1.  **全局同步**：`cudaDeviceSynchronize()`。阻塞 Host 直到所有 Kernel 完成。
2.  **流内同步**：`cudaStreamSynchronize(streamid)`。阻塞 Host 直到指定流完成。
3.  **事件同步**：
    *   `cudaEventRecord(event, streamid)`: 在流中记录事件。
    *   `cudaEventSynchronize(event)`: 阻塞直到事件完成。
    *   `cudaStreamWaitEvent(streamid, event)`: 让流等待某个事件。
    *   `cudaEventQuery(event)`: 查询事件状态。

### 计时 (Timing with Events)
```cpp
cudaEvent_t start, stop;
cudaEventCreate(&start); cudaEventCreate(&stop);

cudaEventRecord(start, stream1);
// 执行操作...
cudaEventRecord(stop, stream1);

cudaEventSynchronize(stop); // 等待完成以获取准确时间
float elapsedTime;
cudaEventElapsedTime(&elapsedTime, start, stop);
```

### 隐式同步
某些操作会产生隐式同步，阻碍并行：
*   申请锁页内存 (`cudaMallocHost` 等)。
*   申请设备内存 (`cudaMalloc`)。
*   非异步版本的内存操作 (`cudaMemcpy`, `cudaMemset` 不带 Async)。
*   修改 L1/共享内存配置。

## Stream 调度与硬件队列
*   **硬件结构 (以 Fermi 为例)**：1 个计算引擎队列，2 个复制引擎队列 (H2D, D2H)。
*   **调度规则**：
    *   CUDA 操作按序发射至硬件队列。
    *   同一流内的操作有依赖关系。
    *   不同流的 Kernel 可以并行（若资源允许）。
    *   **阻塞问题**：如果某个操作被阻塞，将阻塞同一硬件队列内的所有操作（即使属于其他流）。
*   **发射顺序至关重要**：
    *   为了实现 Compute-Copy 重叠，应采用 **深度优先 (Depth-first)** 或 **广度优先 (Breadth-first)** 的策略，避免因为队列阻塞导致并行失败。
    *   Kernel 的大小也会影响并发度（资源占用）。

## CPU-GPU 重叠执行
*   Kernel 启动后控制权立即返回主机。
*   主机可以执行 CPU 函数 (`myCPUFunction`)，此时 GPU 正在运行 Kernel。
*   `cudaMemcpy` (同步版) 会阻塞 CPU 等待传输完成，也会等待之前的 Kernel 完成（若在默认流）。

## 总结
*   使用 Stream 实现 GPU 工作重叠（计算与传输）。
*   异步 Memcpy 必须使用 Pinned Memory。
*   了解命令排队顺序非常重要，错误的顺序会导致串行执行。

---

# 4. CUDA 图 (CUDA Graph)

## 动机
*   每次启动内核都有开销（主机驱动程序准备工作）。
*   对于较小的 GPU kernel，启动开销占比高。
*   CUDA Graph 旨在重叠内核启动和执行。

## 使用步骤
1.  **定义 (Define)**：定义操作及其依赖项 (`cudaCreateGraph`)。
2.  **实例化 (Instantiate)**：验证并准备图以供执行 (`cudaGraphInstantiate`)。
3.  **执行 (Execute)**：启动到流中，可重复启动无需再次实例化 (`cudaGraphLaunch`)。

## 创建方式
1.  **显式创建**：添加节点（Kernel, Memcpy, Host call, etc.）并设置依赖 (`cudaGraphAddKernelNode`, `cudaGraphAddDependencies`)。
2.  **流捕获 (Stream Capture)**：
    ```cpp
    cudaStreamBeginCapture(stream);
    // ... 发射一系列 kernel 和库调用 ...
    cudaStreamEndCapture(stream, &graph);
    ```

## 更新 Graph
*   **整个图更新**：`cudaGraphExecUpdate()`（用于结构变化或大量更新）。
*   **单个节点更新**：`cudaGraphExec<...>NodeSetParams()`（用于少量参数更改，如内核配置、地址）。

---

# 5. 原子函数 (Atomic Functions)

## 特性
*   读取-修改-写入操作不可中断。
*   保证不受其他线程干扰，但不保证顺序。
*   支持共享或全局内存。
*   **副作用**：序列化执行，可能降低性能。

## 常见函数
*   算术：`atomicAdd`, `atomicSub`, `atomicMin`, `atomicMax`, `atomicInc`, `atomicDec`, `atomicCAS` (Compare And Swap)。
*   位运算：`atomicAnd`, `atomicOr`, `atomicXor`, `atomicExch`。

## 实现原理 (atomicAdd)
1.  **基于锁 (Lock-based)**：使用 `__lock` 伪关键字。会导致 Warp 内部分散 (Divergence) 和死锁风险（如果线程持有锁并等待其他线程）。
2.  **基于 CAS (Lock-free)**：
    ```cpp
    __device__ int atomicAdd(int *address, int val) {
        int old = *address, assumed;
        do {
            assumed = old;
            old = atomicCAS(address, assumed, val + assumed);
        } while (assumed != old);
        return old;
    }
    ```
    *   利用 `atomicCAS` 循环尝试更新，直到成功。

## 作用域 (Scope)
*   无后缀：Device scope。
*   `_system`：System scope (CPU 和 GPU)。
*   `_block`：Block scope。

---

# 6. Warp 函数 (Warp Functions)

## 概述
*   允许 Block 内线程进行细粒度共享（比共享内存更快）。
*   引入 Warp 级交换指令和寄存器共享。
*   **注意**：CUDA 9.0+ 引入了 `_sync` 后缀（如 `__shfl_sync`），需要传递 mask 变量以支持独立线程调度。

## Warp 表决 (Vote)
*   **Broadcast-and-reduce** 操作。
*   `int __all(predicate)`: 所有线程为真则返回非零。
*   `int __any(predicate)`: 任意线程为真则返回非零。
*   `unsigned int __ballot(predicate)`: 返回无符号整数，第 N 位对应第 N 个线程的谓词结果。

## Warp 洗牌 (Shuffle) - Kepler+
允许线程间直接读取寄存器，无需共享内存。PTX 单条指令。

1.  **Indexed**: `__shfl(var, srcLane, width)`
    *   直接获取 `srcLane` 处的值。
2.  **Up**: `__shfl_up(var, delta, width)`
    *   获取 `laneId - delta` 处的值（右移）。
3.  **Down**: `__shfl_down(var, delta, width)`
    *   获取 `laneId + delta` 处的值（左移）。
4.  **Butterfly (XOR)**: `__shfl_xor(var, laneMask, width)`
    *   获取 `laneId ^ laneMask` 处的值。

## 应用：Warp Reduce
使用 `__shfl_xor` 进行归约，无需共享内存，且代码更简洁。
```cpp
for (int mask = warpSize/2; mask > 0; mask /= 2)
    val += __shfl_xor(val, mask);
```
相比使用 `volatile` 共享内存的方式，Shuffle 更快且更安全（不需要 `__syncthreads`）。

---

# 7. CUDA 动态并行 (Dynamic Parallelism)

## 动机
*   减少主机和设备间的控制传输。
*   支持 Kernel 递归调用。
*   适用于复杂数据结构（图、树）和负载不均衡算法。

## 概述
*   Kernel 可以直接在设备上创建新工作（子网格）并与之同步。
*   **父级 (Parent)** 等待 **子级 (Child)**。
*   保证父级和子级之间的隐式同步。

## 内存模型
*   **全局/常量内存**：子进程可见父进程之前的操作。子进程修改对父进程不可见（除非同步）。
*   **共享/本地内存**：父子之间**不可见**。传递给子进程的存储应位于全局内存堆中。

## 要点
*   允许更清晰的递归算法代码。
*   不保证更高的并发性（仍依赖硬件调度）。
*   需注意数据共享方式。

---

# 8. 独立线程调度 (Independent Thread Scheduling)

## 变化 (Volta 架构及之后)
*   允许线程在 Warp 内独立调度。
*   每个线程有独立的程序计数器 (PC) 和栈。
*   **Warp 同步性假设失效**：不再假定 Warp 内线程隐式同步执行。
*   必须使用 `__syncwarp()` 来显式同步 Warp 内线程。
*   Warp 函数需要 `_sync` 后缀并传递 `mask`（表示参与操作的活动线程）。

---

# 9. 协作组 (Cooperative Groups)

## 动机
*   `cudaDeviceSynchronize` (全设备) 和 `__syncthreads` (块) 粒度太固定。
*   提供更灵活、模块化的线程组定义和同步机制。

## 使用
*   头文件：`#include <cooperative_groups.h>`
*   命名空间：`using namespace cooperative_groups;`

## 组类型
1.  **隐式组 (Implicit Groups)**:
    *   `thread_block g = this_thread_block();`
    *   `grid_group g = this_grid();`
2.  **显式组 (Explicit Groups)**:
    *   **Tile Group**: `thread_block_tile<32> tile32 = tiled_partition<32>(block);`
    *   **Coalesced Group**: `cg::coalesced_threads()` (类似 `__activemask()`)。

## 功能
*   **同步**: `g.sync()` (替代 `__syncthreads` 或 `__syncwarp`)。
*   **数据传输**: `memcpy_async()`。
*   **数据操作**: `reduce()`, `scan()`。
*   **Warp 级集合操作**: 在组上执行 `shfl`, `any`, `all` 等。

## 示例：加载全局到共享内存
```cpp
thread_block g = this_thread_block();
if (g.thread_rank() == 0) { // 使用 rank 代替 threadIdx
    x = (*globalInput);
}
g.sync(); // 使用 g.sync() 代替 __syncthreads()
```

## 优势
*   **模块化**：代码不对运行范围做假设。
*   **可扩展性**：适应不同硬件配置。