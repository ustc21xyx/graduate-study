# 计算机体系结构概览 - Part 2: 数据级并行 (DLP)

## 1. 概述与核心目标
*   **核心目标**：
    *   提高计算机信息处理（计算、访存、通信）的效率。
    *   有效提高单条/多条指令流的执行效率。
*   **DLP (Data-Level Parallelism) 兴起的动机**：
    *   **传统挖掘 ILP (指令级并行) 的缺陷**：受限于程序内在并行性；提高频率导致 CPI 增加；多条指令预取译码困难；Cache 命中率在科学计算和媒体流中受限。
    *   **应用驱动**：图形、机器视觉、机器学习等应用需要大量数值计算，算法具有数据并行特征。
    *   **能效优势**：SIMD (单指令多数据) 结构针对每组数据操作仅需取指一次，比 MIMD 更节能。

---

## 2. 向量处理机 (Vector Processors)

### 2.1 基本模型与特性
*   **基本思想**：两个向量的对应分量进行运算，产生一个结果向量。
*   **主要特性**：
    *   **VSIW (Very Long Instruction Word)** 概念：一条指令包含 N 个操作（处理对象是向量）。
    *   **独立性**：单条向量指令内包含的操作相互独立，硬件仅需检测两条向量指令间的相关性。
    *   **访存优化**：以已知模式访问存储器，有效发挥多体交叉存储器优势，无需数据 Cache。
    *   **结构分类**：
        1.  **存储器-存储器型 (VMMA)**：所有操作数来自存储器（如 CDC Star-100）。缺点是带宽要求高，启动时间长。
        2.  **寄存器-寄存器型 (Vector-Register)**：除 Load/Store 外，所有操作在向量寄存器间进行（如 Cray-1）。现代向量机主流结构。

### 2.2 硬件结构
*   **向量寄存器 (Vector Register)**：固定长度区域（如 8-32 个寄存器，每个存 64-128 个 64位元素），至少 2 读 1 写端口。
*   **向量功能部件 (Vector Functional Units, FUs)**：全流水化，每时钟周期启动一个新操作。
*   **向量加载/存储部件 (Vector Load-Store Units, LSUs)**：全流水化加载/存储向量。
*   **标量寄存器 (Scalar Registers)**：用于标量处理或地址计算。
*   **交叉开关 (Cross-bar)**：连接 FUs, LSUs 和寄存器。

### 2.3 向量指令执行与时间计算
*   **基本术语**：
    *   **Lane (车道)**：并行执行的流水线通道。
    *   **Convoy (护送/编队)**：可在同一时钟周期开始执行的指令集合（无结构或数据相关）。
    *   **Chime**：执行一个 Convoy 所需的大致时间。
*   **执行时间公式**：
    若向量长度为 $n$，共 $m$ 个 convoys，忽略额外开销：
    $$ \text{Execution Time} \approx m \times n \text{ clock cycles} $$
*   **启动时间 (Start-up time)**：功能部件流水线深度带来的延迟。
    $$ T_{n} = \text{Start-up time} + n $$
*   **性能指标**：
    *   $R_\infty$：向量长度无穷大时的峰值性能 (MFLOPS)。
    *   $N_{1/2}$：达到 $R_\infty$ 一半性能所需的向量长度（衡量 Start-up 影响）。
    *   $N_V$：向量方式快于标量方式所需的临界向量长度。

### 2.4 关键优化技术
#### 2.4.1 存储器访问与 Bank 冲突
*   **存储体 (Banks)**：多体交叉存储。
*   **Stride (步长)**：向量中相邻元素间的距离。
    *   **Unit stride (单步长)**：最快。
    *   **Non-unit stride (常数步长)**：可能导致 Bank 冲突（如 Stride=32, Bank数=16）。
    *   **Indexed (Gather/Scatter)**：间接寻址，用于稀疏矩阵。
*   **吞吐率条件**：若要达到每周期 1 个元素，需满足：
    $$ \text{Bank数} \ge \text{Bank忙碌时间 (Busy time + Latency)} $$

