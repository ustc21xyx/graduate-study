# 计算机系统 (Computer Systems: A Programmer’s Perspective) - 链接 (Linking)

**课程信息**
*   **讲师**: 周学海
*   **邮箱**: xhzhou@ustc.edu.cn
*   **电话**: 0551-63492149
*   **单位**: 中国科学技术大学

---

# 1. 链接技术核心基础

## 1.1 链接的定义与动机
*   **定义**: 链接 (Linking) 是将各种代码和数据片段收集并组合成为一个单一文件的过程。该过程由链接器 (Linker) 完成。
*   **核心价值**:
    1.  **模块化 (Modularity) 构建**:
        *   程序可以被写成多个小的源文件集合，而不是一个巨大的整体。
        *   可以构建公共功能库（如：数学库、标准C库）。
    2.  **高效化 (Efficiency) 构建**:
        *   **时间上**: 分离编译 (Separate compilation)。修改一个源文件后，只需重新编译该文件并重新链接，无需重新编译所有文件。
        *   **空间上**: 库 (Libraries)。公共功能集中在单独文件中。
            *   **静态链接**: 可执行文件包含库代码。
            *   **动态链接**: 可执行文件不包含库代码，运行时共享库代码副本。

## 1.2 静态链接 (Static Linking)
*   **流程**:
    1.  **源文件 (`.c`)** -> 翻译器 (cpp, cc1, as) -> **可重定位目标文件 (`.o`)**。
    2.  **链接器 (ld)** 接收多个 `.o` 文件。
    3.  生成 **完全链接的可执行目标文件 (prog)**。
*   **链接器的主要工作**:
    1.  **符号解析 (Symbol resolution)**: 将每个符号引用 (reference) 与唯一的符号定义 (definition) 关联起来。
    2.  **重定位 (Relocation)**:
        *   合并不同 `.o` 文件中的代码段和数据段。
        *   将符号从相对位置移动到最终的绝对内存位置。
        *   更新所有对这些符号的引用。

# 2. 目标文件 (Object Files)

## 2.1 目标文件的分类
1.  **可重定位目标文件 (Relocatable object file, `.o`)**:
    *   包含代码和数据，可与其他可重定位文件合并生成可执行文件。
    *   由源文件 (`.c`) 生成。
2.  **可执行目标文件 (Executable object file, `a.out`)**:
    *   包含可直接复制到内存并执行的代码和数据。
3.  **可共享目标文件 (Shared object file, `.so`)**:
    *   特殊的可重定位目标文件。
    *   可在加载阶段或运行时动态加载到内存。
    *   Windows 中称为 DLL。

## 2.2 ELF 格式 (Executable and Linkable Format)
ELF 是三类目标文件的统一二进制格式标准。

### ELF 文件结构 (Linking View vs Execution View)
*   **ELF Header**:
    *   Magic number, 字长, 字节序, 文件类型 (.o, exec, .so), 机器类型。
    *   Entry point address (入口地址)。
*   **Program Header Table** (可执行文件必须):
    *   描述段 (Segments) 信息，如页大小、虚拟地址、段大小。
    *   将文件中的节 (Sections) 映射到运行时内存段。
*   **Sections (节)**:
    *   `.text`: 代码。
    *   `.rodata`: 只读数据 (如跳转表)。
    *   `.data`: 已初始化的全局变量。
    *   `.bss`: 未初始化的全局变量 (Block Started by Symbol)。不占文件空间，运行时分配。
    *   `.symtab`: 符号表 (包含过程和静态变量名)。
    *   `.rel.text`: `.text` 节的重定位信息 (指令地址需修改)。
    *   `.rel.data`: `.data` 节的重定位信息 (指针数据需修改)。
    *   `.debug`: 调试符号表 (需 `gcc -g`)。
    *   `.strtab`: 字符串表。
    *   `.line`: 原始C代码行号与机器指令的映射。
    *   `.init`: 初始化代码。
*   **Section Header Table** (可重定位文件必须):
    *   每个节的偏移量和大小。

### Section 属性
*   **sh_type**:
    *   `PROGBITS`: 代码、数据、调试信息。
    *   `NOBITS`: 未初始化数据 (.bss)。
    *   `SYMTAB`, `STRTAB`, `RELA`, `DYNAMIC` 等。
*   **sh_flags**:
    *   `SHF_WRITE`: 可写。
    *   `SHF_ALLOC`: 运行时分配内存。
    *   `SHF_EXECINSTR`: 可执行指令。

# 3. 符号解析 (Symbol Resolution)

## 3.1 链接器符号 (Linker Symbols)
*   **全局符号 (Global symbols)**:
    *   由模块 m 定义，可被其他模块引用。
    *   例如：非静态 C 函数和非静态全局变量。
*   **外部符号 (External symbols)**:
    *   由其他模块定义，被模块 m 引用。
