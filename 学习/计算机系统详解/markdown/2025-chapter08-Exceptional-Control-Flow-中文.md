# 计算机系统：异常控制流 (Exceptional Control Flow)

## 链接 (Linking) 回顾

*   **定义**：链接是一种允许程序由多个目标文件构建的技术。
*   **发生时间**：
    *   编译时 (Compile time)：程序被编译时。
    *   加载时 (Load time)：程序被加载到内存时。
    *   运行时 (Run time)：程序正在执行时。
*   **意义**：理解链接有助于避免严重错误，成为更好的程序员。
*   **常见问题**：
    *   通常情况下自动完成。
    *   有时会出现奇怪的错误（如符号解析错误、`.o`/`.a`/`.so` 文件的依赖顺序问题）。
    *   **库打桩 (Interpositioning)**：高级用户可用于在有或无源码的情况下跟踪程序。

### 库打桩 (Interpositioning) 机制
*   **编译时**：对 `malloc/free` 的显式调用被宏扩展为 `mymalloc/myfree`。
*   **链接时**：利用链接器技巧进行特殊名称解析（`malloc` $\rightarrow$ `__wrap_malloc`, `__real_malloc` $\rightarrow$ `malloc`）。
*   **加载/运行时**：
    *   实现自定义版本的 `malloc/free`，利用动态链接以不同名称加载库。
    *   可用于任何动态链接的二进制文件：`env LD_PRELOAD=./mymalloc.so gcc -c int.c`。

---

# 异常控制流 (Exceptional Control Flow, ECF)

## 核心概念
*   **控制流 (Control Flow)**：处理器从启动到关闭，简单地一次读取并执行（解释）一串指令。该序列即为 CPU 的控制流。
    *   *物理控制流*：从外部（体系结构视角）看是串行流。
    *   *内部*：CPU 可能使用并行的乱序执行。
*   **改变控制流的基本机制**：
    *   Jumps (跳转) and branches (分支)。
    *   Call (调用) and return (返回)。
    *   这些机制是对程序状态 (program state) 变化的响应。
*   **ECF 的必要性**：仅靠基本机制不足以构建实用系统，系统需要对系统状态的变化做出响应，例如：
    *   数据从磁盘或网络适配器到达。
    *   指令除以零。
    *   用户在键盘按下 Ctrl-C。
    *   系统定时器到期。

## 异常控制流的层级
1.  **底层机制 (Bottom Layer)**:
    *   **异常 (Exceptions)**：为响应系统事件引发控制流程变更的机制，采用硬件与操作系统软件相结合的方式实现。
2.  **高层机制 (Higher Layer)**:
    *   **进程上下文切换 (Process context switch)**：由操作系统软件和硬件定时器实现。
    *   **信号 (Signals)**：由操作系统软件实现。
    *   **非本地跳转 (Nonlocal jumps)**：`setjmp()` 和 `longjmp()`，由 C 运行时库实现。

---

# 异常 (Exceptions)

异常是为了响应某些事件（如处理器状态的改变）而将控制权转移到操作系统内核 (Kernel)。
*   **内核 (Kernel)**：操作系统的常驻内存部分。
*   **事件示例**：除以 0、算术溢出、缺页故障 (Page Fault)、I/O 请求完成、键入 Ctrl-C。

## 异常处理流程
1.  **Event (事件)** 发生。
2.  控制权通过 **Exception (异常)** 转移到内核。
3.  **Exception Handler (异常处理程序)** 进行处理。
4.  处理结果有三种可能：
    *   返回到 `I_current` (当前指令)。
    *   返回到 `I_next` (下一条指令)。
    *   终止 (Abort) 程序。

## 异常表 (Exception Tables)
*   每种类型的事件都有一个唯一的 **异常号 (Exception number) k**。
*   `k` 是异常表的索引（也称为中断向量）。
*   每次异常 `k` 发生时，调用异常处理程序 `k`。

## 异常分类 (Taxonomy)

