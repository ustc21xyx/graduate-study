# 连接算法 (Join Algorithms)

## 查询处理概述

查询处理的流程如下：
1.  **查询 (Query)**
2.  **查询编译和优化 (Query Compilation and Optimization)**：利用元数据 (Metadata) 生成查询计划。
3.  **查询计划 (Query Plan)**
4.  **查询执行 (Query Execution)**：针对数据进行操作。

## 一、物理查询计划操作符

### 逻辑操作符的物理操作符
*   逻辑操作符的特定实现。

### 其它物理操作符
*   **表扫描 (TableScan)**
*   **排序扫描 (SortScan)**
*   **索引扫描 (IndexScan)**

### 物理操作符的执行算法
*   **按数据的读取方式分类**：
    *   一趟算法 (One-pass algorithms)
    *   两趟算法 (Two-pass algorithms)
    *   多趟算法 (Multi-pass algorithms)
*   **按所基于的底层算法分类**：
    *   基于排序的算法
    *   基于散列的算法
    *   基于索引的算法

---

## 二、连接操作 (Join) 的实现算法

针对 $R1(A,C) \bowtie R2(C,D)$：

1.  **嵌套循环连接** (Nested loops join or Iteration join)
2.  **归并连接** (Merge join or Sort join)
3.  **索引连接** (Index join)
4.  **散列连接** (Hash join)

### 1. 嵌套循环连接 (Nested Loops Join)

**算法描述：**
```text
For each r ∈ R1 Do
    For each s ∈ R2 do
        If r.C = s.C Then output r, s pair
```
*   将 R1 的每一行与 R2 的每一行进行匹配。

### 2. 归并连接 (Merge Join)

**算法描述：**
1.  如果 R1 和 R2 未排序，先对它们进行排序。
2.  双指针遍历（i 指向 R1，j 指向 R2）：
    *   如果 `R1[i].C == R2[j].C`：输出匹配元组。
    *   如果 `R1[i].C > R2[j].C`：`j++` (R2 指针后移)。
    *   如果 `R1[i].C < R2[j].C`：`i++` (R1 指针后移)。

**处理重复值的输出过程 (Procedure OutputTuples)：**
*   当发现匹配 (`R1[i].C == R2[j].C`) 时，固定 i，遍历 R2 中所有具有相同 C 值的元组并输出。
*   完成后，`i++` 继续检查 R1 的下一个元组。

### 3. 索引连接 (Index Join)

**前提**：假设 R2.C 上有索引。
**注**：$X \leftarrow index(rel, attr, value)$ 表示获取 rel 中 attr = value 的元组集合。

**算法描述：**
```text
For each r ∈ R1 do {
    X ← index (R2, C, r.C)
    For each s ∈ X do
        Output r,s pair
}
```

### 4. 散列连接 (Hash Join)

**基本思想**：
*   利用 C 上的散列函数 $h$ (范围 $0 \to k$)。
*   R1 的桶 (Buckets): $G0, G1, ... Gk$
*   R2 的桶 (Buckets): $H0, H1, ... Hk$

**算法描述：**
1.  将 R1 的元组哈希到 G 桶中。
2.  将 R2 的元组哈希到 H 桶中。
3.  `For i = 0 to k do`:
    *   在 $Gi$ 和 $Hi$ 桶内进行元组匹配。

**内存使用**：
*   输入经过哈希函数 $h$ 分配到 K 个分区 (Partitions)。
*   每个分区对应内存中的缓冲区，满后写入磁盘。

---

## 三、连接算法的代价分析 (I/O)

### 影响因素
1.  **连续性 (Contiguous)**: 关系的元组是否在磁盘块中连续存放？
2.  **有序性 (Ordered)**: 关系是否按连接属性有序？
3.  **索引 (Indexed)**: 连接属性上是否存在索引？

### 1. 嵌套循环连接代价分析

**示例参数设置**：
*   $T(R1) = 10,000$ (元组数), $T(R2) = 5,000$
*   $S(R1) = S(R2) = 1/10$ block (元组大小)
*   $MEM = 101$ blocks (可用内存块)
*   这意味着 R1 占 1000 blocks，R2 占 500 blocks。

#### Case 1: 不连续存放 (Not Contiguous)
*   **代价计算**:
    *   对于每个 R1 元组：[读该元组 + 读整个 R2]
    *   $Total = 10,000 \times [1 + 5000] = 50,010,000$ IOs
    *   *代价极高。*

#### 改进的执行策略 (基于块 Block-based)
*   **策略**:
    1.  读入 100 个 R1 的块 (占内存 $M-1$ 块)。
    2.  读入 R2 的所有块 (每次用 1 个块缓存)，在内存中与 R1 的块进行 Join。
    3.  重复直到完成。
