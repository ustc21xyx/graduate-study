# Computer Systems: A Programmer’s Perspective (计算机系统)

**讲师**: 周学海 (中国科学技术大学)

---

# Machine Programming I: Basics (机器级编程 I：基础)

## 抽象层次 (Levels of Abstraction)
*   **C 程序员视角 (高级语言机)**
    *   **结构抽象**: 计算设备、存储设备、I/O设备。存储抽象：有结构的存储。
    *   **行为抽象**: 计算、访存、通信（传输）、控制。
*   **汇编程序员视角 (机器语言机)**
    *   **CPU**:
        *   **PC (Program Counter)**: 程序计数器 (IA32中称`%eip`, x86-64中称`%rip`)，指向下一条指令地址。
        *   **Register file**: 寄存器堆，频繁使用的程序数据。
        *   **Condition codes**: 条件码，存储最近算术运算的状态信息，用于条件分支。
    *   **Memory**: 字节寻址数组，包含代码、用户数据、(部分)操作系统数据、栈。
*   **硬件设计者视角**: 门电路、时钟、电路布局等。

## 定义 (Definitions)
*   **Architecture (ISA: 指令集架构)**: 程序员/编译器可见的计算机功能属性（如指令集规范、寄存器）。
*   **Microarchitecture (微架构)**: 架构的具体硬件实现（如缓存大小、核心频率）。
*   **代码形式**:
    *   **Machine Code (机器码)**: 处理器执行的字节级程序。
    *   **Assembly Code (汇编代码)**: 机器码的文本表示。
*   **著名 ISA**: Intel x86 (IA32, x86-64), ARM, RISC-V, LoongArch (龙芯)。

## 汇编特征：数据类型 (Data Types)
*   **整型**: 1, 2, 4, 8 字节 (Data values, Addresses)。
*   **浮点型**: 4, 8, 10 字节。
*   **SIMD 向量**: 8, 16, 32, 64 字节。
*   **Code**: 字节序列编码。
*   **无聚合类型**: 数组或结构体只是内存中连续分配的字节。

## x86-64 整数寄存器 (Integer Registers)
共16个64位通用寄存器，可访问低位部分（4字节、2字节、1字节）。

| 64位 | 32位 | 用途/说明 |
| :--- | :--- | :--- |
| `%rax` | `%eax` | 返回值 / 累加器 |
| `%rbx` | `%ebx` | 被调用者保存 |
| `%rcx` | `%ecx` | 第4个参数 |
| `%rdx` | `%edx` | 第3个参数 |
| `%rsi` | `%esi` | 第2个参数 |
| `%rdi` | `%edi` | 第1个参数 |
| `%rsp` | `%esp` | **栈指针 (Stack Pointer)** |
| `%rbp` | `%ebp` | 基址指针 / 被调用者保存 |
| `%r8` - `%r15` | `%r8d` - `%r15d` | 通用寄存器 (r8-r9用于参数5-6) |

## 操作概览 (Operations)
*   **数据传送类**: 内存与寄存器间传输。
*   **算术运算类**: 算术/逻辑运算。
*   **程序控制类**: 跳转、分支、调用。

## 数据移动 (Moving Data)
指令：`movq Source, Dest`

### 操作数类型 (Operand Types)
1.  **Immediate (立即数)**: 常数，以 `$` 开头。如 `$0x400`, `$-533`。
2.  **Register (寄存器)**: 16个寄存器之一。如 `%rax`, `%r13`。(`%rsp` 有特殊用途)。
3.  **Memory (内存)**: 寄存器给出的地址处的8个连续字节。如 `(%rax)`。

### `movq` 操作数组合
| Source | Dest | 示例 | C 语言类比 |
| :--- | :--- | :--- | :--- |
| Imm | Reg | `movq $0x4, %rax` | `temp = 0x4;` |
| Imm | Mem | `movq $-147, (%rax)` | `*p = -147;` |
| Reg | Reg | `movq %rax, %rdx` | `temp2 = temp1;` |
| Reg | Mem | `movq %rax, (%rdx)` | `*p = temp;` |
| Mem | Reg | `movq (%rax), %rdx` | `temp = *p;` |

