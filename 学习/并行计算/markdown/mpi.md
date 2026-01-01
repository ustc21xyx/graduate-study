# 并行程序设计
**第四章：MPI 分布式并行编程**

*   **讲者**：陈俊仕
*   **单位**：中国科学技术大学计算机科学与技术学院
*   **日期**：2025-10-27

---

## 1. MPI 介绍

### 1.1 什么是 MPI？

MPI = Message Passing Interface（消息传递接口）

*   是一个消息传递接口标准，提供一个可移植、高效、灵活的接口库。
*   **针对消息传递并行编程模型**：数据通过每个进程上的协作操作，从一个进程的地址空间移动到另一个进程的地址空间。
*   以语言独立的形式存在，可运行在不同的操作系统和硬件平台上。
*   提供与 C 和 Fortran 语言的绑定。
    *   MPI-3 中移除了 MPI-1 中的 C++ 绑定。
    *   MPI-3 还提供了对 Fortran 2003 和 2008 功能的支持。
*   Python 环境下也可以使用 MPI（mpi4py）。

#### 1.1.1 使用 MPI 的原因

*   **标准化**：MPI 是高性能计算领域唯一可被视为“标准”的消息传递库，几乎所有高性能计算平台都支持该标准。
*   **可移植性**：当您将应用程序移植到支持（且符合）MPI 标准的其他平台时，几乎无需修改源代码。
*   **性能优化空间**：供应商可通过利用原生硬件特性（如互联技术、RMA 等）针对特定硬件优化实现性能，任何实现方案均可自由开发优化算法。
*   **功能性/可用性**：MPI-4 标准定义了超过 430 个函数，大多数 MPI 程序仅需使用十二个或更少的函数即可编写。有多种供应商和公共领域实现版本。

#### 1.1.2 MPI 的版本

