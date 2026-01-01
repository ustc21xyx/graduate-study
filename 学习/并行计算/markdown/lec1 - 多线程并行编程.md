# 并行程序设计
**第二章：多线程并行编程**

*   **讲师**：陈俊仕
*   **学期**：2025 Fall
*   **学院**：计算机科学与技术学院

---

# I. Pthreads 介绍

## 1.1 什么是线程？

### 线程的定义
*   **定义**：线程是一个独立的指令流，可由操作系统作为独立单元进行调度。
*   是一个能够独立于主程序运行的“过程”。
*   假设某个程序包含多个过程，这些过程能够被操作系统同时且/或独立地调度运行，这就构成了一个“多线程”程序。

### UNIX 进程 vs 线程

| 特性 | UNIX 进程 | 线程 |
| :--- | :--- | :--- |
| **创建** | 由操作系统创建，需要一定的“开销” | 存在于进程内部，使用进程资源 |
| **包含信息** | **标识信息**：进程ID, 用户ID<br>**环境**：环境变量, 工作目录, 程序指令<br>**CPU状态**：寄存器, 故障信息<br>**内存**：栈, 堆<br>**其它**：文件描述符, 信号动作, 共享库, IPC信息 | **仅保留独立运行的必要资源**：<br>1. 栈指针<br>2. 寄存器<br>3. 调度属性（策略/优先级）<br>4. 待处理和被阻塞的信号集<br>5. 线程特定数据 |
| **调度** | 独立实体 | 只要父进程存在且OS支持，拥有独立控制流 |
| **资源共享** | 进程间通信需特殊机制（IPC） | 可与其他线程共享进程资源 |

### 总结
*   在 UNIX 环境中，线程具有**轻量级**特性（仅复制独立调度所需的必要资源）。
*   **资源共享的含义**：
    *   某个线程对共享系统资源（如关闭文件）的更改会被所有其他线程看到。
    *   具有相同值的两个指针会指向同一数据。
    *   **同步需求**：对相同内存位置的读写操作成为可能，因此需要程序员**显式地**进行同步处理。

## 1.2 什么是 Pthreads？

*   **背景**：历史上硬件供应商各自实现专有线程技术，导致难以编写可移植程序。
*   **标准**：**POSIX Threads** (Pthreads)。
    *   由 IEEE POSIX 1003.1c 标准（1995）规范。
*   **定义**：一组 C 语言编程类型和过程调用集。
*   **实现**：通过 `pthread.h` 头文件/包含文件以及线程库实现。

## 1.3 如何设计多线程程序？

### 适合采用多线程并行的情况
1.  能够被分解为可并发执行的离散独立任务。
2.  可能因 I/O 等待而长时间阻塞。
3.  某些部分消耗大量 CPU 周期而其他部分不消耗。
4.  需要响应异步事件。
5.  部分任务优先级更高（需优先中断处理）。

> **判断标准**：若两个例程能够实时互换、交错和/或重叠执行，它们就适合改造成线程。

### 常见线程程序模型
1.  **管理者/工作者模式 (Manager/Worker)**
    *   单线程管理者将任务分配给其他线程（工作者）。
    *   通常管理者处理所有输入并将任务分派给其他工作线程。
2.  **流水线模式 (Pipeline)**
    *   任务被分解为一系列子操作，每个子操作按顺序但并发地由不同线程处理。
3.  **对等模式 (Peer)**
    *   与管理者/工作者模式类似，但主线程创建其他线程后也会参与工作。

### 线程安全性
*   **定义**：应用程序能够同时执行多个线程而不会破坏共享数据或产生竞争条件。
*   **示例**：多个线程调用同一个修改全局结构的库函数。若该例程未采用同步机制防止数据损坏，则它是**非线程安全**的。

## 1.4 Pthreads 编程接口

Pthreads 库包含的编程接口分类：

1.  **线程管理**
    *   直接操作线程的例程（创建、分离、连接等）。
    *   设置/查询线程属性（可连接性、调度策略等）。
2.  **互斥锁 (Mutex)**
    *   处理互斥锁同步原语的例程（创建、销毁、加锁、解锁）。
    *   设置或修改互斥锁属性。
3.  **条件变量 (Condition Variable)**
    *   用于处理共享互斥锁的线程间通信。
    *   基于指定条件进行创建、销毁、等待和信号通知。
4.  **同步机制**
    *   管理读写锁和屏障的例程。

---

# II. 线程管理

## 2.1 线程创建与销毁

### 创建线程 (`pthread_create`)
```c
#include <pthread.h>

int pthread_create(pthread_t *restrict thread,
                   const pthread_attr_t *restrict attr,
                   void *(*start_routine)(void *),
                   void *restrict arg);
```
*   `thread`：子程序返回的新线程不透明唯一标识符。
*   `attr`：用于设置线程属性的对象（使用 `NULL` 表示默认值）。
*   `start_routine`：线程创建后执行的 C 函数入口。
*   `arg`：传递给启动例程的**单一参数**，必须通过 `(void *)` 形式以引用方式传递（无参数传 `NULL`）。