#### 2.4.2 链接技术 (Chaining)
*   **原理**：寄存器重定向（Forwarding）的向量版。前一条指令的第一个结果产生后，立即作为后一条相关指令的输入。
*   **效果**：允许相关指令重叠执行（在同一个 Convoy 中），大幅减少总执行时间。

#### 2.4.3 分段开采 (Strip Mining)
*   **问题**：程序中向量长度 $n$ > 寄存器最大长度 (MVL)。
*   **解决**：将长向量切分为多次循环。
    *   第一次处理：$n \bmod MVL$ 个元素。
    *   后续处理：每次 $MVL$ 个元素。
*   **执行时间计算**：
    $$ T_n = \lceil \frac{n}{MVL} \rceil \times (T_{loop} + T_{start}) + n \times T_{chime} $$

#### 2.4.4 条件执行 (Conditional Execution)
*   **Vector-mask control**：使用布尔向量（Mask Register）控制指令执行。
*   **机制**：仅当 Mask 对应位为 1 时，写入结果。
*   **局限**：即使条件不满足，指令仍需时间执行（可能仅禁止写回）。

#### 2.4.5 稀疏矩阵处理
*   **Gather (收集)**：利用索引向量读取非连续数据到压缩向量：`LVI V1, (R1+V2)`。
*   **Scatter (分散)**：利用索引向量将计算结果存回非连续地址：`SVI (R1+V2), V1`。

---

## 3. SIMD 指令集扩展 (Multimedia Extensions)

*   **背景**：在现有 ISA (如 x86) 中添加短向量指令。
*   **实现**：将现有 64位/128位 寄存器拆分为多个短数据（如 2x32b, 4x16b, 8x8b）。
*   **发展历程**：
    *   Intel MMX (64b) -> SSE (128b) -> AVX (256b/512b)。
*   **特点**：
    *   无向量长度控制 (No VLEN)，由操作码决定数据类型。
    *   通常仅支持 Unit stride。
    *   需数据对齐 (Alignment) 以获得最佳性能。
*   **对比向量机**：
    *   指令集受限，寄存器较短。
    *   逐渐向全向量化发展 (如 AVX 支持 Gather/Scatter, Mask)。

---

## 4. 图形处理器 (GPU)

### 4.1 发展与起源
*   **起源**：从固定功能的图形渲染管线 (Pipeline) 发展为可编程的通用计算设备 (GPGPU)。
*   **里程碑**：
    *   GeForce 256: 提出 GPU 概念。
    *   GeForce 3: 可编程 Shader。
    *   CUDA (2006): 统一计算架构，支持通用计算。
*   **硬件特点**：强计算、弱控制。相比 CPU，GPU 拥有更多的晶体管用于 ALU，较少的用于 Cache 和控制逻辑。

### 4.2 GPU 核心架构理念 (Three Key Ideas)
1.  **使用大量“精简核心”并行执行**：去除 CPU 中复杂的预测、乱序执行逻辑。
2.  **SIMD 处理模式**：核心中配置大量 ALU，共享一条指令流，分摊取指/译码开销。
3.  **多线程隐藏延迟 (Interleave Processing)**：
    *   通过交叉执行不同线程组（Warp）来隐藏长延迟操作（如访存）。
    *   当一组线程 Stall 时，立即切换到另一组就绪线程（零开销切换）。

### 4.3 编程模型 vs 执行模型
*   **编程模型 (Software)**：
    *   **SIMT (Single Instruction Multiple Thread)**：程序员编写单个线程的代码 (SPMD)，由硬件管理成千上万个线程。
    *   **层次结构**：Grid (网格) -> Block (线程块) -> Thread (线程)。
*   **执行模型 (Hardware)**：
    *   **Warp (线程束)**：硬件调度的基本单位（NVIDIA 通常为 32 线程）。属于隐式 SIMD。
    *   **SM (Streaming Multiprocessor)**：包含多个 SP (CUDA Core)、寄存器堆、共享内存 (Shared Memory)。一个 Block 被映射到一个 SM 上执行。

