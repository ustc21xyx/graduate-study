# 第14章 格密码学 (Lattice Cryptography)

**课程信息**
*   授课人：苗付友 (mfy@ustc.edu.cn)
*   时间：2025年12月
*   单位：中国科学技术大学 计算机科学与技术学院

---

# 1. 同余公钥体制 (A Congruential Public Key System)

这是一个基于同余方程的公钥体制，Bob 秘密发送消息 $m$ 给 Alice。

## 体制流程

| 步骤 | 操作 |
| :--- | :--- |
| **密钥生成** | 1. Alice 选择一个大整数模数 $q$。<br>2. 选择秘密整数 $f$ 和 $g$，满足 $f < \sqrt{q/2}$, $\sqrt{q/4} < g < \sqrt{q/2}$, 且 $\gcd(f,g)=1$。<br>3. 计算 $h \equiv f^{-1}g \pmod q$。<br>4. **公钥**：$(q, h)$；**私钥**：$(f, g)$。 |
| **加密** | 1. Bob 选择明文 $m$，满足 $m < \sqrt{q/4}$。<br>2. 选择随机数 $r < \sqrt{q/2}$。<br>3. 计算密文 $e \equiv rh + m \pmod q$。<br>4. 发送 $e$ 给 Alice。 |
| **解密** | 1. Alice 计算 $a \equiv fe \pmod q$，其中 $0 < a < q$。<br>2. 计算 $b \equiv f^{-1}a \pmod g$，其中 $0 < b < g$。<br>3. $b$ 即为明文 $m$。 |

## 正确性证明
1.  **计算 a**:
    $$ a \equiv fe \equiv f(rh + m) \equiv frf^{-1}g + fm \equiv rg + fm \pmod q $$
    由于 $f, g, r, m$ 的大小限制，可以推导出 $rg + fm$ 的值很小：
    $$ rg + fm < \sqrt{\frac{q}{2}}\sqrt{\frac{q}{2}} + \sqrt{\frac{q}{2}}\sqrt{\frac{q}{4}} < q $$
    因此，当 Alice 计算 $a \equiv fe \pmod q$ 时，得到的 $a$ 实际上就是整数等式：
    $$ \boldsymbol{a = rg + fm} \quad (6.2) $$
    **关键点**：公式 (6.2) 是整数上的相等，而不仅仅是模 $q$ 同余。

2.  **计算 b**:
    $$ b \equiv f^{-1}a \equiv f^{-1}(rg + fm) \equiv f^{-1}fm \equiv m \pmod g $$
    因为 $m < \sqrt{q/4} < g$，所以 $b = m$。

## 破解方法
目标是从公钥 $(q, h)$ 找到私钥 $(f, g)$。
*   如果能找到一对正整数 $F$ 和 $G$ 满足：
    $$ Fh \equiv G \pmod q \quad \text{且} \quad F=O(q^{1/2}), G=O(q^{1/2}) $$
    则 $(F, G)$ 很可能作为解密密钥。
*   方程可以重写为：$Fh = G + qR \implies F(1, h) - R(0, q) = (F, G)$。
*   **已知向量**: $v_1 = (1, h), \|v_1\| \approx q$; $v_2 = (0, q), \|v_2\| = q$。
*   **未知向量**: $w = (F, G), \|w\| \approx q^{1/2}$。
*   **问题转化**: 这是一个在格 $L = \{a_1v_1 + a_2v_2 : a_1, a_2 \in \mathbb{Z}\}$ 中寻找**短非零向量**的问题。

---

# 2. 子集和问题与背包密码体制

## 子集和问题 (Subset-Sum Problem)
*   **定义**: 给定一列正整数 $M = (M_1, M_2, \dots, M_n)$ 和一个整数 $S$。找出一个子集，使其元素之和等于 $S$。
*   **等价描述**: Bob 选择一个秘密二进制向量 $x = (x_1, \dots, x_n)$，其中 $x_i \in \{0, 1\}$。计算 $S = \sum_{i=1}^n x_i M_i$ 并发送给 Alice。Alice 需要找到 $x$。
*   **复杂度**: NP完全问题。
    *   穷举法：$O(2^n)$。
    *   **碰撞算法 (Collision Algorithm)** / 中间相遇攻击：
        *   将集合分为两半 $I$ 和 $J$。
        *   计算 $A_I = \sum_{i \in I} M_i$ 和 $B_J = S - \sum_{j \in J} M_j$ 的列表。
        *   寻找 $A_{I'} = B_{J'}$。
        *   时间复杂度：$O(2^{n/2})$。

