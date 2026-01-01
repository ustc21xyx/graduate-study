# CUDA程序设计 - 第五章：GPU体系结构概述

**课程信息**
*   **课程名称**：并行程序设计 (COMP6201P.01)
*   **讲师**：陈俊仕 (中国科学技术大学 计算机科学与技术学院)
*   **时间**：2025 Fall

---

## 1. 课程介绍

### 课程目标
*   **了解GPU处理器架构**：重点理解GPU与CPU架构的差异。
*   **掌握基于CUDA的并行编程模型**：
    *   涉及其他编程模型（虽未详细展开）：HIP, OpenCL, Vulkan, OpenACC, SYCL, Kokkos等。
*   **培养GPU并行计算系统的分析与编程能力**：
    *   性能热点分析。
    *   性能优化方法。

### 参考教材与资源
1.  **教材**：《Programming Massively Parallel Processors: A Hands-on Approach》 (4th Edition, Wenmei W. Hwu等)
2.  **指南**：NVIDIA官方《CUDA Programming Guide》和《CUDA Best Practice Guide》。
3.  **其他课程**：
    *   周斌，NVIDIA CUDA初级教程（中科大）。
    *   Shehzan Mohammed, CIS 5650 (UPenn).
    *   CMPS 297S/396AA (American University of Beirut).

### 课程内容概览
1.  **GPU体系结构概述** (Current Topic)
2.  CUDA编程模型
3.  CUDA程序优化方法

---

## 2. GPU与GPGPU概述

### GPU发展简史
*   **早期 (1976-1995)**：3D消费级图形学的萌芽 (e.g., Atari 2600)。
*   **3Dfx Voodoo (1995-1999)**：游戏规则改变者。
*   **Nvidia vs. ATI (2000-2006)**：竞争时代开始。
*   **现代GPU (2006-2013)**：流处理单元 (Stream Processing Units) 出现。
*   **新领域 (2013-至今)**：GPU技术推向新领域 (AI, HPC等)。

### GPGPU (General Purpose GPU)
*   **2007年以前**：使用图形API (OpenGL, Direct3D) 进行计算，编程复杂。
    *   示例：使用 `Texture2D`, `float4`, `diffuseShader` 等图形术语。
*   **2007年 - NVIDIA推出CUDA**：
    *   **CUDA (Compute Unified Device Architecture)**：统一计算架构。
    *   面向GPU架构的通用编程接口。
    *   C语言基础上的扩展，无需了解图形学流水线。
    *   代码示例：
        ```c
        __global__ void vecAddKernel(float *A, float *B, float *C, int n) {
            int i = threadIdx.x + blockDim.x * blockIdx.x;
            if (i < n) {
                C[i] = A[i] + B[i];
            }
        }
        ```

### CPU vs. GPU 性能对比
*   **浮点性能**：GPU的单精度/双精度浮点性能增长速度远超CPU。
*   **硬件规格对比 (示例)**：
    | 特性 | Intel i9 14900K (CPU) | NVIDIA H200 (GPU) |
    | :--- | :--- | :--- |
    | **核心数** | 8+16=32 Cores | 16896 CUDA Cores |
    | **频率** | Max 6GHz | 1.83GHz |
    | **FP64性能** | 1.23 TFLOPS | 34 TFLOPS (TC: 67 TFLOPS) |
    | **内存带宽** | 89.6 GB/s | 4.8 TB/s (HBM3e) |

### 常见应用领域
*   计算机图形学、动画、游戏。
*   高性能计算 (HPC)。
*   机器学习与人工智能 (AI)。
*   计算机辅助建模。
*   数据挖掘、科学计算、仿真模拟。

### 超级计算机现状 (2024数据)
*   **TOP500**：前十名中大多使用GPU加速（如NVIDIA H100, AMD MI250X）。
    *   No.1 **Frontier** (AMD CPU + AMD GPU).
    *   No.2 **Aurora** (Intel CPU + Intel GPU).
*   **Green500 (能效排名)**：
    *   前几名几乎全部使用NVIDIA GH200或H100，能效极高（如JEDI系统达 72.7 GFlops/watts）。
*   **NVIDIA 营收趋势**：数据中心（AI/分析）营收占比从2019年的25%激增至2024年的78%，超过了游戏显卡业务。

---

## 3. 现代CPU架构 (Modern CPU Architecture)

为了理解GPU，首先需要回顾CPU的设计理念。CPU专为**串行程序**优化。