*   **MPICH**: [https://www.mpich.org/](https://www.mpich.org/)
    *   由 Argonne 国家实验室与 Mississippi 州立大学联合开发。
    *   是最早的，也是最流行的 MPI 实现。
*   **OpenMPI**: [http://www.open-mpi.org/](http://www.open-mpi.org/)
    *   Stuttgart 大学等开发。
    *   是多个 MPI 开源实现的合并版。
*   **MVAPICH**: [https://mvapich.cse.ohio-state.edu/](https://mvapich.cse.ohio-state.edu/)
    *   Ohio 州立大学开发。
    *   基于 MPICH 发展，强调对各类硬件和网络的个性化支持。
*   **其他商业版**：Huawei MPI，Intel MPI，IBM MPI，Cray MPI，...
*   **ABI 兼容**：由 MPICH 发起，保证各个 MPI 实现底层数据类型上的兼容性。

#### 1.1.3 MPI 编程模型

*   机器由若干可以相互传递消息的**进程**构成。
*   每个进程拥有私有的存储空间，进程间无共享存储。
*   进程间的消息传递采用**显式**的发送/接收机制完成。
*   程序的运行模式主要有**松散同步**和**完全异步**两种。
*   程序往往采用 **SPMD** (Single Program Multiple Data) 方式编写。

#### 1.1.4 基本的 MPI 程序结构

1.  MPI include file
2.  Declarations, prototypes, etc.
3.  Program Begins
    *   Serial code
4.  **Initialize MPI environment** (Parallel code begins)
5.  Do work & make message passing calls
6.  **Terminate MPI environment** (Parallel code ends)
    *   Serial code
7.  Program Ends

#### 1.1.5 语法规范

*   **头文件**：
    *   C: `#include <mpi.h>`
    *   Fortran: `include 'mpif.h'`
*   **函数接口调用格式**：MPI 中的变量、函数、参数等均以 `MPI_` 为前缀。

| 特性 | C Binding | Fortran Binding |
| :--- | :--- | :--- |
| **Format** | `rc = MPI_Xxxx(parameter, ...)` | `CALL MPI_XXXX(parameter, ..., ierr)` |
| **Example** | `rc = MPI_Bsend(&buf, count, type, dest, tag, comm)` | `CALL MPI_BSEND(buf, count, type, dest, tag, comm, ierr)` |
| **Error code** | Returned as "rc" parameter, `MPI_SUCCESS` if successful | Returned as "ierr" parameter, `MPI_SUCCESS` if successful |

### 1.2 一个简单的 MPI 例子

**示例 1：Hello, World! (C语言)**

```c
#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv) {
    int rank, n_ranks;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &n_ranks);

    printf("Hello World! I'm rank %d\n", rank);
    if (rank == 0)
        printf("Total no. of ranks = %d\n", n_ranks);

    return MPI_Finalize();
}
```

**编译与运行 (Shell)**

```sh
$ mpicc mpi_hello.c
$ mpirun -n 4 ./a.out
Hello World! I'm rank 0
Total no. of ranks = 4
Hello World! I'm rank 3
Hello World! I'm rank 2
Hello World! I'm rank 1
```

**Fortran 版本**

```fortran
program hello
    implicit none
    include "mpif.h"
    integer rank, n_ranks, ierr
    call MPI_Init(ierr)
    call MPI_Comm_rank(MPI_COMM_WORLD, rank, ierr)
    call MPI_Comm_size(MPI_COMM_WORLD, n_ranks, ierr)
    write(6,*) "Hello World! I'm rank ", rank
    if (rank == 0) then
        write(6,*) "Total no. of ranks = ", n_ranks
    end if
    call MPI_Finalize(ierr)
end
```

**Python 版本 (使用 mpi4py)**

```python
from mpi4py import MPI

rank = MPI.COMM_WORLD.Get_rank()
n_ranks = MPI.COMM_WORLD.Get_size()

print("Hello World! I'm rank", rank)
if rank == 0:
    print("Total no. of ranks =", n_ranks)
```

### 1.3 6 个基本函数组成的 MPI 子集

只需要 6 个函数就可以完成所有 MPI 功能：

| 函数 | 功能 |
| :--- | :--- |
| `MPI_Init` | 初始化 MPI |
| `MPI_Finalize` | 结束 MPI |
| `MPI_Comm_rank` | 获取通信域内的进程编号 |
| `MPI_Comm_size` | 获取通信域内的进程总数 |
| `MPI_Send` | 发送消息 |
| `MPI_Recv` | 接收消息 |

**示例 2：基本的消息发送与接收**

```c
int main(int argc, char *argv[]) {
    int number, world_rank, world_size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    if (world_rank == 0) {
        number = -1;
        MPI_Send(&number, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
    } else if (world_rank == 1) {
        MPI_Recv(&number, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 1 received number %d from process 0\n", number);
    }
    return MPI_Finalize();
}
```

**函数详解：**

*   **MPI 初始化**：通过 `MPI_Init` 函数进入 MPI 环境并完成所有的初始化工作。
    ```c
    int MPI_Init(int *argc, char*** argv)
    ```
*   **MPI 结束**：通过 `MPI_Finalize` 函数从 MPI 环境中退出。
    ```c
    int MPI_Finalize(void)
    ```
*   **获取进程的编号**：调用 `MPI_Comm_rank` 函数获得当前进程在指定通信域中的编号，将自身与其他程序区分。
    ```c
    int MPI_Comm_rank(MPI_Comm comm, int *rank)
    ```
*   **获取指定通信域的进程数**：调用 `MPI_Comm_size` 函数获取指定通信域的进程个数，确定自身完成任务比例。
    ```c
    int MPI_Comm_size(MPI_Comm comm, int *size)
    ```
*   **消息发送**：`MPI_Send` 函数用于发送一个消息到目标进程。
    ```c
    int MPI_Send(void *buf, int count, MPI_Datatype datatype, int dest, int tag, MPI_Comm comm)
    ```
*   **消息接收**：`MPI_Recv` 函数用于从指定进程接收一个消息。
    ```c
    int MPI_Recv(void *buf, int count, MPI_Datatype datatype, int source, int tag, MPI_Comm comm, MPI_Status *status)
    ```

**示例 3：Ping-Pong 程序**

```c
int ping_pong_count = 0;
int partner_rank = (world_rank + 1) % 2;
while (ping_pong_count < PING_PONG_LIMIT) {
    if (world_rank == ping_pong_count % 2) {
        ping_pong_count++;
        MPI_Send(&ping_pong_count, 1, MPI_INT, partner_rank, 0, MPI_COMM_WORLD);
        printf("%d sent and incremented ping_pong_count %d to %d\n", world_rank, ping_pong_count, partner_rank);
    } else {
        MPI_Recv(&ping_pong_count, 1, MPI_INT, partner_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("%d received ping_pong_count %d from %d\n", world_rank, ping_pong_count, partner_rank);
    }
}
```

**示例 4：Ring 程序**

```c
int token;
if (world_rank != 0) {
    MPI_Recv(&token, 1, MPI_INT, world_rank - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    printf("Process %d received token %d from process %d\n", world_rank, token, world_rank - 1);
} else { token = -1; }

MPI_Send(&token, 1, MPI_INT, (world_rank + 1) % world_size, 0, MPI_COMM_WORLD);

if (world_rank == 0) {
    // Now process 0 can receive from the last process.
    MPI_Recv(&token, 1, MPI_INT, world_size - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    printf("Process %d received token %d from process %d\n", world_rank, token, world_size - 1);
}
```

---

## 2. MPI 消息

### 2.1 什么是消息？

*   一个消息好比一封信：
    *   消息的内容即信的内容，称为**消息缓冲 (Message Buffer)**。
    *   消息的接收/发送者即信的地址，称为**消息信封 (Message Envelope)**。
*   **消息缓冲**由三元组 `<起始地址, 数据个数, 数据类型>` 标识。
*   **消息信封**由三元组 `<源/目标进程, 消息标签, 通信域>` 标识。
*   三元组的方式使得 MPI 可以表达更为丰富的信息，功能更强大。

### 2.2 数据类型

MPI 的消息类型分为两种：(1) 预定义类型; (2) 派生数据类型。

#### 2.2.1 预定义数据类型

*   MPI 支持异构计算（不同生产厂商、不同操作系统的计算机系统）。
*   MPI 通过提供预定义数据类型来解决异构计算中的互操作性问题，建立它与具体语言的对应关系。

| C Data Types | Fortran Data Types |
| :--- | :--- |
| `MPI_CHAR` (char) | `MPI_CHARACTER` (CHARACTER) |
| `MPI_INT` (int) | `MPI_INTEGER` (INTEGER) |
| `MPI_FLOAT` (float) | `MPI_REAL` / `MPI_REAL2` / `MPI_REAL4` / `MPI_REAL8` |
| `MPI_DOUBLE` (double) | `MPI_DOUBLE_PRECISION` (double precision) |
| `MPI_BYTE` | `MPI_BYTE` |
| `MPI_PACKED` | `MPI_PACKED` |

*   **MPI_BYTE**：表示一个字节，所有的计算系统中一个字节都代表 8 个二进制位。
*   **MPI_PACKED**：预定义数据类型被用来实现传输地址空间不连续的数据项。
    *   **消息打包**：`MPI_Pack(...)`
    *   **消息拆包**：`MPI_Unpack(...)`

**示例 5：消息打包与解包**
```c
int packsize, position; int a; double b; char packbuf[100];
if (rank == 0) {
    packsize = 0;
    MPI_Pack(&a, 1, MPI_INT, packbuf, 100, &packsize, comm);
    MPI_Pack(&b, 1, MPI_DOUBLE, packbuf, 100, &packsize, comm);
    MPI_Send(&packsize, 1, MPI_INT, 1, 99, comm);
    MPI_Send(&packbuf, packsize, MPI_PACKED, 1, 99, comm);
} else if (rank == 1) {
    MPI_Recv(&packsize, 1, MPI_INT, 0, 99, comm, MPI_STATUS_IGNORE);
    MPI_Recv(&packbuf, packsize, MPI_PACKED, 0, 99, comm, MPI_STATUS_IGNORE);
    position = 0;
    MPI_Unpack(packbuf, packsize, &position, &a, 1, MPI_INT, comm);
    MPI_Unpack(packbuf, packsize, &position, &b, 1, MPI_DOUBLE, comm);
}
```

#### 2.2.2 派生数据类型

*   MPI 引入派生数据类型来定义由**数据类型不同**且**地址空间不连续**的数据项组成的消息。
*   可以用类型图描述：`{<基类型 0, 偏移 0>，···，<基类型 n-1, 偏移 n-1>}`。支持嵌套定义。
*   **构造函数 (Constructor Function)**：

| 函数名 | 含义 |
| :--- | :--- |
| `MPI_Type_contiguous` | 定义由相同数据类型的元素组成的类型 |
| `MPI_Type_vector` | 定义由成块的元素组成的类型，块之间具有相同间隔 |
| `MPI_Type_indexed` | 定义由成块的元素组成的类型，块长度和偏移由参数指定 |
| `MPI_Type_struct` | 定义由不同数据类型的元素组成的类型 |
| `MPI_Type_commit` | 提交一个派生数据类型 |
| `MPI_Type_free` | 释放一个派生数据类型 |

**示例代码：**
1.  **MPI_Type_contiguous**: 连续的元素。
    ```c
    MPI_Type_contiguous(count, MPI_FLOAT, &rowtype);
    ```
2.  **MPI_Type_vector**: 带有跨度(stride)的块(block)。
    ```c
    MPI_Type_vector(count, blocklength, stride, oldtype, &newtype);
    ```
3.  **MPI_Type_indexed**: 块长度和偏移量不规则。
    ```c
    MPI_Type_indexed(count, blocklengths, displacements, MPI_FLOAT, &indextype);
    ```
4.  **MPI_Type_struct**: 结构体，不同类型和偏移。
    ```c
    MPI_Type_struct(count, array_of_blocklengths, array_of_displacements, array_of_types, newtype);
    ```

### 2.3 消息标签

*   **作用**：区分连续发送给同一个接收者的相同类型消息。
*   添加标签使得服务进程可以对两个不同的用户进程分别处理，提高灵活性。
*   支持通配符 `MPI_Any_tag` 和 `MPI_Any_source`。

### 2.4 通信域

*   **通信域 (Communicator)**：定义可相互通信的进程集合。包括**进程组 (Process Group)** 和 **通信上下文 (Communication Context)**。
*   分为**组内通信域**和**组间通信域**。
*   `MPI_COMM_WORLD` 是预定义的通信器，包含所有 MPI 进程。

#### 2.4.1 进程组

*   进程的有限、有序集。
*   相关函数：
    *   `MPI_Comm_size(comm, &size)`: 获取进程数。
    *   `MPI_Comm_rank(comm, &rank)`: 获取进程编号。
*   **组操作函数**：`MPI_Comm_group`, `MPI_Group_compare`, `MPI_Group_union`, `MPI_Group_intersection`, `MPI_Group_incl`, `MPI_Group_excl`, `MPI_Comm_create_group`.

#### 2.4.2 通信域管理函数

| 函数名 | 含义 |
| :--- | :--- |
| `MPI_Comm_compare` | 比较两个通信域 |
| `MPI_Comm_dup` | 复制通信域（相同进程组，不同上下文，用于库开发） |
| `MPI_Comm_create` | 根据进程组创建新通信域 |
| `MPI_Comm_split` | 划分通信域（根据 Color 和 Key） |
| `MPI_Comm_free` | 释放通信域 |

**示例：通信域划分 (`MPI_Comm_split`)**
```c
int color = world_rank / 4; // 根据行确定颜色
MPI_Comm row_comm;
MPI_Comm_split(MPI_COMM_WORLD, color, world_rank, &row_comm);
```

#### 2.4.3 组间通信域

*   连接两个进程组（本地进程组和远程进程组）。
*   函数：`MPI_Comm_test_inter`, `MPI_Comm_remote_size`, `MPI_Comm_remote_group`, `MPI_Intercomm_create`, `MPI_Intercomm_merge`。

### 2.5 消息状态

*   `MPI_Status` 存放接收消息的状态信息：
    *   `MPI_SOURCE`: 源进程标识
    *   `MPI_TAG`: 消息标签
    *   `MPI_ERROR`: 错误状态
    *   通过 `MPI_Get_count` 获取数据项个数。
*   **用途**：
    1.  服务进程通过 `Status.MPI_Tag` 区分服务类型。
    2.  使用 `MPI_Probe` 在接收前查询消息大小，实现动态接收。

---

## 3. 点对点通信

### 3.1 引言

*   MPI 提供**阻塞**和**非阻塞**两种通信机制。
*   支持多种通信模式。

### 3.2 通信模式

指的是缓冲管理以及发送方和接收方之间的同步方式。

1.  **同步 (Synchronous) 通信模式** (`MPI_Ssend`)
    *   只有相应的接收过程已经启动，发送过程才正确返回。
    *   安全，不依赖系统缓冲。
2.  **缓冲 (Buffered) 通信模式** (`MPI_Bsend`)
    *   发送不管接收是否启动都可执行。
    *   数据拷贝到用户提供的临时缓冲区 (`MPI_Buffer_attach`).
3.  **就绪 (Ready) 通信模式** (`MPI_Rsend`)
    *   发送时接收操作**必须**已经启动，否则出错。
4.  **标准 (Standard) 通信模式** (`MPI_Send`)
    *   实现决定（短消息缓冲，长消息同步）。

**阻塞与非阻塞的区别**：
*   主要在于返回后的**资源可用性**。
*   **阻塞**：返回意味着操作完成，缓冲区可用。
*   **非阻塞**：返回不代表操作完成，需配合 `Wait` 或 `Test`。

| MPI 原语 | 阻塞 | 非阻塞 |
| :--- | :--- | :--- |
| Standard Send | `MPI_Send` | `MPI_Isend` |
| Synchronous Send | `MPI_Ssend` | `MPI_Issend` |
| Buffered Send | `MPI_Bsend` | `MPI_Ibsend` |
| Ready Send | `MPI_Rsend` | `MPI_Irsend` |
| Receive | `MPI_Recv` | `MPI_Irecv` |
| Completion Check | `MPI_Wait` | `MPI_Test` |

### 3.3 非阻塞通信

*   目的：使计算与通信重叠，提高效率。
*   **常用技术**：双缓冲 (Double Buffering)。
*   **状态检测**：
    *   `MPI_Test`: 立即返回，`flag=0` 表示未结束。
    *   `MPI_Wait`: 阻塞直到通信结束。
    *   多请求检测：`MPI_Waitall`, `MPI_Testall`, `MPI_Waitany`, `MPI_Testany`.
*   **警告**：非阻塞通信未结束之前，小心使用缓冲中的数据！

### 3.4 死锁 (Deadlock)

*   原因：循环等待（例如两个进程同时发起阻塞发送，且没有缓冲区）。
*   **解决方案**：
    1.  改变消息接收顺序。
    2.  使用 `MPI_Sendrecv`（用于链/环移位操作）。
    3.  使用非阻塞发送 (`MPI_Isend`) 或非阻塞接收 (`MPI_Irecv`)。

---

## 4. 集合通信

### 4.1 引言

*   **定义**：一个进程组中的所有进程都参加的全局通信操作。
*   **功能**：通信、聚集、同步。

### 4.2 同步

*   **路障同步**：`MPI_Barrier(Comm)`。
*   所有进程调用并阻塞，直到组内所有进程都到达该点。

### 4.3 通信

| 类型 | 函数名 | 含义 |
| :--- | :--- | :--- |
| **一对多** | `MPI_Bcast` | 广播同样的内容 (Root -> All) |
| | `MPI_Scatter` | 散播不同的消息 (Root -> All) |
| **多对一** | `MPI_Gather` | 收集各个进程的消息 (All -> Root) |
| | `MPI_Reduce` | 归约 (All -> Root with Operation) |
| **多对多** | `MPI_Allgather` | 全局收集 (All -> All) |
| | `MPI_Alltoall` | 全局交换 (All -> All, Transpose) |
| | `MPI_Allreduce` | 全局归约 (Reduce + Bcast) |
| | `MPI_Scan` | 扫描 (Prefix Reduction) |

*   **广播 (Bcast)**: Root 发送相同消息。三元组对 Root 既是发送也是接收缓冲。
*   **收集 (Gather)**: Root 接收并拼接消息（按 rank 排序）。
*   **散播 (Scatter)**: Gather 的逆操作。Root 发送缓冲中的 n 个消息分发给各进程。
*   **全局收集 (Allgather)**: 相当于每个进程都做一次 Gather。
*   **全局交换 (Alltoall)**: 每个进程向所有进程发送不同数据（相当于矩阵转置）。

### 4.4 聚合

*   在通信的同时完成计算。
*   **归约 (Reduce)**:
    *   `MPI_Reduce`, `MPI_Allreduce`.
    *   操作由 `Op` 定义（如 `MPI_SUM`, `MPI_MAX` 等）。
    *   支持向量归约。
*   **自定义归约操作**：
    *   `MPI_Op_create` 创建。
    *   用户函数原型：`void func(void *invec, void *inoutvec, int *len, MPI_Datatype *datatype)`。
    *   示例：复数乘法、矩阵乘法。
*   **扫描 (Scan)**:
    *   特殊的归约。进程 `i` 得到进程 `0` 到 `i` 的归约结果（前缀和）。

### 4.5 小结 (集合通信特点)

*   所有进程必须调用。
*   除 Barrier 外，通常类似阻塞模式。
*   同步性取决于实现。
*   Count 和 Datatype 必须兼容。
*   **没有消息标签**。

---

## 5. MPI 扩展

### 5.1 引言

*   MPI-2 (1997) 引入新特性。

### 5.2 动态进程

*   允许运行时增加和删除进程。
*   支持 Client/Server 和 Process farm 模式。
*   支持容错。
*   关键函数：`MPI_Comm_spawn`.

### 5.3 远程存储访问 (RMA)

*   直接对非本地存储空间进行访问（单边通信）。
*   操作：
    *   **Remote write**: `MPI_Put`
    *   **Remote read**: `MPI_Get`
    *   **Remote update**: `MPI_Accumulate`
    *   **Atomic swap**: `MPI_Compare_and_swap`

### 5.4 并行文件 I/O

*   MPI-2 提供了并行 I/O 的标准接口（MPI-IO）。

---

## 6. 小结

*   介绍了 MPI 标准、基本函数子集。
*   详细讲解了 MPI 消息结构、通信域、点对点通信（阻塞/非阻塞、通信模式）、集合通信。
*   简述了 MPI-2 的扩展功能（动态进程、RMA、并行 I/O）。