*   **本地符号 (Local symbols)**:
    *   仅由模块 m 定义和引用。
    *   例如：带 `static` 属性的 C 函数和全局变量。
    *   **注意**: 本地链接符号不是指程序中的局部变量（局部非静态变量在栈上管理）。

## 3.2 符号表结构 (Elf64_Sym)
包含字段：
*   `st_name`: 字符串表偏移。
*   `st_value`: 节偏移或 VM 地址。
*   `st_size`: 对象大小。
*   `type`: 数据、函数、节或文件名。
*   `binding`: 本地 (Local) 或全局 (Global)。
*   `st_shndx`: 所在节的索引 (ABS, UNDEF, COMMON)。

## 3.3 符号解析规则
链接器将每个引用与唯一定义关联。
*   **强符号 (Strong)**: 函数名、已初始化的全局变量。
*   **弱符号 (Weak)**: 未初始化的全局变量、声明为 `extern` 的符号。

**处理多重定义的规则**:
1.  **Rule 1**: 不允许多个同名的强符号定义 (Linker error)。
2.  **Rule 2**: 若有一个强符号和多个弱符号，选择强符号。
3.  **Rule 3**: 若有多个同名弱符号:
    *   **弱变量**: 选择占用内存空间最大的。
    *   **弱函数**: 选择第一个出现的。
    *   *提示*: 使用 `gcc -fno-common` 可将未初始化全局变量视为强符号以报错。

**常见问题与建议**:
*   链接器不进行类型检查 (Type Checking)。
*   **Type Mismatch Example**: 定义 `double x` (强) 但在另一处声明为 `long int x` (弱)，会导致严重的内存覆盖错误。
*   **建议**:
    *   尽量避免全局变量。
    *   使用 `static`。
    *   在 `.h` 文件中声明全局变量 (使用 `extern`)，并在 `.c` 中定义。

# 4. 重定位 (Relocation)

## 4.1 过程
1.  **合并节**: 将所有 `.o` 文件的同类型节合并。
2.  **重定位符号**: 将符号从相对位置修改为最终的绝对内存地址。
3.  **更新引用**: 修改代码段和数据段中对这些符号的引用。

## 4.2 重定位条目 (Relocation Entries)
存储在 `.rel.text` 和 `.rel.data` 中。
*   **结构 (Elf64_Rela)**:
    *   `offset`: 需要修改引用的位置偏移。
    *   `symbol`: 符号表索引。
    *   `type`: 重定位类型。
    *   `addend`: 常数修正值。
*   **主要类型 (x86-64)**:
    *   `R_X86_64_PC32`: PC 相对地址引用 (用于函数调用)。
    *   `R_X86_64_32`: 绝对地址引用 (用于数据访问)。

## 4.3 重定位算法
```c
foreach section s {
    foreach relocation entry r {
        refptr = s + r.offset; // 指向需要修改的引用位置
        
        // PC相对寻址 (如 call 指令)
        if (r.type == R_X86_64_PC32) {
            refaddr = ADDR(s) + r.offset; // 引用的运行时地址
            *refptr = (unsigned)(ADDR(r.symbol) + r.addend - refaddr);
        }
        
        // 绝对寻址 (如数据引用)
        if (r.type == R_X86_64_32) {
            *refptr = (unsigned)(ADDR(r.symbol) + r.addend);
        }
    }
}
```
*   **PC相对寻址计算**: 目标地址 = PC + 偏移量。重定位计算的是这个偏移量。
    *   `%rip` (PC) 的值通常是下一条指令的地址。

# 5. 加载可执行文件 (Loading)

## 5.1 内存映像 (Memory Image)
*   **0x400000**: 代码段起始 (Linux x86-64)。
*   **Read-only segment**: `.init`, `.text`, `.rodata`。
*   **Read/write data segment**: `.data`, `.bss`。
*   **Run-time heap**: 向上增长 (brk)。
*   **Memory-mapped region**: 共享库。
*   **User stack**: 向下增长 (`%rsp`)。
*   **Kernel virtual memory**: 用户代码不可见。

## 5.2 加载过程
1.  Shell 调用 `fork()` 创建子进程。
2.  子进程调用 `execve()`。
3.  加载器映射段：
    *   将文件中的节 (根据 Program Header Table) 映射到虚拟内存段。
    *   BSS 段在加载时分配，不占文件空间。
4.  跳转到 Entry Point (`_start`) -> `__libc_start_main` -> `main`。

# 6. 代码重用：静态链接库 (Static Libraries)

## 6.1 基础
*   **格式**: `.a` (archive files)。
*   **定义**: 将相关的可重定位目标文件 (`.o`) 打包成一个单一文件。
*   **工具**: `ar` (Archiver)。
    *   创建: `ar rs libvector.a addvec.o multvec.o`