## 超递增序列 (Superincreasing Sequence)
*   **定义**: 一个正整数序列 $r = (r_1, \dots, r_n)$，满足 $r_{i+1} \ge 2r_i$ (对所有 $1 \le i \le n-1$)。
*   **引理 6.4**: $r_k > r_{k-1} + \dots + r_1$。
*   **性质**: 基于超递增序列的子集和问题很容易求解（贪心算法）。
    *   算法：从 $i=n$ 到 $1$，如果 $S \ge M_i$，则 $x_i=1, S \leftarrow S-M_i$，否则 $x_i=0$。解是唯一的。

## 2.1 Merkle-Hellman 公钥密码体制
利用超递增序列的易解性，通过模运算进行伪装。

| 步骤 | 描述 |
| :--- | :--- |
| **密钥生成** | 1. **私钥**: 选择超递增序列 $r = (r_1, \dots, r_n)$，大整数 $A, B$，满足 $B > 2r_n$ 且 $\gcd(A, B)=1$。<br>2. **公钥**: 构造序列 $M$，其中 $M_i \equiv A r_i \pmod B$。 |
| **加密** | Bob 选择二进制明文 $x$，计算 $S = x \cdot M = \sum_{i=1}^n x_i M_i$。 |
| **解密** | 1. Alice 计算 $S' \equiv A^{-1}S \pmod B$，其中 $0 \le S' < B$。<br>2. 求解子集和问题：利用超递增序列 $r$ 和目标值 $S'$ 恢复 $x$。<br>**原理**: $S' \equiv A^{-1} \sum x_i A r_i \equiv \sum x_i r_i \pmod B$。由于 $\sum x_i r_i < 2r_n < B$，模同余变为等式。 |

## 2.3 参数大小与安全性
*   为了抵抗 $O(2^{n/2})$ 的碰撞攻击，需 $n > 2k$ 以获得 $2^k$ 的安全性。
*   公钥大小：$|M| \approx n \cdot 2n = 2n^2$ bits。
*   密文大小：$|S| \approx 2n$ bits。
*   **消息扩展率**: $2:1$。
*   **示例**: 若 $n=160$，公钥大小约为 51200 bits（远大于同等安全性的 RSA 1000 bits）。
*   **弱点**: 基于 LLL 格规约算法的攻击使得 $n < 300$ 时不安全。

## 2.4 利用向量重述子集和问题
为了将 $S$ 写为 $M=(m_1, \dots, m_n)$ 的子集和：
1.  构造矩阵（包含 $M$ 和 $S$）。
2.  考虑格 $L$ 中的非零短向量。如果存在解 $x$，则向量 $t = \sum_{i=1}^n x_i v_i - v_{n+1} = (2x_1-1, \dots, 2x_n-1, 0)$ 是格中的短向量（范数为 $\sqrt{n}$）。
3.  利用 LLL 算法寻找该短向量。

---

# 3. 向量空间回顾 (Vector Space Review)

*   **向量空间**: $\mathbb{R}^m$ 的子集，对加法和数乘封闭。
*   **线性组合**: $w = \alpha_1 v_1 + \dots + \alpha_k v_k$。所有线性组合的集合称为 **Span** (张成空间)。
*   **线性无关**: $\sum \alpha_i v_i = 0$ 仅当所有 $\alpha_i = 0$ 时成立。
*   **基 (Basis)**: 生成空间的一组线性无关向量。基中元素的数量称为**维数 (Dimension)**。
*   **点积 (Dot Product)**: $v \cdot w = \sum x_i y_i = \|v\| \|w\| \cos \theta$。
    *   若 $v \cdot w = 0$，则两向量正交。
*   **欧几里得范数 (长度)**: $\|v\| = \sqrt{\sum x_i^2}$。
*   **柯西-施瓦茨不等式**: $|v \cdot w| \le \|v\| \|w\|$。
*   **正交基 (Orthogonal Basis)**: 基向量两两点积为 0。若长度均为 1 则为标准正交基 (Orthonormal)。
*   **Gram-Schmidt 正交化**:
    *   将任意基 $v_1, \dots, v_n$ 转换为正交基 $v_1^*, \dots, v_n^*$。
    *   算法：
        $$ \mu_{ij} = \frac{v_i \cdot v_j^*}{\|v_j^*\|^2} \quad (1 \le j < i) $$
        $$ v_i^* = v_i - \sum_{j=1}^{i-1} \mu_{ij} v_j^* $$
    *   性质: $\text{Span}\{v_1, \dots, v_i\} = \text{Span}\{v_1^*, \dots, v_i^*\}$。

---

# 4. 格：定义与性质 (Lattice)

