# 并行程序设计：OpenMP 基础编程

**作者**：陈俊仕
**单位**：中国科学技术大学计算机科学与技术学院
**日期**：2025-10-13

---

# 1. OpenMP 介绍

## 1.1. 什么是 OpenMP？
*   **OpenMP 是**：
    *   一种应用程序编程接口（API）。
    *   用于显式指导**多线程**、**共享内存**的并行计算。
    *   由三个主要 API 组件构成：
        1.  **编译指令**（Directives）
        2.  **库函数**（Library Routines）
        3.  **环境变量**（Environment Variables）
    *   支持 C、C++ 和 Fortran 语言。
    *   由众多硬件和软件供应商支持（最初由 SGI、Intel、IBM、Cray 等于 1997 年发布，现由 ARB 维护）。
*   **OpenMP 不是**：
    *   必须由所有厂商完全一致实现的规范。
    *   保证能最有效利用共享内存的技术。
    *   要求检查数据依赖性、数据冲突、竞争条件或死锁的机制。
    *   要求检查导致程序不符合规范的代码序列。
    *   设计用于保证并行执行时同一文件输入输出的同步性（程序员需自行负责 I/O 同步）。

## 1.2. OpenMP 的目标
*   **标准化**：为各类共享内存体系架构/平台提供统一标准。
*   **简洁高效**：建立简单且有限的指令集，仅需 3-4 条指令即可实现显著并行化。
*   **易用性**：支持串行程序的渐进式并行化，支持粗粒度和细粒度并行。
*   **可移植性**：提供标准 API 规范，已在大多数主流平台（Unix/Linux/Windows）实现。

## 1.3. OpenMP 发展历程

### 1.4.1. 诞生与早期规范 (1997-2005)
*   **核心思想**：专注于**数据并行**，特别是针对规整的循环结构（数值计算领域）。
*   1997：OpenMP Fortran 1.0 发布。
*   1998：C/C++ 1.0 规范发布。
*   2005：发布统一的 2.5 版本（合并 C/C++/Fortran）。

### 1.4.2. 重要跨越：引入任务并行 (2008-2011)
*   **背景**：2.x 版本难以处理不规则数据结构（如链表、树）和算法。
*   **v3.0 (2008)**：引入 **“任务” (Task)** 概念，支持 `while` 循环、递归、不规则算法。
*   **v3.1 (2011)**：增强任务功能（`final` 和 `depend` 子句）。

### 1.4.3. 拥抱异构时代：支持加速器与向量化 (2013-2015)
*   **v4.0 (2013)**：
    *   **加速器支持**：引入 `target` 指令，支持计算卸载（Offload）到 GPU/FPGA。
    *   **向量化支持**：引入 `SIMD` 指令。
    *   其他：用户自定义归约、线程亲和性。
*   **v4.5 (2015)**：增强设备支持，改进任务依赖。

### 1.4.4. 成熟与精细化发展 (2018-2021)
*   **v5.0 (2018)**：深化异构计算，增强内存管理、深度复制，改进 MPI 互操作性。
*   **v5.1 (2020) & v5.2 (2021)**：注重可用性和现代化（循环融合、任务归约、现代 C++ 支持）。

### 1.4.5. 面向未来 (2024 及以后)
*   **v6.0 (2024.11)**：增强异构计算支持，强化与 AI/ML 工作负载集成。

### 1.4.6. 总结
OpenMP 演进脉络：规整循环数据并行 $\rightarrow$ 任务并行（处理不规则问题） $\rightarrow$ 异构计算（CPU+加速器）。

---

# 2. OpenMP 编程模型

## 2.1. OpenMP 的执行模型
*   **Fork-Join 并行执行模型**：
    *   **FORK**：主线程创建并行线程组，并行区域内的语句由线程组并行执行。
    *   **JOIN**：线程组完成并行区域语句后同步并终止，仅保留主线程。
*   **编译运行**：
    *   需包含头文件：`#include <omp.h>`
    *   编译选项：`-fopenmp` (GCC), `-qopenmp` (Intel OneAPI/Classic)。如果不指定，指令被视为注释。

## 2.2. OpenMP 的内存模型
*   **共享内存模型**：专为多核共享内存机器设计（支持 UMA 或 NUMA）。
*   **弱内存模型 (relaxed-consistency)**：
    *   变量值的更新不会立即对所有处理器可见。
    *   需要使用 `barrier` 或 `flush` 确保视图一致。
*   **变量类型**：
    *   **私有变量**：本地变量，仅对应线程可见 (Stack)。
    *   **共享变量**：所有线程可见并可修改 (Heap/Static data)。
*   **First touch**：内存分配在“首次访问”该内存的线程所在的 NUMA 节点附近。

## 2.3. OpenMP 编程接口概述
OpenMP API 由三大组件构成：