*注意: 不能单条指令完成内存到内存 (Mem-Mem) 的传输。*

## 内存寻址方式 (Memory Addressing Modes)
一般形式: **D(Rb, Ri, S)**
*   **计算公式**: $Mem[Reg[Rb] + S \times Reg[Ri] + D]$
*   **D**: 常数位移 (Displacement)。
*   **Rb**: 基址寄存器 (Base register)。
*   **Ri**: 变址寄存器 (Index register, 除 `%rsp` 外)。
*   **S**: 比例因子 (Scale, 仅限 1, 2, 4, 8)。

**特殊情况**:
*   `(Rb)`: $Mem[Reg[Rb]]$ (指针解引用)
*   `D(Rb)`: $Mem[Reg[Rb] + D]$
*   `(Rb, Ri)`: $Mem[Reg[Rb] + Reg[Ri]]$

## 地址计算指令 (Address Computation Instruction)
**`leaq Src, Dst`** (Load Effective Address)
*   **功能**: 计算有效地址，写入目的寄存器。**不访问内存**。
*   **用途**:
    1.  计算地址 (如 `p = &x[i]`)。
    2.  执行形如 $x + k \times y$ 的算术运算 (k=1,2,4,8)。

## 算术与逻辑运算 (Arithmetic & Logical Operations)

### 双操作数指令
| 格式 | 计算 | 说明 |
| :--- | :--- | :--- |
| `addq Src, Dest` | $Dest = Dest + Src$ | |
| `subq Src, Dest` | $Dest = Dest - Src$ | |
| `imulq Src, Dest` | $Dest = Dest \times Src$ | 截断高位，保留低64位 |
| `salq Src, Dest` | $Dest = Dest \ll Src$ | 左移 (同 `shlq`) |
| `sarq Src, Dest` | $Dest = Dest \gg Src$ | 算术右移 (补符号位) |
| `shrq Src, Dest` | $Dest = Dest \gg Src$ | 逻辑右移 (补0) |
| `xorq Src, Dest` | $Dest = Dest \oplus Src$ | 异或 |
| `andq Src, Dest` | $Dest = Dest \& Src$ | 与 |
| `orq Src, Dest` | $Dest = Dest \mid Src$ | 或 |

*注：有符号和无符号整数的算术运算指令通常不区分 (除了右移)。*

### 单操作数指令
*   `incq Dest`: $Dest = Dest + 1$
*   `decq Dest`: $Dest = Dest - 1$
*   `negq Dest`: $Dest = -Dest$
*   `notq Dest`: $Dest = \sim Dest$

## 编译过程 (Converting C to Object Code)
1.  **Compiler (gcc -S)**: C (.c) -> Assembly (.s)
2.  **Assembler (gcc/as)**: Assembly (.s) -> Object (.o, 机器码)
3.  **Linker (gcc/ld)**: Object (.o) + Libraries (.a) -> Executable (可执行文件)

*   **反汇编器 (Disassembler)**: `objdump -d` 或 `gdb`。将机器码转回汇编代码。

---

# Machine Programming II: Control (机器级编程 II：控制)

## 条件码 (Condition Codes)
存储在 **RFLAGS** 寄存器中，由算术运算隐式设置或由比较指令显式设置。
*   **CF (Carry Flag)**: 进位标志 (无符号溢出)。
*   **ZF (Zero Flag)**: 零标志 (结果为0)。
*   **SF (Sign Flag)**: 符号标志 (结果为负)。
*   **OF (Overflow Flag)**: 溢出标志 (有符号溢出)。

*注意: `leaq` 指令不改变条件码。*