### 4.4 关键问题与处理
#### 4.4.1 分支发散 (Branch Divergence)
*   **现象**：Warp 内线程执行 `IF-ELSE` 时，若部分走 `THEN` 部分走 `ELSE`。
*   **处理 (SIMT Stack)**：
    *   使用谓词寄存器 (Mask) 和 SIMT 堆栈。
    *   串行执行：先执行所有走 `THEN` 的线程（其他被 Mask 掉），再执行 `ELSE` 分支。效率下降。
    *   **汇聚 (Re-convergence)**：在分支结束处重新同步。
*   **优化**：动态 Warp 合并 (Dynamic Warp Formation) —— 尝试动态重组不同 Warp 中 PC 相同的线程。

#### 4.4.2 存储器发散 (Memory Divergence)
*   **Coalescing (合并访问)**：如果 Warp 内线程访问连续对齐的内存地址，硬件将其合并为单次事务。
*   **非合并访问**：若访问地址杂乱，会导致多次内存事务，显著降低带宽利用率。
*   **解决**：利用 Cache 或 Shared Memory 优化访问模式。

### 4.5 编程框架
*   **CUDA** (NVIDIA 专用)。
*   **OpenCL** (开放标准，异构平台)。
*   **OpenACC** (基于指令的高层抽象)。

---

## 5. AI 专用处理器 (AI Accelerators / DSA)

### 5.1 发展历程
1.  **学术奠基期 (2012-2015)**：DianNao (中科院), Eyeriss (Stanford)。验证专用架构可行性。
2.  **商用启动期 (2016-2019)**：
    *   Google **TPU v1** (脉动阵列)。
    *   寒武纪 NPU (1A/1H/100)。
    *   华为昇腾 Ascend 310/910 (达芬奇架构)。
3.  **全域普及期 (2020-2024)**：云边端协同，支持稀疏计算、低精度、算子融合。
4.  **未来演进期 (2025+)**：存算融合 (PIM)，自适应架构。

### 5.2 典型架构特征 (以 Cambricon 为例)
*   **控制**：标量处理单元 (Scalar Unit) 负责流程控制。
*   **计算**：
    *   **向量处理单元 (Vector Unit)**：处理一维数据。
    *   **矩阵处理单元 (Matrix Unit)**：核心组件，加速卷积和全连接层（张量计算）。
*   **存储**：片上暂存器 (Scratchpad Memory / NBin, NBout, SB) 显式管理数据，减少片外访存。
*   **数据流**：解依赖分发，通过 DMA 在片内外搬运数据。

---

## 6. 综合对比

| 对比维度 | 向量处理机 (Vector) | SIMD 指令集扩展 | GPU | AI 专用处理器 (DSA) |
| :--- | :--- | :--- | :--- | :--- |
| **并行粒度** | 长向量 | 短向量 | 线程级 (SIMT) | 张量级 (Tensor) |
| **硬件成本** | 高 (SRAM多端口) | 低 (复用寄存器) | 较高 | 高 |
| **计算密度** | 中 | 低 | 高 | 极高 |
| **适用场景** | 科学计算 | 多媒体处理 | AI + 通用计算 | 全场景 AI |
| **发展脉络** | 1970s-1990s | 1990s 至今 (CPU集成) | 2010 至今 (AI主力) | 2016 至今 (爆发增长) |
| **核心技术** | 数据并行基础 | 轻量级并行落地 | Thread 级并行范式 | 张量级专用并行 |

### 并行范式总结
*   **SISD**：单指令单数据 (标量 CPU)。
*   **ILP**：指令级并行 (超标量 CPU)。
*   **DLP (通用)**：单指令多数据 (Vector/GPU)。
*   **DLP (AI专用)**：张量级并行 (TPU/NPU)。

---

## 7. 术语对照表 (CUDA vs OpenCL)

| CUDA / Nvidia | OpenCL / AMD | 含义 |
| :--- | :--- | :--- |
| **Thread** | **Work-item** | 执行单元，处理一个数据元素 |
| **Warp** | **Wavefront** | 硬件调度的最小单位 (SIMD 组) |
| **Block** | **Workgroup** | 线程组，可共享本地存储并同步 |
| **Grid** | **NDRange** | 整个计算任务 (Kernel 的所有线程) |
| **Shared Memory** | **Local Memory** | Block 内共享的高速便笺存储 |
| **Global Memory** | **Global Memory** | 显存，所有线程可见 |