| 类别 | 原因 | 行为 | 返回位置 | 类型 |
| :--- | :--- | :--- | :--- | :--- |
| **中断 (Interrupts)** | 来自处理器外部的信号 | 异步 (Asynchronous) | `I_next` (下一条指令) | 异步 |
| **陷阱 (Traps)** | 故意执行的指令 | 同步 (Synchronous) | `I_next` | 同步 |
| **故障 (Faults)** | 潜在可恢复的错误 | 同步 | `I_current` (当前指令) | 同步 |
| **终止 (Aborts)** | 不可恢复的错误 | 同步 | 不返回 (终止程序) | 同步 |

### 1. 异步异常：中断 (Interrupts)
*   由处理器外部事件引起，通过设置处理器的中断引脚 (interrupt pin) 指示。
*   **示例**：
    *   **时钟中断 (Timer interrupt)**：外部定时器芯片每隔几毫秒触发一次，内核借此从用户程序收回控制权。
    *   **I/O 中断**：键盘输入 Ctrl-C、网络包到达、磁盘数据到达。

### 2. 同步异常
由执行指令时发生的事件引起。

#### 陷阱 (Traps)
*   **性质**：故意行为 (Intentional)。
*   **示例**：系统调用 (system calls)、断点 (breakpoint traps)、特殊指令。
*   **系统调用 (System Call)**：
    *   用户程序需通过系统调用向内核请求服务（如读写文件、获取时间、分配内存 `sbrk`、创建进程）。
    *   进程从用户模式 (User mode) 切换到内核模式 (Kernel mode)。
    *   实现：调用 `syscall` 指令。
    *   每个 x86-64 系统调用有唯一 ID（如 `read`=0, `write`=1, `open`=2, `fork`=57, `execve`=59, `_exit`=60, `kill`=62）。
    *   **参数传递**：`%rax` 存放系统调用号，其他参数在 `%rdi`, `%rsi`, `%rdx`, `%r10`, `%r8`, `%r9`。返回值在 `%rax`（负值表示错误 `errno`）。

#### 故障 (Faults)
*   **性质**：非故意但可能可恢复 (Unintentional but possibly recoverable)。
*   **示例**：
    *   **缺页故障 (Page Fault)** (可恢复)：写入内存时该页在磁盘上。内核将页从磁盘拷贝到内存，返回并重新执行指令。
    *   **保护故障 (Protection Faults)** (不可恢复)：如无效内存引用（写只读段），发送 `SIGSEGV` 信号，用户进程以 "segmentation fault" 退出。
    *   浮点异常。

#### 终止 (Aborts)
*   **性质**：非故意且不可恢复 (Unintentional and unrecoverable)。
*   **示例**：非法指令、奇偶校验错误、机器检查 (machine check)。
*   **结果**：终止当前程序。

## 系统调用错误处理
*   错误时通常返回 -1 并设置全局变量 `errno`。
*   **规则**：必须检查每个系统级函数的返回状态（除了 `_exit`, `reboot`, `sync` 等少数 `void` 函数）。
*   **错误报告函数**：可使用 `strerror(errno)` 获取错误描述。
*   **包装函数 (Stevens-style wrappers)**：如 `Fork()`，出错时自动终止程序。注意：并非所有应用都适合出错即终止。

---

# 进程 (Processes)

*   **定义**：一个正在运行的程序的实例。
*   **关键抽象**：
    1.  **逻辑控制流 (Logical control flow)**：通过 **上下文切换 (context switching)** 机制提供，使每个程序看似独占 CPU。
    2.  **私有地址空间 (Private address space)**：通过 **虚拟内存 (virtual memory)** 机制提供，使每个程序看似独占主存。

## 并发进程 (Concurrent Processes)
*   **逻辑控制流**：每个进程都有一个。
*   **并发 (Concurrent)**：如果两个进程的控制流在时间上重叠（覆盖），则称它们并发执行。
*   **顺序 (Sequential)**：否则为顺序执行。
*   **用户视角**：并发进程在物理上时间不相交，但在概念上时间可叠加（看似并行运行）。

## 上下文切换 (Context Switching)
*   进程由共享的、驻留内存的操作系统代码块（**内核 Kernel**）管理。
*   内核不是独立进程，而是作为现有进程的一部分运行。
*   控制流通过上下文切换从一个进程转移到另一个进程。
*   **多处理 (Multiprocessing)**：
    *   **传统**：单处理器交替执行多个进程（多任务），保存非执行进程的寄存器值到内存。
    *   **现代**：多核处理器 (Multicore)，单芯片多 CPU，共享主存，每个核执行独立进程，由内核调度。