### 线程属性 (`pthread_attr_`)
通过 `pthread_attr_init` 初始化属性对象，可设置：
*   **分离状态** (`detached` 或 `joinable`)：决定资源回收方式（系统自动 vs 主线程手动 `pthread_join`）。
*   **调度继承权**：继承自父进程还是显式设置。
*   **调度策略及参数**：策略（FIFO, Round-Robin等）及优先级。
*   **栈管理**：栈大小、地址。
*   **栈保护区**：溢出防护大小。

### 线程绑定与调度
*   **调度时机/核心**：Pthreads API **不提供**将线程绑定到特定 CPU/核心的标准例程，也不保证何时调度。
*   **非标准扩展**：
    *   `pthread_setaffinity_np` (非可移植)。
    *   Linux 系统提供 `sched_setaffinity`。

### 线程终止
1.  线程从启动例程正常返回（工作完成）。
2.  线程调用 `pthread_exit`（无论工作是否完成）。
3.  线程被其他线程通过 `pthread_cancel` 取消。
4.  整个进程因调用 `exec()` 或 `exit()` 终止。
    *   **注意**：如果 `main()` 函数率先结束且未显式调用 `pthread_exit`，进程将结束，所有线程也会终止。

### 示例代码：创建线程
```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void *PrintHello(void *threadid) {
    long tid;
    tid = (long)threadid;
    printf("Hello World! It's me, thread #%ld!\n", tid);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    pthread_t threads[5];
    int rc;
    long t;
    for (t = 0; t < 5; t++) {
        printf("In main: creating thread %ld\n", t);
        // 注意：将 t 强制转换为 (void *) 传递
        rc = pthread_create(&threads[t], NULL, PrintHello, (void *)t);
        if (rc) {
            printf("ERROR; return code from pthread_create() is %d\n", rc);
            exit(-1);
        }
    }
    /* Last thing that main() should do */
    pthread_exit(NULL);
}
```

## 2.2 线程参数传递

### 规则
*   线程启动函数仅支持传递**一个** `(void *)` 参数。
*   **传递多个参数**：创建一个包含所有参数的结构体，传递结构体指针。

### 常见错误：传递地址 vs 传递值
**错误做法**（传递循环变量的地址）：
```c
// Race condition! 线程解引用时 t 可能已改变
rc = pthread_create(&threads[t], NULL, PrintHello, (void *)&t); 
```
**现象**：所有线程可能打印相同的 ID（例如最后一个循环值）。

**正确做法**（传递值）：
```c
rc = pthread_create(&threads[t], NULL, PrintHello, (void *)t);
// 在函数内： long my_id = (long)arg;
```
或者使用特定索引的数组地址：`taskids[t] = t; arg = (void *)&taskids[t];`

## 2.3 线程连接与分离

### 连接 (Joining)
*   **API**: `pthread_join(thread_id, &status)`
*   **功能**：阻塞调用线程，直到指定的目标线程终止。
*   **用途**：实现线程同步，获取线程退出状态（通过 `pthread_exit` 返回的值）。
*   **限制**：一个线程只能被连接一次。

### 可连接 vs 分离 (Detached)
*   **Joinable**：只有创建为可连接状态的线程才能被连接。
*   **Detached**：
    *   若线程创建为分离状态，则无法被连接。
    *   可以通过 `pthread_detach(thread_id)` 显式将 Joinable 线程分离。
    *   **不可逆**：无法将已分离的线程恢复为可连接状态。

## 2.4 栈管理

*   **预防栈溢出**：
    *   POSIX 未规定默认栈大小，依赖于实现。
    *   推荐使用 `pthread_attr_setstacksize` 显式分配足够空间。
*   **管理栈地址**：
    *   使用 `pthread_attr_getstackaddr` 和 `pthread_attr_setstackaddr`。

## 2.5 其它接口

*   `pthread_self()`: 返回调用线程的唯一标识符 (ID)。
*   `pthread_equal(t1, t2)`: 比较两个线程 ID 是否相同。
*   `pthread_once(once_control, init_routine)`:
    *   确保初始化例程在进程中**精确执行一次**。
    *   常用于全局初始化。
    *   需配合 `pthread_once_t once_control = PTHREAD_ONCE_INIT;`。

---

# III. 互斥锁变量 (Mutex Variables)

## 3.1 互斥锁介绍
*   **作用**：保护多写操作下的共享数据，实现同步。
*   **机制**：
    *   同一时间只能有一个线程拥有互斥锁。
    *   其他线程尝试加锁会阻塞，直到拥有者解锁。
    *   线程必须“轮流”访问受保护数据。

## 3.2 创建/销毁互斥锁

*   **类型**：`pthread_mutex_t`
*   **初始化**：
    *   **动态**：`pthread_mutex_init(mutex, attr)`
    *   **静态**：`pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;`
*   **属性** (`pthread_mutexattr_`)：
    *   协议 (Protocol)：防止优先级反转。
    *   优先级上限 (Prioceiling)。
    *   进程共享 (Process-shared)。
*   **销毁**：`pthread_mutex_destroy(mutex)`