### 核心术语
*   **指令 (Instruction)**：指示机器执行的操作 (如 MUL, ADD, LD)。
*   **操作 (Operation)**：计算单元实际执行的动作。
*   **时钟周期 (Clock Cycle)**：衡量时间的基本单位。
*   **时钟频率 (Clock Frequency)**：每秒的时钟周期数 (e.g., 1GHz)。
*   **延迟 (Latency)**：指令从开始到完成的时间。
*   **吞吐量 (Throughput)**：单位时间内处理的指令数量 (IPC, GB/s)。
*   **带宽 (Bandwidth)**：数据传输速率。
*   **FLOPS**：每秒浮点运算次数 (G/T/P/E FLOPS)。

### CPU架构关键技术
现代CPU为了提升单核性能，采用了大量复杂技术：

1.  **流水线 (Pipelining)**
    *   将指令执行过程分解为多个阶段 (Fetch -> Decode -> Execute -> Memory -> Writeback)。
    *   **优点**：利用指令级并行 (ILP)，极大减小时钟周期，提高吞吐。
    *   **缺点**：增加少许延迟和芯片面积，面临分支预测和依赖问题。
    *   **深度**：现代CPU流水线通常较深 (如Pentium 4达20级+，Core 2约14级)。

2.  **分支预测 (Branch Prediction)**
    *   猜测下一条指令，基于历史记录 (History Table)。
    *   现代预测器准确率 >90%。
    *   **代价**：预测错误会导致流水线冲刷 (Flush)，浪费周期；增加面积；存在安全漏洞 (Spectre/Meltdown)。
    *   **Spectre/Meltdown原理**：利用乱序执行和分支预测留下的缓存痕迹，通过侧信道攻击读取内核内存。

3.  **分支断定 (Predication)**
    *   用条件执行指令 (e.g., `CMOVEQ`) 替代分支跳转。
    *   **优点**：避免分支预测带来的惩罚。
    *   **缺点**：如果分支可预测性高，可能引入不必要的空操作 (NOP)。GPU也广泛使用此技术。

4.  **超标量 (Superscalar)**
    *   增加流水线宽度，单周期发射多条指令 (N-way)。
    *   **代价**：N倍资源使用，N²的旁路网络复杂度，需更多寄存器和带宽。

5.  **乱序执行 (Out-of-Order Execution, OoO)**
    *   **重排缓冲区 (ROB)**：记录指令状态，保证按序提交。
    *   **物理寄存器文件 (PRF)** / **寄存器重命名**：解决写后写 (WAW) 和写后读 (WAR) 的假依赖。
    *   **发射队列/调度器**：动态选择可执行的指令，最大化填满流水线。
    *   **特点**：功耗高，面积大，逻辑复杂 ("永不停止工作"以填满后端)。

6.  **存储器层次 (Memory Hierarchy)**
    *   SRAM (L1/L2/L3) -> DRAM (内存) -> SSD/HDD。
    *   **规律**：容量越大，速度越慢。
    *   **缓存 (Caching)**：利用时间局部性和空间局部性，将数据放在离CPU近的地方。
    *   CPU拥有巨大的缓存 (e.g., L3 Cache可占芯片面积25%以上)。

### CPU内部的并行性
*   **指令级并行 (ILP)**：超标量，乱序执行。
*   **数据级并行 (DLP)**：向量计算 (SIMD)。
    *   x86指令集：SSE2 (4宽), AVX (8宽), AVX-512等。
    *   原理：单指令操作多个数据 (e.g., `A[i:i+4] = B[i:i+4] + C[i:i+4]`)。
*   **线程级并行 (TLP)**：
    *   **同时多线程 (SMT/Hyper-threading)**：单核同周期执行多线程，掩盖延迟，提升利用率。
    *   **多核 (Multicore)**：复制完整的核。

### CPU设计总结
*   **设计目标**：**低延迟 (Latency-Oriented)**。
*   **特征**：
    *   少量强大的ALU。
    *   巨大的缓存 (将长延迟内存访问转化为短延迟缓存访问)。
    *   复杂的控制逻辑 (分支预测、乱序执行)。
    *   高时钟频率。
*   **瓶颈**：单线程性能受限于功耗墙 (Power Wall)，频率自2005年后停止增长，转向多核发展。

---

## 4. GPU体系结构概述 (GPU Architecture Overview)

GPU的设计理念与CPU截然不同，它采用**吞吐量导向 (Throughput-Oriented)** 的设计。