*   **定义**: 给定 $\mathbb{R}^m$ 中一组线性无关向量 $v_1, \dots, v_n$，它们生成的格 $L$ 是这些向量的整数线性组合的集合：
    $$ L = \{ a_1 v_1 + \dots + a_n v_n : a_i \in \mathbb{Z} \} $$
*   **基变换**: 格 $L$ 的任意两组基通过一个行列式为 $\pm 1$ 的整数矩阵相联系。
*   **整数格 (Integral Lattice)**: 所有向量坐标均为整数的格（$\mathbb{Z}^m$ 的加法子群）。
*   **离散加法子群**: 格的等价定义。存在 $\epsilon > 0$，使得以格点为中心的半径 $\epsilon$ 球内无其他格点。
*   **基本区域 (Fundamental Domain)** $\mathcal{F}$:
    $$ \mathcal{F}(v_1, \dots, v_n) = \{ t_1 v_1 + \dots + t_n v_n : 0 \le t_i < 1 \} $$
*   **覆盖性质**: $\mathbb{R}^n$ 可以被平移的基本区域 $F+v$ ($v \in L$) 铺满。
*   **行列式 (Determinant)** / 协体积:
    *   $\det(L) = \text{Vol}(\mathcal{F})$。
    *   计算：若 $F$ 为基向量构成的矩阵，$\text{Vol}(\mathcal{F}) = |\det(F)|$。
    *   $\det(L)$ 是格的不变量，与基的选择无关。
*   **Hadamard 不等式**:
    $$ \det L = \text{Vol}(\mathcal{F}) \le \|v_1\| \|v_2\| \dots \|v_n\| $$
    当基向量正交时取等号。

---

# 5. 格中的短向量 (Short Vectors)

*   **最短向量问题 (SVP)**: 在格 $L$ 中找到一个非零向量 $v$，使得欧几里得范数 $\|v\|$ 最小。
*   **最近向量问题 (CVP)**: 给定非格向量 $w \in \mathbb{R}^m$，在 $L$ 中找到一个向量 $v$，使得 $\|w - v\|$ 最小。
*   **难度**: 随着维数 $n$ 增加，SVP 和 CVP 变得计算困难。CVP 是 NP-hard，SVP 在随机归约假设下是 NP-hard。
*   **变体**:
    *   最短基问题 (SBP)
    *   近似 SVP (apprSVP)
    *   近似 CVP (apprCVP)
*   **Hadamard 比率 (Hadamard Ratio)**: 衡量基的正交程度。
    $$ \mathcal{H}(B) = \left( \frac{\det L}{\|v_1\| \dots \|v_n\|} \right)^{1/n} $$
    $0 < \mathcal{H}(B) \le 1$。越接近 1，基的正交性越好（"好基"），越接近 0 越差（"坏基"）。

---

# 6. Babai 算法 (Babai's Algorithm)

*   **用途**: 利用一个"好基"（近似正交）来求解近似 CVP。
*   **算法思路**:
    1.  将目标向量 $w$ 表示为基向量的实数线性组合：$w = t_1 v_1 + \dots + t_n v_n$。
    2.  对系数 $t_i$ 进行四舍五入取整：$a_i = \lfloor t_i \rceil$。
    3.  返回格向量 $v = a_1 v_1 + \dots + a_n v_n$。
*   **效果**:
    *   如果基向量足够正交（"好基"），算法能找到非常接近 $w$ 的格向量。
    *   如果基向量非正交（"坏基"），返回的向量可能离 $w$ 很远。

---

# 7. 基于格困难问题的密码体制

*   **基础**: 基于高维格 ($n$ 很大) 上的 SVP 或 CVP。
*   **代表体制**:
    *   **GGH**: Goldreich, Goldwasser, Halevi 提出。
    *   **NTRU**: Hoffstein, Pipher, Silverman 提出。
*   **动机**:
    1.  提供不同于因子分解/离散对数困难性的新数学基础。
    2.  运算速度快（线性代数运算），易于硬件/软件实现。
    3.  潜在的抗量子计算能力。

---

# 8. GGH 公钥密码体制

## 流程

| 角色 | 操作 |
| :--- | :--- |
| **Alice (密钥生成)** | 1. **私钥**: 选择一组线性无关且近似正交的"好基" $v_1, \dots, v_n$。<br>2. 选择一个行列式为 $\pm 1$ 的整数矩阵 $U$。<br>3. 计算 $W = UV$。<br>4. **公钥**: $W$ 的行向量 $w_1, \dots, w_n$（这是一组"坏基"）。 |
| **Bob (加密)** | 1. 将消息编码为小整数向量 $m$。<br>2. 选择一个小随机扰动向量 $r$（参数 $\delta$ 范围内）。<br>3. 计算密文 $e = mW + r = \sum m_i w_i + r$。<br>*注：$e$ 不是格点，但非常接近格点 $mW$。* |
| **Alice (解密)** | 1. 利用私钥（好基 $V$）和 Babai 算法计算离 $e$ 最近的格点 $v \in L$。<br>2. 由于 $r$ 很小且 $V$ 正交性好，Babai 算法能有效消除 $r$，得到 $v = mW$。<br>3. 计算 $m = vW^{-1}$ 恢复明文。 |

