# 并行程序设计：第四章 数据依赖与循环并行

## 1. 数据依赖关系

### Bernstein 条件 (1966)

给定两个程序 $P_1$ 和 $P_2$，它们可以并行执行并产生相同结果需满足以下条件（充分非必要条件）：

$$
P_1 ; P_2 \Rightarrow P_1 \| P_2 \text{ if }
\begin{cases}
IN(P_1) \cap OUT(P_2) = \emptyset \\
OUT(P_1) \cap IN(P_2) = \emptyset \\
OUT(P_1) \cap OUT(P_2) = \emptyset
\end{cases}
$$

其中，$IN(P_i)$ 是进程 $P_i$ 要读的数据集合，$OUT(P_i)$ 是进程 $P_i$ 要写的数据集。

### 1.1 依赖关系定义

判断语句是否存在数据依赖（假设语句 S 在 T 之前执行）：
*   **前提**：S 和 T 至少其中一个为写操作；且 S 和 T 访问同一个变量（或存储位置）。

**四种相关性对比：**

| 类型 | 英文 | 读/写顺序 | 集合关系 | 依赖符号 | 说明 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **读后读** | Read-After-Read | Read, Read | $I_1 \cap I_2 \neq \emptyset$ | 无 | 输入相关 (Input Dependence)，不影响并行 |
| **流依赖** | Flow Dependence | Write, Read | $O_1 \cap I_2 \neq \emptyset$ | $S \delta^f T$ | 真相关 (True Dependence)，T 使用 S 计算出的值 |
| **反依赖** | Anti-dependence | Read, Write | $I_1 \cap O_2 \neq \emptyset$ | $S \delta^a T$ | S 使用值先于 T 对其定值 |
| **输出依赖** | Output Dependence | Write, Write | $O_1 \cap O_2 \neq \emptyset$ | $S \delta^o T$ | S 较之 T 先对变量进行定值 |

**定义 1：**
语句 S 和 T，若存在变量 x 满足上述条件，则称语句 T 依赖于语句 S，记为 $S \delta T$。

### 1.2 依赖关系示例

**标量示例：**

```text
S : A = B + D   // IN: B D, OUT: A
T : C = A * 3   // IN: A,   OUT: C
U : A = A + C   // IN: A C, OUT: A
V : E = A / 2   // IN: A,   OUT: E
```

依赖关系：
*   $S \delta^f T$ (A)
*   $S \delta^f U$ (A)
*   $S \delta^o U$ (A)
*   $T \delta^f U$ (C)
*   $T \delta^a U$ (A - T读A, U写A)
*   $U \delta^f V$ (A)

**循环示例：**

```text
for i = 1 to 100 do
    S : A[i] = B[i+2] + 1;
    T : B[i] = A[i-1] - 1;
end for
```
展开迭代：
*   $S(1): A[1] = B[3]+1$
*   $T(1): B[1] = A[0]-1$
*   $S(2): A[2] = B[4]+1$
*   $T(2): B[2] = A[1]-1 \rightarrow$ 读取 $S(1)$ 的写结果
*   ...
*   $S(3): A[3] = B[5]+1$
*   $T(3): B[3] = A[2]-1 \rightarrow$ 写 $S(1)$ 读取的位置 $B[3]$

依赖关系：
*   $S \delta^f T$ (流依赖)
*   $S \delta^a T$ (反依赖)

**定义 2 (循环中的依赖)：**
语句 S 和 T 在循环 L 中。如果 S 的实例 $S(i)$ 和 T 的实例 $T(j)$ 以及变量 $u \in S, v \in T$ 满足：
1.  $u$ 和 $v$ 至少有一个是输出变量；
2.  $u \in S(i)$ 和 $v \in T(j)$ 表示同一个存储单元 M；
3.  在 L 的顺序执行中，$S(i)$ 先于 $T(j)$，且之间没有其他对 M 的写操作。

则称 $T(j)$ 依赖于 $S(i)$。

### 1.3 依赖距离和依赖方向向量

**Definition 3:**
令 $\alpha = (\alpha_1, ..., \alpha_n)$ 和 $\beta = (\beta_1, ..., \beta_n)$ 是 n 层循环内的 n 个整数下标向量，假定 $\alpha$ 和 $\beta$ 存在数据相关性（$S(\alpha)$ 先于 $T(\beta)$），则：