### 显式设置指令
*   **`cmpq Src2, Src1`**: 计算 `Src1 - Src2`，不保存结果，只设置标志位。
*   **`testq Src2, Src1`**: 计算 `Src1 & Src2`，不保存结果，只设置标志位 (常用于检测是否为0: `testq %rax, %rax`)。

### 显式读取 (Set 指令)
**`setX Dest`**: 根据条件码组合，将 Dest 的**低位字节**设置为 0 或 1 (不改变其余字节)。
*   `sete`/`setz`: 相等/零 (ZF)
*   `setne`/`setnz`: 不相等/非零 (~ZF)
*   `sets`: 负数 (SF)
*   `setg`: 大于 (有符号)
*   `setl`: 小于 (有符号)
*   `seta`: 高于 (无符号)
*   `setb`: 低于 (无符号)

## 跳转指令 (Jumping)
**`jX Label`**: 根据条件码跳转到代码不同部分。
*   `jmp`: 无条件跳转。
*   `je` / `jne`: 相等 / 不相等。
*   `js` / `jns`: 负数 / 非负。
*   `jg` / `jge`: 大于 / 大于等于 (有符号)。
*   `jl` / `jle`: 小于 / 小于等于 (有符号)。
*   `ja` / `jb`: 高于 / 低于 (无符号)。

## 循环 (Loops)
汇编中使用条件测试和跳转组合来实现循环 (由 GOTO 构成)。
1.  **Do-While**: 先执行 Body，再判断 Test。
2.  **While**:
    *   **Jump-to-middle**: 先跳转到 Test，满足则执行 Body 并再次跳转到 Test。
    *   **Guarded-do**: 先检测初始条件，若不满足跳过；否则转换为 Do-While 结构。
3.  **For**: 转换为 While 循环处理 (Init -> Test -> Body -> Update)。

## 条件传送 (Conditional Moves)
指令: **`cmovX Src, Dest`**
*   **逻辑**: `if (Test) Dest <- Src`
*   **优势**: 避免分支预测错误造成的流水线惩罚。
*   **劣势**: 两个分支的表达式都会被计算。不适用于：
    1.  计算代价高昂。
    2.  有副作用 (Side effects)。
    3.  可能导致非法操作 (如空指针解引用)。

## Switch 语句
*   使用 **跳转表 (Jump Table)** 实现，适用于 Case 值密集的情况。
*   跳转表是一个代码地址数组。
*   汇编实现: `jmp *.L4(,%rdi,8)` (间接跳转)。

---

# Machine Programming III: Procedures (机器级编程 III：过程)

## 栈结构 (Stack Structure)
*   向低地址增长。
*   **`%rsp`**: 栈指针，指向栈顶元素。
*   **`pushq Src`**: `%rsp` 减 8，将 Src 写入 `(%rsp)`。
*   **`popq Dest`**: 读 `(%rsp)` 到 Dest，`%rsp` 加 8。

## 调用约定 (Calling Conventions)

### 控制转移
*   **`call Label`**: 将返回地址 (下一条指令地址) 压栈，跳转到 Label。
*   **`ret`**: 从栈弹出返回地址，跳转到该地址。

### 数据传递 (Passing Data)
*   **前 6 个整数/指针参数**通过寄存器传递：
    1. `%rdi`
    2. `%rsi`
    3. `%rdx`
    4. `%rcx`
    5. `%r8`
    6. `%r9`
*   **返回值**: `%rax`。
*   超过 6 个的参数通过**栈**传递 (Argument 7, 8... 位于栈顶上方)。

### 寄存器保存约定
*   **Caller Saved (调用者保存)**: `%rax`, `%rdi` - `%r9`, `%r10`, `%r11`。调用者如果想在调用后使用这些值，必须在调用前保存。
*   **Callee Saved (被调用者保存)**: `%rbx`, `%rbp`, `%r12` - `%r15`。被调用者如果使用这些寄存器，必须先保存（push），返回前恢复（pop）。`%rsp` 也是被调用者保存（实际上由栈帧管理自动维护）。