*   **常用库**:
    *   `libc.a`: C 标准库 (I/O, 内存管理等)。
    *   `libm.a`: 数学库。

## 6.2 链接算法与顺序
链接器从左到右扫描命令行：
*   维护三个集合：
    *   **E**: 将被合并的目标文件集合。
    *   **U**: 未解析的符号引用集合。
    *   **D**: 已定义的符号集合。
*   **处理 `.o` 文件**: 加入 E，更新 U 和 D。
*   **处理 `.a` 文件**: 扫描库成员，若成员定义了 U 中的符号，则将该成员加入 E，更新 U 和 D。重复直至 U 和 D 稳定。丢弃库中未使用的成员。
*   **结束**: 若扫描完所有文件后 U 非空，则报错。
*   **重要原则**: **命令行顺序很重要！** 将库文件放在命令行的最后。
    *   错误示例: `gcc -L. -lvector main.o` (main 中引用的符号无法解析)。
    *   正确示例: `gcc main.o -L. -lvector`。

# 7. 动态链接库 (Shared Libraries)

## 7.1 动机与特点
*   **静态库缺点**: 磁盘和内存空间浪费 (重复代码)；系统库更新需重新链接所有程序。
*   **共享库 (.so/DLL)**:
    *   动态加载和链接。
    *   在内存中仅存一份代码，供多进程共享。

## 7.2 动态链接的时机
1.  **加载时 (Load-time)**:
    *   可执行文件包含 `.interp` 节 (指向动态链接器 `ld-linux.so`) 和 `.dynamic` 节。
    *   加载器加载程序后，控制权交给动态链接器，完成重定位。
    *   编译命令: `gcc -o prog main.o ./libvector.so`。
2.  **运行时 (Run-time)**:
    *   程序执行中使用 `dlopen()` 接口加载。
    *   相关函数: `dlopen`, `dlsym`, `dlclose`, `dlerror`。
    *   应用: 软件分发、高性能 Web 服务器、库插桩。

## 7.3 位置无关代码 (Position-Independent Code, PIC)
*   **目的**: 允许多个进程共享同一份物理内存中的库代码，而无需在每个进程中重定位代码段。
*   **编译选项**: `gcc -fpic`。
*   **实现原理**: 增加一层间接引用。
    1.  **全局数据访问 (GOT)**:
        *   **GOT (Global Offset Table)**: 数据段开头的一张表，存储全局变量的绝对地址。
        *   代码段与数据段的相对距离是固定的。
        *   代码通过相对寻址找到 GOT 条目，再通过 GOT 间接访问数据。
    2.  **函数调用 (GOT + PLT)**:
        *   **延迟绑定 (Lazy binding)**: 函数地址在第一次调用时才解析，以加快启动速度。
        *   **PLT (Procedure Linkage Table)**: 代码段中的跳转表。
        *   **调用流程**:
            1.  调用 PLT 条目 (如 `call addvec@PLT`)。
            2.  PLT 跳转到对应的 GOT 条目。
            3.  首次调用时，GOT 指回 PLT 的下一条指令（压栈ID，跳转到解析器）。
            4.  动态链接器解析地址，填入 GOT。
            5.  后续调用：PLT 跳转到 GOT，GOT 直接跳转到目标函数。

# 8. 案例研究：库插桩 (Library Interpositioning)

## 8.1 概念
允许程序员拦截对共享库函数的调用，执行自定义代码（如追踪、验证、替换实现）。

## 8.2 插桩时机与实现

### 1. 编译时 (Compile-time)
*   **方法**: 使用 C 预处理器宏。
*   **代码**:
    ```c
    #define malloc(size) mymalloc(size)
    #define free(ptr) myfree(ptr)
    ```
*   **编译**: `gcc -DCOMPILETIME -c mymalloc.c ...`

### 2. 链接时 (Link-time)
*   **方法**: 使用链接器选项 `--wrap`。
*   **机制**:
    *   引用 `malloc` 解析为 `__wrap_malloc`。
    *   引用 `__real_malloc` 解析为原始 `malloc`。
*   **编译**: `gcc -Wl,--wrap,malloc ...`

### 3. 加载/运行时 (Load/Run-time)
*   **方法**: 使用 `LD_PRELOAD` 环境变量。
*   **机制**: 动态链接器优先在 `LD_PRELOAD` 指定的库中查找符号。
*   **实现**: 使用 `dlsym(RTLD_NEXT, "malloc")` 获取原始函数地址。
*   **运行**: `env LD_PRELOAD=./mymalloc.so ./prog`。

## 8.3 应用场景
*   **安全性**: 沙箱 (Sandboxing)、加密。
*   **调试**: 追踪 Bug (如 Facebook 修复 iPhone App 网络栈问题)。
*   **监控与分析**: 函数调用计数、`malloc` 追踪、内存泄漏检测。