## 安全性与实例
*   **好基 vs 坏基**: 只有拥有好基才能通过 Babai 算法有效消除误差 $r$。使用坏基（公钥）直接应用 Babai 算法会导致解密错误。
*   **示例**: 二维或三维空间中，好基的基本区域接近矩形/正方体，坏基的基本区域非常狭长。

---

# 9. 格规约算法 (Lattice Reduction Algorithm)

*   **目标**: 给定一个格的任意基（可能很差），寻找一个具有较好性质（向量短、正交性好）的新基。

## 9.1 高斯格规约 (2维)
*   **原理**: 类似于整数的最大公约数算法。交替从一个基向量中减去另一个的倍数，直到无法更短。
*   **步骤**:
    1.  若 $\|v_2\| < \|v_1\|$，交换 $v_1, v_2$。
    2.  计算 $m = \lfloor v_1 \cdot v_2 / \|v_1\|^2 \rceil$。
    3.  若 $m=0$，返回 $v_1, v_2$。
    4.  $v_2 \leftarrow v_2 - m v_1$，转步骤 1。
*   **结果**: 能够找到二维格的最短非零向量（解 SVP）。

## 9.2 LLL 算法 (Lenstra–Lenstra–Lovász)
*   **适用**: 任意维数 $n$。
*   **输出**: "LLL 规约基"。能在多项式时间内找到近似最短向量（近似因子为 $2^{(n-1)/2}$）。
*   **定义 (LLL 规约基)**:
    1.  **大小规约条件 (Size Condition)**: $|\mu_{i,j}| \le 1/2$ (对于所有 $1 \le j < i \le n$)。
    2.  **Lovász 条件**: $\|v_i^*\|^2 \ge (\frac{3}{4} - \mu_{i,i-1}^2)\|v_{i-1}^*\|^2$。
*   **算法流程**:
    *   包含 Size Reduction 步骤（利用 Gram-Schmidt 系数进行约减）和 Swap Step（交换次序以满足 Lovász 条件）。
*   **性质**: 
    *   第一个基向量 $v_1$ 满足 $\|v_1\| \le 2^{(n-1)/4} (\det L)^{1/n}$。
    *   对于小维数，LLL 接近解决 SVP/CVP；对于大维数，效果下降。

---

# 10. LLL 算法在密码分析中的应用

## 10.1 攻击同余体制
*   已知公钥 $q, h$。
*   构造格 $L$ 由 $v_1 = (1, h)$ 和 $v_2 = (0, q)$ 生成。
*   应用 LLL 算法寻找短向量。如果能找到形如 $(f, g)$ 的短向量，则系统被破解。
*   **实例**: $q \approx 10^{12}$ 级别，LLL 可迅速恢复私钥 $f, g$。

## 10.2 攻击背包体制
*   构造矩阵 $A_{M,S}$：包含公钥 $M$ 和目标和 $S$。
*   矩阵形式通常为：
    $$
    \begin{pmatrix}
    2 & 0 & \dots & 0 & M_1 \\
    0 & 2 & \dots & 0 & M_2 \\
    \vdots & \vdots & \ddots & \vdots & \vdots \\
    0 & 0 & \dots & 2 & M_n \\
    1 & 1 & \dots & 1 & S
    \end{pmatrix}
    $$
*   应用 LLL 规约。如果找到形如 $(-1, 1, -1, \dots, 0)$ 的短向量，其分量对应于解向量 $x$。
*   **结论**: 当密度较低 ($n < 300$) 时，背包体制是不安全的。

## 10.3 攻击 GGH 体制
*   Eve 只有公钥（坏基）$W$ 和密文 $e$。
*   攻击步骤：
    1.  对公钥格 $L$ 应用 LLL 算法，得到一个比 $W$ 更好的基（"准好基"）。
    2.  利用这个 LLL 规约基和 Babai 算法去逼近密文 $e$。
    3.  如果维数不够高，Eve 找到的向量 $v$ 将足够接近 $e$，从而恢复明文 $m$。
*   **实例**: 3维 GGH 瞬间被破，得到明文。安全实例需要维数 $500 \sim 1000$，导致密钥过大。