### 核心设计理念对比
| 特性 | CPU (延迟导向) | GPU (吞吐量导向) |
| :--- | :--- | :--- |
| **ALU** | 少量，强大，低延迟 | 大量，小型，高吞吐 |
| **Cache** | 大容量，减少延迟 | 小容量，节省功耗，用于聚合带宽 |
| **Control** | 复杂 (分支预测, OoO) | 简单，节省面积给ALU |
| **Contexts** | 少量线程 (SMT) | 海量线程 (成千上万) 以掩盖延迟 |
| **频率** | 高 | 中等 |

### 现代GPU核心设计的三个关键概念 (Three Major Ideas)

#### 概念 1：精简核心，大规模并行 (Slimmed Down Cores)
*   去除CPU中复杂的乱序执行、分支预测等硬件。
*   节省的面积用于放置更多的核心。
*   多个核心并行处理独立的片段/像素/线程。

#### 概念 2：ALU填充与SIMD处理 (Pack Cores full of ALUs)
*   **目标**：分摊指令获取(Fetch)和解码(Decode)的开销。
*   **实现**：多个ALU共享同一个指令流 (Instruction Stream)。
*   **方式**：
    1.  **显式SIMD**：如x86的AVX指令。
    2.  **隐式SIMD (SIMT)**：硬件管理。
        *   NVIDIA称为 **Warp** (通常32线程)，AMD称为 Wavefront。
        *   16到64个片段/线程共享一个指令流。
        *   **分支处理**：如果Warp内的线程遇到分支 (if-else) 且走向不同路径 (Divergence)，硬件会序列化执行各路径，并屏蔽不应执行的线程。这会导致ALU利用率下降 (最坏情况1/8甚至更低)。

#### 概念 3：通过交错执行掩盖延迟 (Hide Latency by Interleaving)
*   **问题**：GPU去除了复杂的缓存和避免停滞(Stall)的逻辑。访存操作 (如纹理采样) 可能需要数百上千个周期。
*   **解决方案**：**零开销上下文切换**。
    *   在单个核心上通过硬件交错执行多组线程 (Warps/Groups)。
    *   当一组线程 (Group 1) 因访存停滞 (Stall) 时，硬件立即切换到另一组就绪 (Runnable) 的线程 (Group 2) 执行。
    *   **前提**：必须有大量的独立片段/线程 (LOTS of independent fragments)。
*   **硬件支持**：
    *   芯片上必须有巨大的**寄存器文件 (Register File)** 和上下文存储池，以保存所有活跃线程的状态。
    *   这与CPU不同，CPU上下文切换通常是操作系统管理的，开销较大。

### 内存层次结构：移动数据 (Moving Data)

#### 1. 带宽是关键 (Bandwidth is Critical)
*   高端GPU计算能力是CPU的20倍以上，需要巨大的带宽喂饱ALU。
*   **GPU内存系统**：
    *   宽总线 (Wide bus)，高带宽 (e.g., HBM, GDDR)。
    *   **小缓存**：不像CPU那样用大缓存主要为了减少延迟，GPU缓存主要用于重排和合并内存请求，以最大化总线利用率。

#### 2. 带宽瓶颈 (Bandwidth Limited)
*   如果处理器请求数据的速率超过内存系统供给能力，任何延迟掩盖技术都无效。
*   **思想实验**：向量乘法 `C[i] = A[i] * B[i]`。
    *   每执行1次乘法 (4字节计算)，需要2次读取+1次写入 (12字节传输)。
    *   计算吞吐远高于内存带宽，导致ALU利用率极低 (可能仅~2%)。
    *   即便如此，由于GPU带宽远高于CPU，GPU执行此类任务仍比CPU快。

#### 3. 减少带宽需求的方法
*   **减少数据请求频率**：提高算术强度 (Arithmetic Intensity)，即做更多的运算再存取数据。
*   **片上数据共享/重用**：
    *   **纹理缓存 (Texture Cache)**：利用空间局部性。
    *   **共享内存 (Shared Memory / Local Memory)**：程序员可控的片上高速缓存，用于线程间数据交换和重用。

---

## 5. 总结 (Summary)

1.  **GPU是一个针对最大吞吐量优化的多核处理器**。
2.  **三大核心设计思想**：
    *   使用大量**精简核心**并行运行。
    *   通过**共享指令流** (SIMD/SIMT) 在核心中填充大量ALU。
    *   通过**交错执行**大量线程组来掩盖长延迟 (Stalls)。
3.  **最佳实践原则**：
    *   需要成千上万的独立工作 (Threads)。
    *   尽量利用大量的ALU单元 (Compute bound)。
    *   利用大量的上下文切换隐藏延迟。
    *   注意通信与计算的开销比例，避免受制于访存带宽 (Memory bound)。