*   **依赖距离向量 (Dependence Distance Vector):** $D = (D_1, ..., D_n) = \beta - \alpha$
    *   指明在同一存储单元的两次访问之间循环迭代的实际距离。
*   **依赖方向向量 (Dependence Direction Vector):** $d = (d_1, ..., d_n)$
    $$
    d_i = \begin{cases} 
    < \text{ 或 } 1 & \text{if } \alpha_i < \beta_i \\
    = \text{ 或 } 0 & \text{if } \alpha_i = \beta_i \\
    > \text{ 或 } -1 & \text{if } \alpha_i > \beta_i 
    \end{cases}
    $$
    *   相关性是通过相关方向向量不是 "=" 号的外层循环传递的。

**示例：**
```text
for i = l1 to u1 do
  for j = l2 to u2 do
    for k = l3 to u3 do
      A(i+1, j, k-1) = A(i, j, k) + C
    endfor
  endfor
endfor
```
*   写操作 $S(\alpha)$ 下标: $(i+1, j, k-1)$
*   读操作 $T(\beta)$ 下标: $(i, j, k)$
*   当访问同一单元时：$i_{\text{write}}+1 = i_{\text{read}}, j_{\text{write}} = j_{\text{read}}, k_{\text{write}}-1 = k_{\text{read}}$
*   假设 $S(\alpha)$ 依赖于 $T(\beta)$ (反依赖) 或者 $T(\beta)$ 依赖于 $S(\alpha)$ (流依赖)?
    *   注：通常定义 $D = \text{sink} - \text{source}$。此处PPT示例给出的 $D=(1, 0, -1)$，对应 $i+1-i, j-j, k-1-k$。这通常表示读写之间的偏移关系。
    *   PPT结论：相关距离向量 $D=(1, 0, -1)$，相关方向向量 $d=(<, =, >)$。

### 1.4 语句依赖图与迭代依赖图

*   **语句依赖图 (Statement Dependence Graph, SDG):** 
    *   结点为语句，边为依赖关系 $\delta$。
    *   间接依赖 $\bar{\delta}$ 为传递闭包。
*   **迭代依赖图 (Iteration Dependence Graph, IDG):**
    *   结点为迭代空间中的点。
    *   若 $S(I) \delta T(J)$，则存在从 $H(I)$ 到 $H(J)$ 的边（需满足 $I \le J$，且当 $I < J$ 时称为迭代依赖）。

**示例分析：**

1.  **一重循环：**
    ```text
    for i = 4 to 200 do
    S: A(i) = B(i) + C(i)
    T: B(i+2) = A(i-1) + A(i-3) + C(i-1)
    U: A(i+1) = B(2*i+3) + 1
    endfor
    ```
    *   $S \delta^f T$: $S(i)$ 写 $A(i)$， $T(j)$ 读 $A(j-1)$。令 $i = j-1 \Rightarrow j = i+1$。依赖偶对 $<S(i), T(i+1)>$。
    *   $T \delta^f S$: $T(i)$ 写 $B(i+2)$， $S(j)$ 读 $B(j)$。令 $i+2 = j$。依赖偶对 $<T(i), S(i+2)>$。
    *   $S \delta^o U$: $S(i)$ 写 $A(i)$， $U(j)$ 写 $A(j+1)$。令 $i=j+1$ (即 $j=i-1$)。由于需 $S$ 先于 $U$，若 $i<j$ 或 ($i=j$ 且 S先执行)。此处 $j=i-1$ 意味着 $U$ 的迭代在前，故 $U \delta^o S$。
        *   PPT 修正：PPT 中给出 $U \delta^o S$ 集合为 $i=j-1$。
    *   $U \delta^a T$: $T$ 读 $A$， $U$ 写 $A$。

2.  **二重循环示例 1：**
    ```text
    for i = 0 to 5 do
      for j = 0 to 4 do
    S:  A(i+1, j+1) = A(i, j) + B(i, j)
      endfor
    endfor
    ```
    *   $S \delta^f S$。
    *   写 $A(i+1, j+1)$，读 $A(i, j)$。
    *   令 $i_{write}+1 = i_{read}, j_{write}+1 = j_{read}$。
    *   即 $\text{sink} - \text{source} = (1, 1)$。
    *   依赖距离 $(1, 1)$，方向 $(<, <)$。