## 进程控制 (Process Control)

### 获取进程 ID
*   `pid_t getpid(void)`: 返回当前进程 PID。
*   `pid_t getppid(void)`: 返回父进程 PID。

### 进程状态
从程序员角度：
1.  **Running (运行)**：正在执行或等待被内核调度。
2.  **Blocked / Sleeping (阻塞/睡眠)**：等待外部事件（如 I/O），无法执行。
3.  **Stopped (停止)**：被挂起，直到收到信号 (如 SIGCONT) 前不会被调度。
4.  **Terminated / Zombie (终止/僵尸)**：已永久停止，但父进程尚未回收资源。

### 终止进程
原因：收到终止信号、从 `main` 返回、调用 `exit`。
*   `void exit(int status)`:
    *   以 `status` 退出。正常为 0，错误为非 0。
    *   **只调用一次，从不返回 (never returns)**。

### 创建进程 (Creating Processes)
*   `int fork(void)`:
    *   创建子进程。
    *   **返回两次**：向父进程返回子进程 PID，向子进程返回 0。
    *   **子进程特性**：
        *   与父进程几乎相同（Identical but separate）。
        *   获得父进程虚拟地址空间（数据、代码、堆栈）的**副本**（写时复制 COW）。
        *   获得打开文件描述符的**副本**（共享打开的文件，如 `stdout`）。
        *   拥有**不同**的 PID。
    *   **并发执行**：父子进程执行顺序不确定。

### 进程图 (Process Graphs)
*   用于捕获并发程序语句执行的偏序 (partial ordering)。
*   顶点为语句，边表示 `a -> b` (a 在 b 之前发生)。
*   拓扑排序对应可行的执行总序。

### 回收子进程 (Reaping Child Processes)
*   **僵尸进程 (Zombie)**：进程终止后，仍保留系统资源（如退出状态、OS 表项），直到被父进程回收。
*   **回收**：父进程使用 `wait` 或 `waitpid`。内核在回收后删除僵尸进程。
*   **被遗弃的进程**：如果父进程未回收即终止，孤儿进程由 `init` 进程 (pid == 1) 回收。
*   **waitpid**: `pid_t waitpid(pid_t pid, int *statusp, int options)`
    *   等待指定子进程状态改变。
    *   `pid`: >0 指定 ID，-1 任意子进程，<-1 指定进程组。
    *   `options`: `WNOHANG` (不挂起), `WUNTRACED`, `WCONTINUED`。
    *   `statusp`: 检查退出状态的宏 (`WIFEXITED`, `WEXITSTATUS` 等)。
*   **wait**: `int wait(int *child_status)`
    *   等价于 `waitpid(-1, &status, 0)`。

### execve: 加载并运行程序
*   `int execve(char *filename, char *argv[], char *envp[])`
*   在当前进程中加载并运行可执行文件。
*   **参数**：
    *   `argv`: 参数列表，`argv[0]` 为文件名。
    *   `envp`: 环境变量列表 ("name=value")。
*   **行为**：覆盖代码段、数据段、堆栈。保留 PID 和打开的文件描述符。
*   **调用一次，从不返回 (once, never returns)** (除非出错)。
*   **内存布局**：
    *   释放旧的 `vm_area_struct` 和页表。
    *   创建新的区域：`.text` (代码), `.data` (初始化数据), `.bss` (未初始化数据), 栈, 堆。
    *   栈底包含环境变量字符串和参数字符串。

## Linux 进程层级
*   `init [1]` 是所有进程的祖先。
*   可以使用 `pstree` 命令查看。

## Shell 程序
*   Shell 是代表用户运行程序的应用程序 (sh, csh, bash)。
*   执行流程：读取命令行 $\rightarrow$ `eval` 求值。
*   **简单 Shell 的 `eval` 函数**：
    *   解析命令行。
    *   如果是内置命令 (builtin)，立即执行。
    *   否则，`fork()` 子进程，子进程中调用 `execve()`。
    *   父进程根据是前台还是后台作业决定是否 `waitpid()`。
