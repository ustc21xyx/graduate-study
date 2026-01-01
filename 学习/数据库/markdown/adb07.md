# 高级数据库系统：查询优化 (Query Optimization)

**讲师**：金培权 (USTC)

## 核心挑战
如何为给定的查询（例如 SQL 查询）找到一个**快速**的查询计划（Query Plan）。

## 查询处理概述
查询处理流程是一个循环优化的过程：
1.  **查询编译和优化 (Query Compilation and Optimization)**
    *   语法分析 (Parsing) -> 语法分析树
    *   初始逻辑查询计划生成 (Initial Logical Query Plan)
    *   查询重写 (Query Rewrite) -> 最佳逻辑查询计划 (Best LQP)
    *   物理查询计划生成 (Physical Query Plan Generation) -> 候选物理查询计划
    *   物理查询计划评价 (Cost Estimation) -> **基于代价的优化 (CBO)** -> 最佳物理查询计划 (Best PQP)
2.  **查询执行 (Query Execution)**
    *   执行物理查询计划 -> 访问元数据/数据

---

## 一、语法分析 (Parsing)

### 1. 构造语法分析树 (Parsing Tree)
*   输入：SQL 查询语句。
*   输出：语法分析树。
*   结构：
    *   `<Query>`, `<SFW>`, `<SelList>`, `<FromList>`, `<Condition>` 等节点。
    *   将 SQL 语句分解为 SELECT, FROM, WHERE 等部分的层级结构。

---

## 二、初始逻辑查询计划生成

将语法分析树转换为代数表达式树——**逻辑查询计划 (Logical Query Plan, LQP)**。
典型方法：使用**关系代数**。

### 1. 关系代数回顾
*   **基本运算**：$\cup$ (并), $\cap$ (交), $\sigma$ (选择), $\Pi$ (投影), $-$ (差), $\times$ (笛卡尔积)。
*   **连接运算**：$\bowtie$ (自然连接), $\bowtie_{\theta}$ (Theta 连接)。

### 2. 关系代数与 SQL 的区别
*   **关系代数**：基于**集合 (SET)** 运算，无重复元素。
*   **SQL**：基于**包 (BAG)** 运算，允许重复元素。

### 3. 逻辑查询计划结构
*   **内结点**：关系运算符 (如 $\sigma, \Pi, \times$)。
*   **叶结点**：关系 (表)。

---

## 三、查询重写 (Query Rewrite)

基于代数转换规则，将初始逻辑查询计划转换为优化的逻辑查询计划。

### 1. 转换规则 (Transformation Rules)
运用规则将代数表达式转换为等价的表达式。

#### A. 交换律和结合律
涉及自然连接、并、交、笛卡儿积：
*   $R \times S = S \times R$; $(R \times S) \times T = R \times (S \times T)$
*   $R \bowtie S = S \bowtie R$; $(R \bowtie S) \bowtie T = R \bowtie (S \bowtie T)$
    *   **注意**：连接顺序不同会产生不同数量的中间结果，从而导致不同的查询代价。
*   $R \cup S = S \cup R$; $(R \cup S) \cup T = R \cup (S \cup T)$
*   $R \cap S = S \cap R$; $(R \cap S) \cap T = R \cap (S \cap T)$

#### B. 选择操作 ($\sigma$) 的转换
*   **分解**：$\sigma_{C1 \land C2}(R) = \sigma_{C1}(\sigma_{C2}(R))$
*   **并集拆分**：$\sigma_{C1 \lor C2}(R) = \sigma_{C1}(R) \cup_{set} \sigma_{C2}(R)$ (注意 SQL 中的 Union All 是包并，Union 是集合并)。
*   **下推选择 (Pushing Selections)**：选择尽可能早做。
    *   $\sigma_p (R \bowtie S) = [\sigma_p (R)] \bowtie S$ (若 p 仅涉及 R 的属性)
    *   $\sigma_{p \land q} (R \bowtie S) = [\sigma_p (R)] \bowtie [\sigma_q (S)]$

#### C. 投影操作 ($\Pi$) 的转换
*   **下推投影**：$\pi_{xy} (R \bowtie S) = \pi_{xy}\{[\pi_{xz} (R)] \bowtie [\pi_{yz} (S)]\}$
    *   (x 为 R 的属性子集，y 为 S 的属性子集，z 为 R, S 的公共属性)

### 2. 转换目的
*   **最终目的**：减少查询的开销 (I/O 次数)。
*   **直接目的**：
    *   减少中间关系的大小（元组数）。
    *   减少元组的大小（字节数）。
*   **策略**：
    *   Do select early (尽早执行选择)。
    *   Choose join orders (选择合适的连接顺序)。
    *   Do project before selections (这在 PPT 中表述为 Do project before selections，但通常原则是投影也可以在不影响结果的前提下尽早做以减少数据宽度)。

---

## 四、查询代价估计 (Cost Estimation)

### 1. 中间结果的大小估计
需要依赖数据库中的**统计量 (Statistics)**：
*   $T(R)$: R 的元组数。
*   $S(R)$: R 中每个元组的大小 (bytes)。
*   $V(R, A)$: R 的属性 A 上的不同值数 (Distinct values)。
*   $B(R)$: 容纳 R 所有元组所需的块数。