3.  **二重循环示例 2：**
    ```text
    L1: for i1 = 0 to 4 do
    L2:   for i2 = 0 to 4 do
    S:      A(i1+1, i2) = ...
    T:      B(i1, i2+1) = A(i1, i2+1) + 1
    U:      D(i1, i2) = B(i1, i2+1) - 2
          endfor
        endfor
    ```
    *   $S \delta^f T$: S 写 $A(i_1+1, i_2)$, T 读 $A(i_1, i_2+1)$。
        *   $i_1+1 = j_1, i_2 = j_2+1 \Rightarrow j_1-i_1=1, j_2-i_2=-1$。
        *   距离向量 $(1, -1)$，由循环 L1 携带。
    *   $T \delta^f S$: T 写 $B(i_1, i_2+1)$, S 读 $B(i_1, i_2)$。
        *   $i_1 = j_1, i_2+1 = j_2 \Rightarrow D=(0, 1)$。
        *   距离向量 $(0, 1)$，由循环 L2 携带。
    *   $T \delta^f U$: T 写 $B(i_1, i_2+1)$, U 读 $B(i_1, i_2+1)$。
        *   $i_1=j_1, i_2+1=j_2+1 \Rightarrow D=(0, 0)$。
        *   与循环无关（循环内依赖）。

### 1.5 依赖关系方程

假定数组下标是循环索引的线性函数。
对于语句 S 和 T，变量 $u=X(f(I))$ 和 $v=X(g(J))$。
建立方程组：
$$ f_k(I) - g_k(J) = 0 \quad (k=1..n) $$
约束条件：
1.  整数解
2.  循环边界限制 $p \le I, J \le q$
3.  执行顺序限制：
    *   若 $S < T$ (词法序) 且 $S \delta T$，则 $I \le J$
    *   若 $S = T$ 且 $S \delta S$，则 $I < J$
    *   若 $S < T$ 且 $T \delta S$，则 $I > J$

此即丢番图方程求解问题。

---

## 2. 循环向量化

### 2.1 定义
*   **循环向量化**：将仅含有数组赋值语句的循环 L 转换成等价的向量语句（如 Fortran 90 语法）。
*   **可向量化循环**：转换后，按原来语句次序执行所得结果与串行执行一致。

**示例：**
*   可向量化：`A(I) = A(I+1) + 1` (读的是旧值，向量化先读所有旧值再写，结果一致)
*   不可向量化：`A(I) = A(I-1) + 1` (读的是本轮循环更新后的新值，向量化会读到旧值，结果不一致)

### 2.2 可向量化循环的充要条件

对于循环 $L = (L_1, L_2, ..., L_m)$，其最内层循环 $L_m$ 可向量化当且仅当：$L_m$ 中任意两个语句 S 和 T：
1.  当 $S < T$ 时，不存在方向向量为 $(0, 0, ..., 1)$ 的 $S$ 对 $T$ 的依赖关系（包括流、反、输出）。
2.  当 $S = T$ 时，不存在方向向量为 $(0, 0, ..., 1)$ 的 $S$ 对 $T$ 的 **流依赖** 关系 $S \delta^f S$。

*(注：即不存在由最内层循环携带的依赖)*

**示例分析：**
1.  **错误向量化案例：**
    ```text
    for I = 2 to N-1
      for J = 2 to N-1
    S:  A(I,J) = B(I-1,J) + C
    T:  B(I,J) = A(I,J+1) * 2
    ```
    *   存在依赖 $T \delta^f S$ 方向 $(1, 0)$。
    *   存在依赖 $T \delta^a S$ 方向 $(0, 1)$。
    *   若向量化内层 J 循环：在 $I=2, J=2$ 时，原串行 T 读取 $A(2,3)$ 旧值；向量化后 S 会先更新 $A(2,3)$，导致 T 读到新值。错误。

2.  **错误向量化案例 2：**
    ```text
    for I = 1 to N
      for J = 1 to N
    S:  D(I,J) = A(I,J) + C
    T:  A(I+1,J+1) = B(I,J) * 2
    ```
    *   存在依赖 $T \delta^f S$ 方向 $(1, 1)$。
    *   虽然不存在 $(0, 1)$ 方向依赖，但向量化后结果可能改变（具体需展开分析执行波前）。

---

## 3. 循环并行化

### 3.1 充要条件

*   **循环并行化**：将循环迭代空间划分分布到不同处理机执行 (`doall` / `par-do`)。
*   **条件**：一个循环的各个迭代可按任意次序执行结果不变。