## 3.3 互斥锁加锁/解锁

| API | 描述 |
| :--- | :--- |
| `pthread_mutex_lock()` | 获取锁。若已被占用，则**阻塞**直到锁释放。 |
| `pthread_mutex_trylock()` | 尝试获取锁。若已被占用，立即返回“忙碌”错误码（非阻塞）。可用于预防死锁。 |
| `pthread_mutex_unlock()` | 释放锁。必须由拥有锁的线程调用。 |

**注意**：如果多个线程更新相同数据，所有线程都必须使用互斥锁，否则数据仍可能损坏。

## 3.4 示例代码：点积计算

```c
// 定义数据结构
typedef struct {
    double *a;
    double *b;
    double sum;
    int veclen;
} DOTDATA;

// 全局变量
DOTDATA dotstr;
pthread_t callThd[NUMTHRDS];
pthread_mutex_t mutexsum;

void *dotprod(void *arg) {
    // ... 计算局部偏移和长度 ...
    // 计算局部和
    for (i = start; i < end; i++) {
        mysum += (x[i] * y[i]);
    }
    
    // 临界区：更新全局和
    pthread_mutex_lock(&mutexsum);
    dotstr.sum += mysum;
    pthread_mutex_unlock(&mutexsum);
    
    pthread_exit((void*)0);
}

int main(...) {
    // 初始化互斥锁
    pthread_mutex_init(&mutexsum, NULL);
    
    // 创建线程
    // ...
    
    // 等待线程
    for(i=0; i<NUMTHRDS; i++) {
        pthread_join(callThd[i], &status);
    }
    
    // 销毁
    pthread_mutex_destroy(&mutexsum);
    // ...
}
```

---

# IV. 条件变量 (Condition Variables)

## 4.1 条件变量概述
*   **定义**：一种特殊的变量，通常与**互斥锁**一起使用。
*   **功能**：允许线程在某个条件成立之前处于等待状态（挂起）。
*   **优势**：避免了线程进行高资源消耗的忙轮询（Busy polling）。
*   **典型应用**：生产者-消费者模型。

## 4.2 创建/销毁条件变量

*   **类型**：`pthread_cond_t`
*   **初始化**：
    *   `pthread_cond_init(cond, attr)`
    *   `PTHREAD_COND_INITIALIZER`
*   **属性**：进程共享特性。
*   **销毁**：`pthread_cond_destroy(cond)`

## 4.3 等待/唤醒条件变量

**关键规则**：
*   `wait` 前必须锁定互斥锁。
*   `signal` 后（通常）需要解锁互斥锁。

| API | 描述 |
| :--- | :--- |
| `pthread_cond_wait(cond, mutex)` | 1. **阻塞**调用线程。<br>2. **自动释放**互斥锁。<br>3. 当被唤醒时，**自动重新锁定**互斥锁。<br>4. 程序员需在操作完成后负责解锁。 |
| `pthread_cond_signal(cond)` | 唤醒等待该条件的一个线程。 |
| `pthread_cond_broadcast(cond)` | 唤醒所有等待该条件的线程。 |

## 4.4 示例代码：计数阈值

**逻辑**：`watch_count` 线程等待 `count` 达到阈值；`inc_count` 线程增加 `count`。

```c
// 增加计数的线程
void *inc_count(void *t) {
    // ...
    pthread_mutex_lock(&count_mutex);
    count++;
    // 检查条件
    if (count == COUNT_LIMIT) {
        // 发送信号
        pthread_cond_signal(&count_threshold_cv);
    }
    pthread_mutex_unlock(&count_mutex);
    // ...
}

// 监视计数的线程
void *watch_count(void *t) {
    // ...
    pthread_mutex_lock(&count_mutex);
    // 使用 while 循环等待（防止虚假唤醒）
    while (count < COUNT_LIMIT) {
        pthread_cond_wait(&count_threshold_cv, &count_mutex);
        // 唤醒后，mutex 已被重新锁定
    }
    // 执行相应工作
    count += 125; 
    pthread_mutex_unlock(&count_mutex);
    // ...
}
```

---

# V. 其它同步与数据接口

| 接口类型 | 类型定义 | 描述 |
| :--- | :--- | :--- |
| **线程特定数据 (TSD)** | `pthread_key_t` | 允许线程为同一个全局键（Key）关联各自独立的局部数据值。无需通过函数参数层层传递。 |
| **屏障 (Barrier)** | `pthread_barrier_t` | 协调多个线程并行执行后的汇合。要求指定数量的线程都到达屏障点 (`wait`) 后，才能继续执行。 |
| **自旋锁 (Spinlock)** | `pthread_spinlock_t` | 类似互斥锁，但当锁被占用时，线程在一个循环中**忙等待**（自旋）而不是睡眠。适用于临界区非常小且阻塞代价高于忙等待的场景。 |

---

# 推荐资料
*   https://missing-semester-cn.github.io/ (计算机教育中缺失的一课 - 中文版)
*   **书籍**: *The Linux Programming Interface* (Michael Kerrisk)
*   **书籍**: *程序员的自我修养——链接、装载与库*