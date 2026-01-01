# 并行程序设计：OpenMP 编程（二）

## 1. task 结构

### 1.1 什么是 task（任务）？

**背景：**
对于不规则循环（如 `while` 循环遍历链表），使用 `omp for` 并行化非常困难且实现丑陋（需要先将指针存入数组再并行遍历）。

**OpenMP task 定义：**
*   任务是一段可以独立执行的工作。
*   由用户自己保证不同的任务可以被并行执行。
*   **执行时机：**
    *   任务可以被动态创建、被异步执行。
    *   由 OpenMP 运行时系统决定任务的调度。
    *   在某些时刻（显式或者隐式），任务确保完成。

**语法构造：**

*   **C/C++:**
    ```c
    #pragma omp task [clause[[,] clause]...]
    { structured_block }
    ```
*   **Fortran:**
    ```fortran
    !$omp task [clause[[,] clause]...]
      structured_block
    !$omp end task
    ```

**支持的子句 (Clause)：**
*   数据共享：`private(list)`, `firstprivate(list)`, `shared(list)`, `default(shared | none)`
*   归约：`in_reduction(r-id: list)`
*   控制：`if(expr)`, `mergeable`, `final(expr)`
*   依赖与调度：`depend(dep-type: list)`, `untied`, `priority(value)`, `affinity(list)`

**显式构造任务模式：**
通常结合 `parallel` 和 `single` 使用：
1.  `#pragma omp parallel`：创建工作线程组。
2.  `#pragma omp single`：由某个线程执行 `single` 区域（作为生产者）。
3.  `#pragma omp task`：该线程创建任务（放入任务池）。
4.  其他空闲线程（或原线程）从池中获取并执行任务。
5.  在 `single` 块结束或显式同步点，线程等待任务完成。

**职责分工：**
*   **用户：** 识别程序中相互独立的部分（即任务），使用 `#pragma omp task` 定义。
*   **OpenMP 运行时：** 遇到任务结构时创建新任务；决定由哪个线程何时执行；处理任务的立即执行或延迟执行；通过同步机制确保完成。

### 1.2 任务调度

#### 1.2.1 Tied（绑定）与 Untied（非绑定）

*   **Tied task（绑定任务）**：OpenMP 默认类型。
    *   **定义**：一旦开始执行，必须由同一个线程完成执行。如果任务被挂起，恢复时必须由原线程继续。
    *   **优点**：
        *   确定性：执行行为可预测。
        *   线程局部性：可利用线程本地存储 (TLS)。
        *   缓存友好：数据更可能在同一个 CPU 缓存中。
        *   同步简单：无需复杂的跨线程同步。
    *   **缺点**：
        *   负载均衡受限：不能迁移到空闲线程。
        *   灵活性差：无法动态适应负载变化。

*   **Untied task（非绑定任务）**：
    *   **定义**：执行过程中任务可能在线程间迁移；挂起后可由团队中任意线程恢复执行。
    *   **语法**：`#pragma omp task untied`
    *   **注意**：涉及线程 ID、`threadprivate` 变量、临界区等时有风险；OpenMP 实现未必完全支持。

#### 1.2.2 taskyield

*   **任务调度点 (Task Scheduling Point)**：任务可以被暂停或恢复执行的地方。
    *   **隐式**：任务创建、同步点等。
    *   **显式**：`#pragma omp taskyield` 指令。

### 1.3 任务同步

OpenMP 支持多种隐式或显式的同步方式：

1.  **#pragma omp barrier (隐式或显式)**
    *   **栅栏同步**：当前线程组中任何线程创建的**所有任务**，都保证在屏障退出时已完成。
    *   存在于 `parallel`, `sections`, `for`, `single` 等指令末尾的隐式屏障中。

2.  **#pragma omp taskwait**
    *   **作用**：等待当前任务的**直接子任务**完成，**不包括**所有后代任务（非递归等待）。
    *   包含一个隐式任务调度点。

3.  **#pragma omp taskgroup**
    *   **作用**：等待当前任务块内创建的**所有后代任务**完成。
    *   末尾有任务调度点。
    *   支持归约：`reduction(reduction-identifier: list-items)`。

### 1.4 数据环境

**数据共享子句：**
*   `private(list)`, `firstprivate(list)`, `shared(list)`
*   `default(shared | none)`
    *   `shared`：未显式指定的数据默认为共享。
    *   `none`：编译器强制要求显式指定所有数据属性。

**预确定的数据共享属性：**
*   `threadprivate` 变量：保持 `threadprivate` 属性。
*   动态存储期对象（如 `malloc` 分配）：`shared`。
*   静态数据成员：`shared`。
*   **task 构造内声明的变量**：
    *   静态存储期（`static`）：`shared`。
    *   自动存储期（局部变量）：`private`。

**隐式数据共享规则（重要）：**
1.  共享属性按词法继承（如果在外部上下文中是 shared，则在 task 中也是 shared）。
2.  **其他所有情况下变量均为 firstprivate**（这与 `omp parallel` 默认 shared 不同）。

**示例代码变量值分析：**
```c
int a = 1;
void foo() {
 int b = 2, c = 3;
 #pragma omp parallel private(b)
 {
   int d = 4;
   #pragma omp task
   {
     int e = 5;
     // 变量值分析
   }
 }
}
```
*   `a`: **1** (全局/静态，shared)
*   `b`: **undefined** (parallel 中 private 未初始化)
*   `c`: **3** (firstprivate，隐式规则)
*   `d`: **4** (firstprivate，隐式规则)
*   `e`: **5** (task 内部定义，private)

**任务中的归约 (Reduction)：**

1.  **taskgroup 范围：** 注册归约操作。
    ```c
    #pragma omp taskgroup task_reduction(op: list)
    ```