*   **问题**：后台进程终止后若不回收会变成僵尸进程，导致内存泄漏。需使用 **信号 (Signals)** 解决。

---

# 信号 (Signals)

信号是一种通知进程系统中发生某种类型事件的短消息。
*   类似于异常和中断。
*   ID 为 1-30 的小整数。
*   **常见信号**：
    *   `SIGINT` (2): 键盘中断 (Ctrl-C)，默认终止。
    *   `SIGKILL` (9): 强制终止，**不可忽略或覆盖**。
    *   `SIGSEGV` (11): 段错误，默认终止并 Core Dump。
    *   `SIGALRM` (14): 定时器超时，默认终止。
    *   `SIGCHLD` (17): 子进程停止或终止，默认忽略。

## 信号概念
### 1. 发送信号 (Sending)
内核向目标进程发送（传递）信号，原因可能是：
*   内核检测到系统事件（如除零 `SIGFPE`，子进程终止 `SIGCHLD`）。
*   进程调用 `kill` 系统调用。

### 2. 接收信号 (Receiving)
目标进程被内核强迫对信号做出反应。
*   **反应方式**：
    *   **忽略 (Ignore)**。
    *   **终止 (Terminate)**。
    *   **捕获 (Catch)**：执行用户级函数 **信号处理程序 (signal handler)**。

### 3. 待处理和阻塞 (Pending and Blocked)
*   **Pending (待处理)**：已发送但未被接收。
    *   同类型的 pending 信号**不排队**（最多只能有一个）。
*   **Blocked (阻塞)**：进程可阻塞某些信号的接收。
    *   信号被发送后保持 pending，直到解除阻塞。
*   **位向量**：
    *   内核在进程上下文中维护 `pending` 和 `blocked` 位向量。
    *   `pending`：内核设置/清除。
    *   `blocked`（信号屏蔽字）：用户通过 `sigprocmask` 函数设置。

## 发送信号的方法
*   **进程组 (Process Groups)**：
    *   每个进程属于一个进程组。
    *   `getpgrp()` 获取，`setpgid()` 设置。
    *   Shell 中：一个 Job 对应一个进程组。
*   **键盘**：`Ctrl-C` 发送 `SIGINT` 给前台进程组；`Ctrl-Z` 发送 `SIGTSTP` (挂起)。
*   **命令**：`/bin/kill -9 1234` (发给进程 1234) 或 `/bin/kill -9 -1234` (发给进程组 1234)。
*   **函数**：
    *   `void kill(pid_t pid, int sig)`: 发送信号。
    *   `unsigned int alarm(unsigned int seconds)`: 向自己发送 `SIGALRM`。

## 接收信号的流程
*   时机：内核从异常处理程序返回，准备将控制权传递给进程 `p` 时（从内核态切换到用户态之前）。
*   内核计算 `pnb = pending & ~blocked`。
*   如果 `pnb == 0`：继续执行程序。
*   如果 `pnb != 0`：选择最小非零位 `k`，强制进程接收信号 `k`（触发 action）。重复直到 `pnb` 为空。

## 安装信号处理程序
*   `handler_t *signal(int signum, handler_t *handler)`
    *   `SIG_IGN`: 忽略。
    *   `SIG_DFL`: 恢复默认。
    *   函数地址：安装用户定义的 handler。
*   **可移植性问题**：不同 Unix 版本语义不同（如是否恢复默认动作，是否中断系统调用）。
*   **解决方案**：使用 `sigaction` 函数（允许明确指定语义，如 `SA_RESTART` 重启系统调用）。

## 信号处理程序作为并发流
Handler 与主程序并发运行（虽然在同一进程内）。这会带来竞态条件。

## 安全的信号处理 (Safe Signal Handling)
指导原则：
*   **G0**: 处理程序尽可能简单（如仅设置全局标志）。
*   **G1**: 只调用 **异步信号安全 (async-signal-safe)** 函数。
    *   **安全**：`_exit`, `write`, `wait`, `waitpid`, `sleep`, `kill`。
    *   **不安全**：`printf`, `sprintf`, `malloc`, `exit` (标准 I/O 库和动态内存分配通常使用全局数据结构且不可重入)。
    *   **特例**：`write` 是唯一的异步信号安全输出函数（可使用 CS:APP 的 `sio_puts` 等包装函数）。