## 栈帧 (Stack Frames)
以 Frame 为单位管理。
*   **内容**: 返回地址、保存的寄存器、局部变量 (寄存器放不下时)、参数构造区 (调用其他函数时)。
*   **Frame Pointer**: `%rbp` (可选，通常用于变长栈帧或调试)。
*   **递归**: 每个递归调用都有自己的栈帧，保证了**可重入 (Reentrant)**。

---

# Machine Programming IV: Structured Data (机器级编程 IV：结构化数据)

## 数组 (Arrays)
*   **分配**: `T A[L]` 分配连续的 $L \times sizeof(T)$ 字节。
*   **访问**: `A[i]` 地址为 $A + i \times sizeof(T)$。
*   **嵌套数组**: `int A[R][C]`。
    *   行优先存储 (Row-Major)。
    *   元素 `A[i][j]` 地址: $A + (i \times C \times K) + (j \times K)$ (其中 K 为元素大小)。
*   **多级数组**: 数组的元素是指针。需两次访存 (Mem[Mem[...]])。

## 结构体 (Structures)
*   **表示**: 连续内存区域，字段按声明顺序存放。
*   **对齐 (Alignment)**:
    *   **原则**: 任何 K 字节的基本对象，其地址必须是 K 的倍数。
    *   **动机**: 提高内存访问效率 (硬件限制)。
    *   **特定规则 (x86-64)**:
        *   1 byte: 无限制。
        *   2 bytes: 地址最低位为 0。
        *   4 bytes: 地址最低2位为 00。
        *   8 bytes: 地址最低3位为 000。
    *   **结构体内部**: 编译器插入填充 (Gap) 以满足每个字段的对齐。
    *   **结构体整体**: 必须满足最大字段对齐要求 K 的倍数 (末尾可能填充)。
    *   **节省空间**: 将大数据类型放在前面声明。

## 联合 (Unions)
*   按最大字段分配空间。
*   不同字段共享同一块内存，用于绕过类型系统或访问位模式。

## 浮点数 (Floating Point)
*   **寄存器**: XMM 寄存器 (`%xmm0` - `%xmm15`)，128位 (亦支持256位 YMM, 512位 ZMM)。
*   **参数传递**: 浮点参数通过 `%xmm0` - `%xmm7` 传递。
*   **返回值**: `%xmm0`。
*   **指令**:
    *   标量: `addss` (float), `addsd` (double)。
    *   SIMD (向量): `addps` (packed float), `addpd` (packed double)。
*   所有 XMM 寄存器均为 **Caller-Saved**。

---

# Machine Programming V: Advanced Topics (机器级编程 V：高级主题)

## 缓冲区溢出 (Buffer Overflow)
*   **原因**: 写入数据超过分配的缓冲区大小 (如使用 `gets`, `strcpy`, `scanf` 等不检查长度的函数)。
*   **后果**: 覆盖栈上的返回地址，导致程序跳转到意外位置 (如攻击者注入的代码)。
*   **典型攻击**: Stack Smashing, Code Injection。

## 保护机制 (Protection)
1.  **编程层面**: 使用安全的库函数 (`fgets`, `strncpy`, `%ns`)。
2.  **系统层面**:
    *   **ASLR (Address Space Layout Randomization)**: 栈、堆、库的地址在每次运行时随机化。
    *   **NX (Non-Executable) Stack**: 标记栈区域不可执行。
3.  **编译器层面**:
    *   **Stack Canaries (栈哨兵)**: 在缓冲区和返回地址之间插入随机生成的特殊值 ("canary")。函数返回前检查该值是否被修改。

## 面向返回的编程 (ROP: Return-Oriented Programming)
*   **原理**: 绕过 NX 保护。不注入新代码，而是利用现有的库代码片段 (**Gadgets**)。
*   **Gadget**: 以 `ret` (0xc3) 结尾的指令序列。
*   **攻击**: 在栈上构造一系列返回地址，依次跳转到各个 Gadget 执行，通过 `ret` 链接。