*   **代价计算 (Cost for each loop)**:
    *   读 R1: 1000 IOs (1000 tuples in 100 blocks) -> *此处课件示例简化假设读入代价*
    *   读 R2: 5000 IOs (5000 tuples)
    *   单次循环 Total: 6000 IOs
    *   总代价: $\frac{10,000}{1,000} \times 6000 = 60,000$ IOs
    *   *比逐元组读取好得多。*

#### 进一步改进 (交换顺序)
*   **策略**: 将较小的关系 (R2) 放在外层循环。
    *   $R1 \bowtie R2 \Leftrightarrow R2 \bowtie R1$
*   **代价计算**:
    *   总代价 = $\frac{5000}{1000} \times (1000 + 10,000) = 5 \times 11,000 = 55,000$ IOs
    *   *性能更好。*

#### Case 2: 连续存放 (Contiguous)
*   假设 R2 在外层，R1 在内层。
*   **代价计算**:
    *   每次循环: 读 R2 (100 IOs) + 读 R1 (1000 IOs) = 1,100 IOs
    *   总代价 = 5 loops $\times$ 1,100 = **5,500 IOs**

---

### 2. 归并连接 (Merge Join) 代价分析

**参数沿用**:
*   $T(R1) = 10,000$, $T(R2) = 5,000$
*   $S(R1) = S(R2) = 1/10$ block
*   $MEM = 101$ blocks

#### Example 3: 连续且有序 (Contiguous and Ordered)
*   无需排序，直接归并。
*   **总代价** = 读 R1 代价 + 读 R2 代价 = $1000 + 500 = \mathbf{1,500}$ **IOs**

#### Example 4: 连续但无序 (Contiguous but Not Ordered)
*   **必须先对 R1 和 R2 排序**。

**排序方法：两阶段多路归并排序 (Merge Sort)**
1.  **阶段一**:
    *   将 R 分块读入内存 (每次 100 blocks)。
    *   在内存中排序。
    *   将排序后的块 (Sorted chunks) 写回磁盘。
2.  **阶段二**:
    *   读入所有排序后的块，归并 (Merge)，并写出结果。

**排序代价 (Cost: Sort)**
*   每个元组被读写 (阶段一) + 读写 (阶段二)。
*   每个元组消耗 4 次 IO。
*   R1 排序代价: $4 \times 1,000 = 4,000$
*   R2 排序代价: $4 \times 500 = 2,000$
*   总排序代价: **6,000 IOs**

**归并连接总代价 (无优化)**
*   Sort Cost (6,000) + Join Cost (1,500) = **7,500 IOs**
*   *每个元组 5 次 IO*。
*   **对比**: 此时 Nested Loop Join (5,500 IOs) 优于 Merge Join。

**大数据量下的对比**
*   假设 $R1=10,000$ blocks, $R2=5,000$ blocks。
*   Nested Loop: $\frac{5000}{100} \times (100+10,000) = 505,000$ IOs
*   Merge Join: $5 \times (10,000 + 5,000) = 75,000$ IOs
*   **结论**: 归并连接在关系较大时胜出。Nested Loop 是二次算法，Merge Join 是一次算法 (线性)。

**两阶段多路归并排序对内存的要求**
*   假设 $M=k, B(R)=x$
*   块数 (Chunks) = $x/k$, 每个块大小 = $k$
*   块数不能大于可用的 Buffer block 数 ($M$)
*   即 $x/k \le k \Rightarrow k^2 \ge x \Rightarrow k \ge \sqrt{x}$
*   **要求**: Buffer block 数的平方必须大于等于排序关系 R 的块数 B(R)。
*   在例子中: $R1 (1000 blocks) \to k \ge 31.62$；$R2 (500 blocks) \to k \ge 22.36$。至少需要 **32** 个 Buffer blocks。

#### 归并连接算法改进 (Improved Merge Join)
*   **策略**: 将第二阶段的排序和 Join 合并进行。
    1.  读入 R1 和 R2 生成 Sorted chunks (阶段一，需写出)。
    2.  读入 R1 和 R2 的 Sorted chunks 的首块到 buffer。
    3.  直接在内存中进行 Join，而不需要先生成完整的排序文件。
*   **IO 次数**:
    *   生成 Sorted Chunks: 读 1 次 + 写 1 次 (2 IOs)
    *   Join 阶段: 读 1 次 (1 IO)
    *   每个元组总计 **3 次 IO**。
*   **总代价**: $3 \times (B(R1) + B(R2)) = 3 \times 1,500 = \mathbf{4,500}$ **IOs**
*   **内存要求**: $R1\text{'s chunks} + R2\text{'s chunks} \le M$

---

### 3. 索引连接 (Index Join) 代价分析