**定理：**
循环 $L = (L_1, ..., L_m)$ 中内层循环 $L_k$ 可并行化当且仅当循环 L 中不存在层次为 $k$ 的依赖关系。
即：不存在方向向量为 $(0, ..., 0, 1_k, *, ..., *)$ （含 $k-1$ 个前导零）的依赖关系。

**示例：**
```text
L1: for I = 0 to 4
L2:   for J = 0 to 4
S:      X(I+1, J+2) = Y(I,J) + 1
T:      Y(I+2, J+1) = X(I,J) + 1
```
*   存在 $S \delta T$ 方向 $(1, 1)$。
*   存在 $T \delta S$ 方向 $(1, 1)$。
*   不存在 $(0, 1)$ 依赖 $\Rightarrow$ 内层循环 J 可以并行化。
*   不存在 $(1, *)$ 依赖（此处 $(1,1)$ 是存在的） $\Rightarrow$ 外层循环 I 不能直接并行化（需同步或变换）。

### 3.1.1 循环变换
改变执行次序但不改变语句实例集合。
*   **合法性**：若原循环存在依赖 $S(i) \to T(j)$，变换后仍需保证 $T(j)$ 迟于 $S(i)$ 执行。

### 3.2 循环分布 (Loop Distribution)
将一个循环分解为多个具有相同迭代空间的小循环。
*   **目的**：分离可向量化/并行化部分；改善 Cache 局部性；提高寄存器效率。
*   **方法**：构建语句依赖图 $\rightarrow$ 寻找强连通分量 (SCC) $\rightarrow$ 构建凝聚图 $\rightarrow$ 按偏序排序。

**示例：**
原循环有 S1, S2, S3, S4。
依赖：$S1 \leftrightarrow S3$ (循环依赖), $S3 \to S2$, $S3 \to S4$, $S4 \to S4$。
分解结果：
1.  Loop 1: {S1, S3} (不可并行)
2.  Loop 2: {S2} (可并行)
3.  Loop 3: {S4} (可向量化，自依赖方向可能允许)

### 3.3 语句重排 (Statement Reordering)
改变语句的词法顺序。
*   **用途**：常用于辅助循环向量化。
*   **原理**：将与执行顺序相反的依赖关系（导致不可向量化）变为一致。

**示例：**
原顺序 S1, S2, S3。存在 $S2 \delta^a S1$ (反依赖，方向与控制流相反)。
重排为 S2, S1, S3 后，原来的反依赖变为正向依赖，可能允许向量化。

### 3.4 循环置换 (Loop Permutation)
改变循环的嵌套顺序（如循环交换 Loop Interchange）。
*   **特点**：
    *   将无依赖循环置换到外层 $\rightarrow$ 增加并行粒度。
    *   将有依赖循环置换到内层 $\rightarrow$ 外层并行。
    *   将可向量化循环置换到内层。

**合法性充要条件：**
假定 P 是 $m \times m$ 置换矩阵。由 P 定义的置换是合法的，当且仅当对于 L 的每一个方向向量 $\sigma$，均有 $\sigma P > 0$（字典序大于0）。

**示例：**
*   方向向量 $\sigma = (0, 1)$。交换后 $\sigma' = (1, 0) > 0$。合法。
*   方向向量 $\sigma = (1, 0)$。交换后 $\sigma' = (0, 1) > 0$。合法。
*   方向向量 $\sigma = (1, -1)$。交换后 $\sigma' = (-1, 1) < 0$。**不合法**。

### 3.5 循环逆转 (Loop Reversal)
颠倒循环迭代执行顺序。
*   **合法性**：逆转后，所有方向向量均为正向量。
*   **用途**：配合循环交换使用。

**示例：**
若方向向量为 $(1, -1)$。
1.  对内层循环 J 逆转 $\rightarrow$ 向量变为 $(1, 1)$。
2.  此时可以进行循环交换 $\rightarrow$ 内层 I 变为可并行（粒度变大）。

### 3.6 圈收缩 (Cycle Shrinking)
用于依赖距离 $K > 1$ 的循环。
*   **现象**：循环不能完全并行，也不能完全向量化。
*   **方法**：将串行循环分组。按 K 个迭代为一组串行执行，组内迭代可并行。
*   **代码结构**：
    ```text
    for J = 0 to N step K
      doall I = J to J+K-1
        ...
      enddoall
    endfor
    ```