2.  **task 范围：** 参与归约。
    ```c
    #pragma omp task in_reduction(op: list)
    ```
3.  **task 修饰符 (OpenMP 5.0+)：** 直接在 `parallel` 或 `worksharing` 构造上声明。
    ```c
    #pragma omp parallel reduction(task, op: list)
    ```

### 1.5 编程示例与演进

**目标：** 打印 "A race car" 或 "A car race"，并最大化并行性。

1.  **基础版 (串行)：**
    *   直接 `printf`，顺序执行，无并行。
2.  **#pragma omp parallel (错误)：**
    *   每个线程都执行打印，导致重复输出（如 "A race car A race car" 或交错输出）。
3.  **#pragma omp single (无并行)：**
    *   只由一个线程执行，虽然结果正确，但没有并行性。
4.  **#pragma omp task (正确并行)：**
    ```c
    #pragma omp parallel
    {
      #pragma omp single
      {
        printf("A ");
        #pragma omp task
        { printf("race "); }
        #pragma omp task
        { printf("car "); }
      }
    }
    ```
    *   "A " 由 single 线程打印。
    *   "race " 和 "car " 作为两个独立任务并行执行。

**进阶：添加后缀输出 "is fun to watch"**

*   **问题：** 如果直接加在 `single` 块最后，可能在 task 完成前就打印。
    *   输出可能变成："A is fun to watch race car"（错误顺序）。
*   **解决：使用 #pragma omp taskwait**
    ```c
    #pragma omp single
    {
      printf("A ");
      #pragma omp task
      { printf("race "); }
      #pragma omp task
      { printf("car "); }
      
      #pragma omp taskwait // 显式等待上述任务完成
      
      printf("is fun to watch.");
    }
    ```

**Fibonacci 数列示例 (递归任务)：**
*   每个 `fib(n)` 调用创建两个子任务计算 `fib(n-1)` 和 `fib(n-2)`。
*   **注意点：** 必须使用 `shared(x, y)` 确保父任务能读取子任务写入的结果，或者利用 `taskwait` 后的返回值。
*   **性能问题：** 对小的 `n` 创建任务开销过大（细粒度太细）。

**SAXPY (AX + Y) 示例：**
*   **策略：** 使用循环分块 (Blocking/Tiling)。
*   **实现：** 外层循环按块步进，内层循环处理块内元素。对每个外层块创建一个 `task`。

### 1.6 taskloop 构造

用于并行化循环，自动生成任务。

**语法：**
```c
#pragma omp taskloop [clause...]
for (loops)
```

**关键子句：**
*   `grainsize(grain-size)`：控制每个任务块包含的迭代次数。
    *   块大小范围：`[grain-size, 2 * grain-size)`。
*   `num_tasks(num-tasks)`：指定创建的任务总数。
    *   每个分块至少包含一次迭代。
*   `reduction(r-id: list)`：支持归约。
*   **taskloop simd**：结合 SIMD 向量化。

### 1.7 task 性能调优

#### 1.7.1 if(expr) 子句
*   **作用：** 作为“关闭”机制。当 `expr` 为 `false` 时，降低并行度以减少开销。
*   **非延迟任务 (Undeferred task)：**
    *   当 `if` 为 `false`，当前任务被挂起，新任务立即由当前线程执行。
    *   新任务完成后，原挂起任务恢复。
*   **应用：** Fibonacci 中 `if (n > 30)`，当 n 小于阈值时不再创建新任务，直接串行执行（或执行该任务代码）。

#### 1.7.2 final(expr) 子句
*   **作用：** 适用于嵌套任务/递归。
*   **行为：** 若 `expr` 为 `true`：
    *   新任务正常创建并执行。
    *   但该任务上下文中创建的**所有嵌套任务**（子孙任务）将由同一线程立即执行（强制串行化）。
*   **对比 if：** `if` 影响当前任务是否延迟，`final` 影响子任务是否并行。

#### 1.7.3 mergeable 子句
*   **作用：** 消除对数据共享子句的遵从要求，减少开销。
*   **可合并任务 (Mergeable Task)：** 属于非延迟任务或包含任务。
*   **已合并任务 (Merged Task)：** 数据环境（含 ICV）与父任务保持一致。高性能实现可做到零 OpenMP 开销。

#### 1.7.4 depend(dep-type: list) 子句
*   **作用：** 定义任务间的执行顺序依赖关系（DAG，有向无环图）。
*   **类型：**
    *   `in`: 输入依赖（等待产生该数据的任务完成）。
    *   `out` / `inout`: 输出依赖（后续读取该数据的任务需等待此任务）。
*   **示例：**
    ```c
    #pragma omp task depend(inout: x) // T1 (写 x)
    {...}
    #pragma omp task depend(in: x)    // T2 (读 x，依赖 T1)
    {...}
    #pragma omp task depend(in: x)    // T3 (读 x，依赖 T1)
    {...}
    #pragma omp task depend(inout: x) // T4 (写 x，依赖 T2, T3)
    {...}
    ```
    *   执行流：T1 -> (T2, T3 并行) -> T4。

## 1.8 小结

**OpenMP task 并行适用场景：**

| 应用场景 | 场景示例 |
| :--- | :--- |
| **不规则的问题** | 遍历链表 (Linked Lists)、树、图结构 |
| **带依赖的任务** | 实现 I/O 与计算重叠 (Wavefront 算法等) |
| **递归算法** | 快速排序、归并排序、Fibonacci 等 |
| **任务负载不均匀** | `while` 循环或迭代开销差异大的 `for` 循环 |
| **任务数量动态变化** | 无法预知具体迭代次数的场景 |