**假设**:
*   R1.C 上存在索引，且索引能放入内存。
*   R2 连续存放，无序。

**算法**:
```text
for each R2 tuple:
    probe index on R1.C
    if match, read R1 tuple
```

**代价计算**:
*   $T(R1)=10,000, T(R2)=5,000$
1.  读 R2 元组: 500 IOs
2.  探测索引 (Probe index): 0 IOs (假设在内存中)
3.  读匹配的 R1 元组: **?**

**匹配元组选择基数 (Selection Cardinality) $p$ 估计**:
*   情况 1: 若 R1.C 是主键，R2.C 是外键 $\Rightarrow p = 1$ (每个 R2 元组在 R1 中匹配 1 个)。
*   情况 2: 若 $V(R1,C)=5,000$ (不重复值数量), $T(R1)=10,000 \Rightarrow p = T(R1)/V(R1,C) = 2$。

**总代价公式**: $Cost = B(R2) + T(R2) \times p$
*   情况 1 ($p=1$): $500 + 5000 \times 1 = \mathbf{5,500}$
*   情况 2 ($p=2$): $500 + 5000 \times 2 = \mathbf{10,500}$

#### 如果索引不能全部放入内存？
*   假设 R1.C 索引大小为 200 blocks。
*   假设内存可放 99 blocks (1块用于二级索引，98块用于一级索引)。
*   **探测索引代价 (Cost to probe index)**:
    *   $(0 \text{ IOs}) \times (98/200) + (1 \text{ IOs}) \times (102/200) \approx \mathbf{0.5 \text{ IOs}}$
*   **修正后的总代价**:
    *   $Cost = B(R2) + T(R2) \times (\text{Probe index cost} + \text{read tuples})$
    *   若 $p=1$: $500 + 5000 \times (0.5 + 1) = \mathbf{8,000}$
    *   若 $p=2$: $500 + 5000 \times (0.5 + 2) = \mathbf{13,000}$

---

### 4. 散列连接 (Hash Join) 代价分析

**假设**: R1, R2 连续但无序，使用 100 个 hash buckets。

**算法步骤**:
1.  读 R1，Hash，写入对应的 buckets (Create buckets)。
2.  读 R2，Hash，写入对应的 buckets (Create buckets)。
3.  **重复执行**:
    *   读入 R2 的一个 bucket (假设能放入内存)。
    *   读入 R1 对应的 bucket。
    *   在内存中进行 Join。

**代价计算 (按块计算)**:
1.  **创建 buckets (Create buckets)**:
    *   R1: Read + Write (2 IOs)
    *   R2: Read + Write (2 IOs)
2.  **Join**:
    *   R1: Read (1 IO)
    *   R2: Read (1 IO)
3.  **总计**: $3 \times (B(R1) + B(R2)) = 4,500$ **IOs**

**内存要求 (Memory required)**:
*   假设 $M$ 个内存块。
*   创建 buckets 时，划分为 $M-1$ 个桶 (保留1块用于输入)。
*   Join 时，需将 $B(R)$ 的一个 bucket 加载进内存。
*   要求: $B(R)/(M-1) < M$ (桶的大小必须小于可用内存)
*   近似公式: $B(R) \le M^2$
*   对于 $R1 \bowtie R2$，要求: $\mathbf{Min(B(R1), B(R2)) \le M^2}$

---

## 五、连接算法总结

### 代价对比表

| 算法 | Cost (IOs) | M (Memory Requirement) | 备注 |
| :--- | :--- | :--- | :--- |
| **Nested Loop Join** | $B(R2) + \frac{B(R1)B(R2)}{M}$ | $\ge 2$ | 假设 $B(R2) \le B(R1)$ |
| **Merge Join** | $5(B(R1)+B(R2))$ | $\sqrt{B(R1)}$ | |
| **Merge Join (improved)** | $3(B(R1)+B(R2))$ | $\sqrt{B(R1)+B(R2)}$ | 需要排序块总数 $\le M$ |
| **Index Join** | $B(R2) + \frac{T(R1)T(R2)}{V(R1,C)}$ | $LB(R1.C)$ | 假设索引在内存中 |
| **Hash Join** | $3(B(R1)+B(R2))$ | $\sqrt{B(R2)}$ | |

### 适用场景建议
1.  **Nested Loop**: 适用于“小”关系 (相对于内存大小)。
2.  **Hash Join**: 通常是**等值连接 (equi-join)** 的最佳选择，特别是当关系未排序且无索引时。
3.  **Sort + Merge Join**: 适用于**非等值连接 (non-equi-join)** (例如 `R1.C > R2.C`)。
4.  **Merge Join**: 如果关系**已经排序**，直接使用归并连接。
5.  **Index Join**: 如果存在索引，且预期结果集较小 (Selectivity 高) 时非常有用。