#### A. 笛卡尔积大小 ($W = R1 \times R2$)
*   $T(W) = T(R1) \times T(R2)$
*   $S(W) = S(R1) + S(R2)$

#### B. 选择操作大小 ($W = \sigma_p(R)$)
*   $S(W) = S(R)$
*   **$T(W)$ 估计 (基于选中率 s)**：$T(W) = s \times T(R)$
    *   **$A=a$** (等值): $s = 1 / V(R, A)$ (假设均匀分布)
    *   **$z=val$**: $s = 1 / V(R, z)$
    *   **$z > val$** (范围):
        *   简单估计: $1/2$ 或 $1/3$。
        *   基于范围的估计: $f = \frac{Max - val}{Max - Min}$。
    *   **$z \neq val$** (不等): $T(W) = T(R) - \frac{T(R)}{V(R, z)}$。

#### C. 连接操作大小 ($W = R1 \bowtie R2$)
设 $X$ 为 R1 属性，$Y$ 为 R2 属性。
*   **Case 1: $X \cap Y = \emptyset$** (无公共属性)
    *   等同于笛卡尔积 $R1 \times R2$。
*   **Case 2: $X \cap Y = A$** (公共属性 A)
    *   **假设 (值集的包含)**：
        *   若 $V(R1, A) \le V(R2, A)$，则 R1.A 的值都在 R2 中。
        *   若 $V(R2, A) \le V(R1, A)$，则 R2.A 的值都在 R1 中。
    *   **通用公式**：
        $$T(W) = \frac{T(R1) \times T(R2)}{\max\{V(R1, A), V(R2, A)\}}$$
    *   **元组大小**：$S(W) = S(R1) + S(R2) - S(A)$。
*   **值集保持 (Preservation of value sets)**：
    *   对于非公共属性 B (在 R1 中)：$V(W, B) = V(R1, B)$。
    *   对于公共属性 A：$V(W, A) = \min\{V(R1, A), V(R2, A)\}$。

### 2. I/O 代价估计
*   **目标**：估计执行查询计划所必须读（写）的磁盘块数目。
*   **额外参数**：
    *   $f(R)$: 每块可容纳 R 的最大元组数。
    *   $M$: 可用的内存块数。
    *   $HT(i)$: 索引 i 的层数。
    *   $LB(i)$: 索引 i 的叶结点所需的块数。
*   **影响因素**：
    1.  逻辑操作符的实现。
    2.  中间结果大小。
    3.  **物理操作符的选择** (如：索引连接 vs 散列连接)。
    4.  相似操作的顺序 (如连接顺序)。
    5.  **参数传递方式**：
        *   **物化 (Materialization)**：操作依次执行，中间结果写回磁盘。节省主存，但增加 I/O。
        *   **流水线 (Pipeline)**：多操作同时执行，通过共享内存传递元组。节省 I/O，但占用主存（若内存不足导致颠簸则增加 I/O）。

---

## 五、物理查询计划选择 (Physical Query Plan)

**流程**：
1.  输入逻辑查询计划。
2.  估计中间关系大小。
3.  为逻辑操作符选择物理操作符 (例如 `TableScan`, `IndexScan`, `HashJoin`, `NestedLoopJoin`)。
4.  确定其他物理操作符。
5.  确定物理操作符的顺序。
6.  确定物理操作之间的参数传递方式 (物化 vs 流水线)。

---

## 六、MS SQL Server 的查询优化

### 1. 优化过程
1.  **语法分析**。
2.  **查询树生成**。
3.  **逻辑优化**：逻辑查询计划等价转换。
4.  **基于代价的物理优化**。

### 2. 执行计划组件
*   **查询计划 (Query Plan)**：只读数据结构，可由任意用户共享。
*   **执行环境 (Execution Context)**：包含特定执行的数据（如参数值），专属于当前用户。

### 3. 执行计划的缓存和重用
*   执行 SQL 时，首先检查缓存中是否有现有的执行计划。
*   若有则重用（节省编译开销），否则生成新计划。

### 4. 执行计划的老化 (Aging)
*   每个计划有**编译成本因子**和**年龄字段**。
*   每次被引用，年龄增加（按成本因子递增）。
*   **惰性写入器 (Lazy Writer)** 定期扫描，将年龄减 1。
*   **释放条件** (需同时满足)：
    1.  内存管理器需要内存。
    2.  对象年龄为 0。
    3.  对象当前未被引用。

### 5. 执行计划的重编译 (Recompilation)
**触发情况**：
*   引用的表结构更改。
*   统计信息更新 (如 `UPDATE STATISTICS`)。
*   删除索引。
*   显式调用 `sp_recompile`。
*   键的大量更改 (INSERT/DELETE)。
*   带触发器的表中数据量显著增长。

### 6. 多阶段优化器
MS SQL Server 采用分阶段优化策略，如果在前一阶段找到足够好的计划则停止：
1.  **Trivial Plan 阶段**：简单查询（如 INSERT），直接生成计划。
2.  **Simplification 阶段**：语法转换。
3.  **Statistics Loading 阶段**：装载统计信息。
4.  **Cost-Based Optimization (CBO) 阶段**：
    *   事务处理查询阶段：简单转换规则。
    *   复杂查询阶段：复杂转换规则（连接、分组等）。