### I. 编译指令 (Directives)
格式：`#pragma omp <directive> [clauses]`
*   **parallel**：定义并行区域。
*   **work-sharing**：工作共享（`for`, `sections`, `single`, `master`, `masked`, `task`）。
*   **data environment**：数据环境控制（`private`, `shared`, `reduction` 等）。
*   **synchronization**：同步（`barrier`, `critical`, `atomic`, `flush` 等）。

### II. 库函数 (Library Routines)
定义在 `omp.h` 中，用于运行时控制和查询。
*   如 `omp_get_thread_num()`。

### III. 环境变量 (Environment Variables)
配置运行时行为。
*   如 `OMP_NUM_THREADS`, `OMP_SCHEDULE`。

---

# 3. 并行域结构

## 3.1. 并行域创建
*   **指令**：`#pragma omp parallel [clause[,...]]`
*   **功能**：创建并行区域，启动线程组。
*   **特性**：
    *   默认情况下，并行域中的代码被所有线程重复执行。
    *   支持嵌套并行。
    *   隐式同步障（Barrier）在并行域结束处。

### 示例代码
```c
#include <omp.h>
#include <cstdio>
int main(int argc, char *argv[]) {
    int nthreads, tid;
    // 创建并行区域
    #pragma omp parallel
    {
        tid = omp_get_thread_num(); // 获取线程ID
        nthreads = omp_get_num_threads(); // 获取线程总数
        printf("[Thread %d] number of threads %d.\n", tid, nthreads);
    } // 隐式同步障
}
```

## 3.2. 并行嵌套
*   缺省不支持嵌套（默认值为 false）。
*   需调用 `omp_set_nested(1)` 开启。

## 3.3. 数据作用域属性子句

| 子句 | 描述 |
| :--- | :--- |
| **private(list)** | 创建私有变量副本。**无初始值**，**不回写**。 |
| **firstprivate(list)** | 创建私有变量副本。**有初始值**（主线程的值），**不回写**。 |
| **lastprivate(list)** | 创建私有变量副本。无初始值，**最后一次迭代/最后一个Section的值写回**原变量。 |
| **shared(list)** | 指定变量为共享，所有线程访问同一实例。 |
| **default(...)** | 设置默认属性（`shared`, `none` 等）。`default(none)` 强制显式声明所有变量属性。 |
| **copyin(list)** | 配合 `threadprivate`，将主线程的值广播给其他线程。 |
| **copyprivate(list)** | 配合 `single`，将 single 线程的私有变量副本广播给其他线程。 |
| **reduction(op:list)** | 归约操作。为每个线程创建私有副本，退出时归约到共享变量。 |

### 3.3.5. Reduction 详解
*   支持操作符：`+`, `-`, `*`, `&&`, `||`, `&`, `|`, `^` 及 `max`, `min`。
*   **自定义归约**：
    *   使用 `#pragma omp declare reduction`。
    *   需定义归约标识符、类型、合并表达式 (`omp_out`, `omp_in`) 和初始化器 (`omp_priv`)。

## 3.4. 线程亲和性
*   **proc_bind(close|spread|primary|false)**：
    *   `close`：线程靠近主线程（同 Socket/NUMA），最大化缓存共享。
    *   `spread`：线程分散（不同 Socket），最大化带宽，减少竞争。
    *   `primary`：所有线程绑定在主线程位置。
*   **OMP_PLACES**：指定具体的硬件位置（threads, cores, sockets）。

---

# 4. 工作共享结构

## 4.1. 概述
*   负责将任务划分给工作线程。
*   入口处**无需**同步，结束处**隐含**障碍同步（除非使用 `nowait`）。

## 4.2. 循环共享结构 (Loop Construct)
*   **指令**：`#pragma omp for [clause]`
*   必须包含在 `parallel` 区域内（或使用 `#pragma omp parallel for`）。
*   **schedule(kind[, chunk]) 调度策略**：

| 模式 | 描述 |
| :--- | :--- |
| **static** | 静态分配。若指定 chunk，按块轮询分配；否则尽可能均匀连续分配。 |
| **dynamic** | 动态分配。线程做完一个 chunk (默认1) 后请求下一个。适合负载不均。 |
| **guided** | 动态分配，但块大小递减（指数级）。chunk 为最小块大小 (默认1)。 |
| **runtime** | 由环境变量 `OMP_SCHEDULE` 决定。 |

*   **其他子句**：
    *   `nowait`：取消循环结束时的隐式同步。
    *   `ordered`：保证代码块按迭代顺序串行执行（需配合 `#pragma omp ordered`）。
    *   `collapse(n)`：将 $n$ 层嵌套循环合并为单一循环进行并行化。

## 4.3. Sections 结构
*   **指令**：`#pragma omp sections` 包裹 `#pragma omp section`。
*   每个 `section` 由一个线程执行。
*   适用于功能并行的任务并行。

## 4.4. Single/Master/Masked 结构