*   **G2**: 进入时保存 `errno`，退出时恢复。
*   **G3**: 访问共享全局数据结构时，暂时阻塞所有信号。
*   **G4**: 用 `volatile` 声明全局变量（防止编译器将其缓存在寄存器）。
*   **G5**: 用 `volatile sig_atomic_t` 声明标志变量（保证读写原子性）。

## 阻塞信号
*   **隐式阻塞**：内核自动阻塞当前正在处理的信号类型（Handler 不会被同类信号中断）。
*   **显式阻塞**：`sigprocmask(how, set, oldset)`。
    *   `SIG_BLOCK`, `SIG_UNBLOCK`, `SIG_SETMASK`。
    *   辅助函数：`sigemptyset`, `sigfillset`, `sigaddset`, `sigdelset`, `sigismember`。

## 正确的信号处理示例
*   **问题**：Pending 信号不排队。如果处理期间收到多个同类信号，只能捕获到一个。
*   **解决**：在 `SIGCHLD` 处理程序中，使用 `waitpid` 循环 (`while ((pid = waitpid(-1, NULL, 0)) > 0)`) 回收**所有**已终止的子进程。

## 同步流以避免竞态 (Race Conditions)
*   **Shell 示例中的竞态**：父进程 `addjob` 和子进程终止触发 `deletejob` (在 handler 中) 的顺序不确定。如果在 `addjob` 之前子进程就结束并触发了 handler，会导致作业列表状态错误。
*   **解决**：在 `fork` 之前阻塞 `SIGCHLD`，在 `addjob` 之后解除阻塞。确保父进程在子进程可能终止前已将其添加到列表。

## 显式等待信号
*   **忙等待 (Busy-wait)**：`while (!pid);` (浪费 CPU)。
*   **Pause**：`while (!pid) pause();` (存在竞态：检查和暂停之间可能收到信号)。
*   **Sleep**：`while (!pid) sleep(1);` (太慢)。
*   **Sigsuspend**: `int sigsuspend(const sigset_t *mask)`。
    *   原子操作：暂时替换屏蔽字 $\rightarrow$ 挂起进程 $\rightarrow$ 恢复屏蔽字。
    *   这是等待信号的正确高效方法。

---

# 非本地跳转 (Nonlocal Jumps)

一种强大的用户级机制，用于将控制权转移到任意位置（打破栈规则）。
*   **setjmp(jmp_buf j)**:
    *   在 `j` 中保存当前上下文（寄存器、栈指针、PC）。
    *   调用一次，返回多次（首次返回 0，从 longjmp 返回非 0）。
*   **longjmp(jmp_buf j, int i)**:
    *   从 `j` 中恢复上下文。
    *   跳转到 `setjmp` 的位置，使 `setjmp` 返回 `i`。
    *   调用一次，从不返回。
*   **用途**：
    *   从深层嵌套函数中直接返回（错误恢复）。
    *   重启被信号中断的程序（使用 `sigsetjmp` / `siglongjmp`）。
*   **限制**：只能跳转到已调用但尚未完成（栈帧未被销毁）的函数环境。

---

# 附录：进程与内核组织
*   **Linux 进程虚拟内存**：
    *   用户栈 (User stack) $\rightarrow$ 向下增长。
    *   内存映射区域 (Shared libraries) $\rightarrow$ 向上增长。
    *   运行时堆 (Heap) $\rightarrow$ 向上增长 (`brk`)。
    *   未初始化数据 (.bss)。
    *   初始化数据 (.data)。
    *   程序文本 (.text)。
    *   **内核虚拟内存**（顶部）：包含进程特定数据结构（页表、`task_struct`, `mm_struct`, 内核栈）和内核代码/数据。
*   **上下文**：
    *   **进程上下文**：用户模式和系统调用。
    *   **中断上下文**：处理硬中断和软中断。