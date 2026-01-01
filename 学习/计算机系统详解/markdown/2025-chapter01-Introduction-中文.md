# 计算机系统 (Computer Systems: A Programmer’s Perspective)

**主讲**：周学海 (xhzhou@ustc.edu.cn)
**单位**：中国科学技术大学
**办公地点**: 高新区1号学科楼A430A（周五）
**电话**: 0551-63492149

---

# 课程概况

## 基本信息
*   **上课地点**：G3-113
*   **上课时间**：2~19周 5(3,4,5)
*   **课程主页**: bb.ustc.edu.cn
*   **QQ群号**：703874881

## 助教团队
| 姓名 | 电子邮件 |
| :--- | :--- |
| 郑振东 | zzd411@mail.ustc.edu.cn |
| 唐承 | tangcheng@mail.ustc.edu.cn |
| 张学辰 | zhangxuechen@mail.ustc.edu.cn |

## 参考教材
1.  **英文原版**: Randal E. Bryant and David R. O’Hallaron, "Computer Systems: A Programmer’s Perspective", 2015第3版 (http://csapp.cs.cmu.edu/)
2.  **中文译本**: 深入理解计算机系统，龚亦利等译，机械工业出版社(第3版, 2016)
3.  **C语言参考**: Samuel P. Harbison III and Guy L. Steele Jr., "C A Reference Manual 5th Edition", Prentice Hall, 2002

## 评分标准 (Grading)
*   **实验**: 50%
*   **平时作业**: 10%
*   **期末考试**: 40%

---

# 第1部分：计算机系统概述

## 1.1 系统的定义 (System Definition)

**系统**指由若干相互关联、相互作用的元素结合而成，具有特定功能的有机整体。具有**多元性、相关性、整体性**。

### 系统分类
| 类型 | 特点 | 示例 |
| :--- | :--- | :--- |
| **自然系统** | 按自然法则演变，无人工干预 | 生态系统、天体系统 |
| **人工系统** | 人为设计规则，实现特定功能 | 计算机系统、交通系统 |
| **复合系统** | 自然与人工系统的结合 | 导航系统、人机系统 |
| **生理系统** | 生物体内多个器官协同完成生理机能 | 消化系统、神经系统 |

### 人工系统的定义标准
*   **ISO/IEC/IEEE15288**: 为了达到一个或多个所描述的目标由相互作用的要素构成的集合。是人为创造的、用于在所定义的环境中提供产品或服务，以造福于用户和其他利益相关者。
*   **INCOSE**: 完成所定义目标的要素、子系统或组件的集合，包括产品、过程、人员、信息、技术、设施、服务和其他支持要素。

**总结**: 系统并不仅仅是一些元素的简单集合，是一个由一组相互关联的元素构成的、能够实现某个（些）目标的整体。

### 系统的核心特性
1.  **多元性**: 系统由至少两个可区分的要素组成，单一或完全相同的元素无法构成系统。
2.  **相关性**: 元素间通过特定规则相互作用，形成结构化网络。
3.  **层次性**: 元素本身可以由更简单的功能实体或部件组成（层次结构）。
4.  **整体性**: 系统是一个整体。除了构成系统的单一元素的性质，还有元素间相互叠加作用的结果，称为**涌现性** (Emergence)。
5.  **目的性**: 系统为实现特定目标而设计。
6.  **动态性**: 系统通过物质/能量/信息的动态交换实现功能，且自身经历从产生到消亡的生命周期演化。
7.  **环境适应性**: 系统通常在特定的**环境/场景 (上下文/Context)** 中运行。
    *   **操作环境**: 包含不属于系统但确实与系统交互的元素。
    *   **系统边界 (System Boundary)**: 区分系统内部和外部视图。
8.  **质量属性**: 如可维护、可靠、互操作性等。
9.  **系统结构 (System Architecture)**: 系统在其环境中的基本概念或性质，体现在其构成的元素、元素间关系以及其设计和进化的原则中。

## 1.2 模型 (Model)

抽象是我们理解复杂系统的重要手段。
*   **定义**: 现实世界系统的一种抽象。
    *   是在物理世界中可以实现的实体的表示。
    *   是为某一目的而开发的感兴趣系统的抽象。
    *   应该解决特定的利益相关者的需求。
*   **特性**:
    *   **Mapping (映射)**: 是实体的一种映射。
    *   **Reduction (简化)**: 反映了实体的部分特性。
    *   **Pragmatic (实用)**: 模型（模拟）要能完成某些特定的功能，以反应实体的特性。

## 1.3 计算机系统 (Computer System)

**定义**: 自动进行信息存储、处理和交换的系统。

### 关键元素
*   **硬件**: 物理设备（如CPU、内存、存储设备、I/O设备），是系统运行的基础。
*   **软件**: 程序与数据（如操作系统、应用软件），负责控制硬件并实现具体功能。
*   **固件**: 嵌入硬件的低级软件（如BIOS），介于硬件与软件之间，提供基础控制逻辑。

### 计算机系统与其他人工系统的核心区别
在于其**基于信息处理的自动化能力和高度抽象的符号化操作**。将现实问题转化为可计算的符号模型，并依赖硬件系统实现超高速、低误差的信息处理。

### 抽象层次
现代计算机系统采用抽象化、模块化、层次化设计（MBSE: Model-based System Engineering）。
*   **Programs** (Hello World)
*   **Operating Systems** (Device Drivers)
*   **Architecture** (Instructions, Registers)
*   **Micro-architecture** (Datapaths, Controllers)
*   **Logic** (Adders, Memories)
*   **Digital Circuits** (AND/NOT Gates)
*   **Analog Circuits** (Amplifiers, Filters)
*   **Devices** (Transistors, Diodes)
*   **Physics** (Electrons)

---

# 第2部分：从程序员的视角看计算机系统

大多数课程强调抽象（ADT、渐进分析），但**抽象是有局限性的**。在存在Bug、需要性能调优或编写系统软件时，必须理解底层实现。

## 现实 #1: Int/Float 不等价于数学中的整数和实数 (Arithmetic)

计算机系统中的计算是对现实世界计算的模拟，存在**离散性、物理约束、近似性**。

*   **整数 (Int) 并非数学整数**:
    *   Example: $x^2 \ge 0$?
        *   Float: Yes!
        *   Int: `40000 * 40000` -> `1600000000`
        *   Int: `50000 * 50000` -> **-1794967296** (溢出)
    *   属性: 满足交换律、结合律、分配律（环属性），但**不满足序的属性**。
*   **浮点数 (Float) 并非数学实数**:
    *   Example: $(x + y) + z = x + (y + z)$?
        *   Int: Yes!
        *   Float: `(1e20 + -1e20) + 3.14` -> `3.14`
        *   Float: `1e20 + (-1e20 + 3.14)` -> **0** (精度丢失)
    *   属性: 满足序的属性（单调性、符号值），但**违反结合律/分配律**。

## 现实 #2: 需要理解熟悉汇编语言 (Assembly)

虽然很少直接写汇编，但它是理解机器底层执行模型 (Machine-level execution model) 的关键。
*   **用途**:
    *   理解程序在有 Bug 时的行为。
    *   程序性能调优（理解编译器优化）。
    *   实现系统软件（编译器目标代码、OS进程管理）。
    *   创建/对抗恶意软件。
*   **示例**: 使用时间戳计数器 (Time Stamp Counter, `rdtsc`) 测量程序时间。

```c
/* 读取计数器的C代码与内联汇编示例 */
void access_counter(unsigned *hi, unsigned *lo) {
    asm("rdtsc; movl %%edx,%0; movl %%eax,%1"
    : "=r" (*hi), "=r" (*lo)
    :
    : "%edx", "%eax");
}
```

## 现实 #3: 内存至关重要 (Memory Matters)

计算机中随机读写存储器是一种非物理的抽象概念（与现实有差距）。
*   **内存是有界的**: 必须被分配和管理，许多应用受限于内存。
*   **内存性能不一致**: 缓存 (Cache) 和虚拟内存 (Virtual Memory) 极大影响性能。
*   **内存引用错误非常有害**: C/C++ 不提供内存保护（越界、非法指针、malloc/free滥用）。

### 代码安全示例 (Code Security)
FreeBSD `getpeername` 实现中类似的漏洞：`size_t` 与 `int` 类型不匹配导致的缓冲区溢出。

```c
/* 恶意用法示例 */
#define MSIZE 528
void getstuff() {
    char mybuf[MSIZE];
    copy_from_kernel(mybuf, -MSIZE); // 传入负数
    // ...
}

int copy_from_kernel(void *user_dest, int maxlen) {
    // maxlen为负数时，比较操作可能产生非预期结果，导致全量拷贝
    int len = KSIZE < maxlen ? KSIZE : maxlen; 
    memcpy(user_dest, kbuf, len); // memcpy使用size_t (unsigned)，负数变为极大的正数
    return len;
}
```

## 现实 #4: 算法的不同实现，性能差异巨大

*   渐进复杂度分析中的常数因子很重要。
*   必须了解系统才能优化性能（编译器、执行模型、瓶颈识别）。
*   **存储性能示例**: 矩阵拷贝或乘法中，循环嵌套顺序（`ijk` vs `ikj`）导致巨大的性能差异（可达160倍）。
    *   **原因**: 存储按照分层结构组织，性能取决于访问模式（局部性原理）。

## 现实 #5: 计算机不仅仅是计算

*   **I/O系统**: 对程序可靠性和性能至关重要。
*   **网络通信**: 并发操作、不可靠介质、跨平台兼容性。

---

# 第3部分：面向计算机系统的程序优化

## 3.1 软件层面优化
*   **算法与数据结构**: 时间复杂度优化，空间换时间（缓存、预计算），避免冗余（循环展开、查表）。
*   **并发与并行**:
    *   多线程：减少锁竞争（无锁结构、TLS），任务并行（线程池）。
    *   多进程：IPC优化，消息队列。
    *   分布式：MPI, MapReduce。
*   **编译器与代码生成**: 优化选项，内联函数，PGO (Profile-Guided Optimization)。

## 3.2 系统层面优化
*   **操作系统交互**: 系统调用优化，文件系统优化，网络协议优化。
*   **虚拟化与容器化优化**。

## 3.3 硬件层面优化
*   **利用CPU特性**: SIMD指令集，分支预测优化（减少if-else，用位运算/查表）。
*   **利用存储层次**:
    *   数据局部性：优化数组访问顺序。
    *   减少缓存失效：使用结构体数组或数组结构体。
*   **内存管理**:
    *   减少分配/释放：内存池/对象池。
    *   避免碎片：连续内存。
    *   对齐访问。
*   **存储与I/O**: 批量读写，异步I/O (epoll/IOCP/libuv)，高效压缩与序列化。

## 3.4 优化方法论
**测量 (Measure)** → **分析 (Analyze)** → **优化 (Optimize)** → **验证 (Verify)**
*   工具：perf, valgrind。
*   指标：缓存命中率、锁竞争。

---

# 第4部分：课程内容与结构

课程定位：**从编程者的角度 (Programmer-Centric)** 理解计算机系统，为编写更高效、更可靠的程序提供支撑。

## 程序员需掌握的知识体系

1.  **硬件与程序性能优化 (计算)**
    *   处理器体系结构：流水线、超标量、分支预测。
2.  **存储层次与局部性原理 (访存)**
    *   金字塔结构。
    *   利用局部性优化数据布局，利用编译器指令预取。
3.  **并发与并行编程**
    *   多核并行（线程/进程，同步机制）。
    *   异步与向量化（SIMD，异步I/O）。
4.  **编写安全代码**
    *   内存安全（防缓冲区溢出，Stack Canaries）。
    *   输入验证，最小权限原则。
    *   防御性编程。
5.  **系统思维综合应用**
    *   程序生命周期（编译、链接、加载）。
    *   OS与硬件协同（异常控制流、虚拟内存管理）。
    *   性能与安全的权衡。

## 课程章节安排
1.  Introduction (Chap. 1)
2.  **程序结构和运行**:
    *   Information Representing (Chap. 2) - *Bits operations*
    *   Machine Language (Chap. 3) - *Assembly, C control/data structures*
    *   Processor Architecture (Chap. 4)
    *   Code Optimization (Chap. 5)
3.  **在系统上运行**:
    *   The Memory Hierarchy (Chap. 6) - *Cache, Locality*
    *   Linking (Chap. 7) - *Static/Dynamic linking*
    *   Exception Control Flow (Chap. 8) - *Exceptions, Processes, Signals*
    *   Virtual Memory (Chap. 9) - *Address translation, Malloc*
4.  **程序间的交互和通信**:
    *   System-Level I/O (Chap. 10)
    *   Network Programming (Chap. 11)
    *   Concurrent Programming (Chap. 12)

## 实验安排 (Labs)
*   **L1: Data Lab**: 位操作实现基础逻辑/算术功能。
*   **L2: Bomb Lab**: 反汇编与逆向工程（拆除二进制炸弹）。
*   **L3: Buffer Lab**: 利用缓冲区溢出漏洞修改程序行为。
*   **L4: Performance Lab**: 优化核心函数（如卷积/矩阵转置），利用缓存特性。
*   **L5: Malloc Lab**: 实现自己的 malloc/free/realloc，理解内存布局与管理。