| 指令 | 执行者 | 隐式同步 | 备注 |
| :--- | :--- | :--- | :--- |
| **single** | 单个线程（第一个到达的） | **有** | 其他线程等待（除非 `nowait`）。可用 `copyprivate`。 |
| **master** | **主线程** | **无** | 其他线程跳过，无需等待。 |
| **masked** | 指定线程 | **无** | 类似 master，但可通过 `filter` 指定线程。 |

---

# 5. 同步结构

## 5.1. 指令汇总

| 指令 | 作用 |
| :--- | :--- |
| **barrier** | **障碍同步**。所有线程到达此处后方可继续。不能放在循环/分支结构内部可能导致死锁的地方。 |
| **critical [(name)]** | **临界区**。同一时间仅允许一个线程执行。可命名以区分不同的互斥锁。 |
| **atomic** | **原子操作**。轻量级同步，仅针对单条语句。 |
| **flush** | **内存刷新**。强制刷新缓存，确保可见性。隐含在 barrier/critical/parallel/ordered 中。 |
| **ordered** | **有序执行**。配合循环使用。 |

## 5.4. Atomic 结构
*   比 `critical` 粒度更细，性能更高。
*   子句：`read` | `write` | `update` (默认) | `capture` (读取旧值并更新) | `compare`。
*   示例：`x[index[i]] += work(i);` (直方图统计等场景)。

---

# 6. 数据环境结构

## 6.1. threadprivate
*   `#pragma omp threadprivate(list)`
*   将全局变量或静态变量声明为**线程私有**。
*   数据在多个并行域之间保持持久性（Persistency）。

## 6.2. copyin
*   `copyin(list)`：在并行域开始时，将主线程中 `threadprivate` 变量的值复制给所有线程的对应副本。

---

# 7. 向量化 (Vectorization)

## 7.1. SIMD 构造
*   **指令**：`#pragma omp simd [clauses]`
*   强制编译器对紧随其后的循环进行向量化（利用 SSE/AVX 指令集）。
*   **SIMD vs Work-sharing**：`simd` 是在一个线程内利用向量寄存器并行；`for` 是多线程并行。
*   **常用子句**：
    *   `safelen(length)`：指定无依赖的最大步长。
    *   `linear(list[:step])`：指定线性变化的变量。
    *   `aligned(list[:step])`：指定内存对齐，提高效率。
    *   `collapse(n)`。

## 7.2. for simd 构造
*   `#pragma omp for simd`
*   结合多线程和向量化：先分配给线程，线程内再向量化。

## 7.3. declare simd 构造
*   `#pragma omp declare simd`
*   用于函数声明/定义。指示编译器生成该函数的向量化版本，以便在 SIMD 循环中调用。
*   子句：`uniform` (参数不变), `linear`, `inbranch`/`notinbranch`。

## 7.4. 编译器自动向量化
*   可以通过编译器选项开启（如 GCC/Clang/Intel 的 `-O3`）。
*   OpenMP 提供显式控制手段。

---

# 8. 运行库例程与环境变量

## 8.1. 运行时环境函数
*   `omp_set_num_threads(int)`: 设置线程数。
*   `omp_get_num_threads()`: 获取当前线程数。
*   `omp_get_thread_num()`: 获取当前线程 ID (0 为主线程)。
*   `omp_get_max_threads()`: 获取缺省可用最大线程数。
*   `omp_get_num_procs()`: 获取处理器个数。
*   `omp_in_parallel()`: 判断是否在并行域。
*   `omp_set_dynamic(int)` / `omp_get_dynamic()`: 动态线程控制。
*   `omp_set_nested(int)` / `omp_get_nested()`: 嵌套并行控制。

## 8.2. 锁函数
*   类型：`omp_lock_t` (简单锁) 和 `omp_nest_lock_t` (嵌套锁)。
*   流程：
    1.  `omp_init_lock()`: 初始化。
    2.  `omp_set_lock()`: 上锁（阻塞）。
    3.  `omp_unset_lock()`: 解锁。
    4.  `omp_destroy_lock()`: 销毁。
    5.  `omp_test_lock()`: 非阻塞尝试上锁。

## 8.3. 时间函数
*   `omp_get_wtime()`: 返回 Wall time（秒，双精度）。
*   `omp_get_wtick()`: 返回时钟精度。

## 8.4. 环境变量

| 变量名 | 作用 |
| :--- | :--- |
| **OMP_NUM_THREADS** | 设置线程个数 |
| **OMP_SCHEDULE** | 设置循环调度模式 (e.g., "static,4") |
| **OMP_DYNAMIC** | 开启/关闭动态线程数 |
| **OMP_PROC_BIND** | 线程绑定策略 |
| **OMP_NESTED** | 开启/关闭嵌套并行 |
| **OMP_STACKSIZE** | 设置线程栈大小 |
| **OMP_WAIT_POLICY** | 等待策略 (ACTIVE/PASSIVE) |

*   Linux 设置示例：`export OMP_NUM_THREADS=4`