# 第8章 数论 (Number Theory)

## 1. 整除性与除法算法 (Divisibility and the Division Algorithm)

### 整除性 (Divisibility)
*   **定义**：如果 $a = mb$（其中 $m$ 为整数），则非零整数 $b$ **整除 (divides)** 整数 $a$。
*   **记号**：$b \mid a$ 表示 $b$ 整除 $a$，$b$ 是 $a$ 的因子 (divisor)。
    *   示例：$24$ 的正因子为 $1, 2, 3, 4, 6, 8, 12, 24$。

### 性质 (Properties)
*   如果 $a \mid 1$，则 $a = \pm 1$。
*   如果 $a \mid b$ 且 $b \mid a$，则 $a = \pm b$。
*   任何 $b \neq 0$ 都整除 $0$。
*   如果 $a \mid b$ 且 $b \mid c$，则 $a \mid c$。（例：$11 \mid 66$ 且 $66 \mid 198 \Rightarrow 11 \mid 198$）
*   如果 $b \mid g$ 且 $b \mid h$，则对于任意整数 $m$ 和 $n$，有 $b \mid (mg + nh)$。
    *   示例：$b=7, g=14, h=63$。$7 \mid 14$ 且 $7 \mid 63$。则 $7 \mid (3 \times 14 + 2 \times 63)$。

### 除法算法 (The Division Algorithm)
给定任意正整数 $n$ 和任意非负整数 $a$，存在唯一的整数**商 (quotient)** $q$ 和整数**余数 (remainder)** $r$，使得：
$$ a = qn + r \quad 0 \le r < n; \quad q = \lfloor a/n \rfloor $$

---

## 2. 欧几里得算法 (The Euclidean Algorithm)

### 最大公约数 (Greatest Common Divisor, GCD)
*   **互素 (Relatively prime)**：如果两个整数唯一的公有正因子是 1，则称它们是互素的。
*   **定义**：$a$ 和 $b$ 的**最大公约数 (gcd)** 是整除 $a$ 和 $b$ 的最大正整数。记为 $\gcd(a, b)$。
*   等价定义：$\gcd(a, b) = \max[k, \text{such that } k \mid a \text{ and } k \mid b]$。

### 寻找最大公约数
给定整数 $a, b$，寻找 $d = \gcd(a, b)$。

**算法流程**：
1.  $a = q_1b + r_1 \quad (0 < r_1 < b)$
2.  $b = q_2r_1 + r_2 \quad (0 < r_2 < r_1)$
3.  $r_1 = q_3r_2 + r_3 \quad (0 < r_3 < r_2)$
4.  ...
5.  $r_{n-2} = q_n r_{n-1} + r_n \quad (0 < r_n < r_{n-1})$
6.  $r_{n-1} = q_{n+1}r_n + 0$
7.  **结果**：$d = \gcd(a, b) = r_n$

### 贝祖等式 (Bezout’s Identity)
*   **定理 4**：如果 $a$ 和 $b$ 的最大公约数是 $d$，则存在整数 $r$ 和 $s$ 使得：
    $$ d = ar + bs $$
*   这可以通过逆向替换欧几里得算法的步骤得到。

### 扩展欧几里得算法 (Extended Euclidean Algorithm)
用于求解 $d = ax + by$ 中的 $x$ 和 $y$。

**示例**：求 $d = \gcd(365, 1876)$ 并表示为线性组合 $365x + 1876y = d$。

| 步骤 | 等式关系 | 系数 x (coeff. of 365) | 系数 y (coeff. of 1876) |
| :--- | :--- | :--- | :--- |
| init | $1876 = 0 \times 365 + 1 \times 1876$ | 0 | 1 |
| init | $365 = 1 \times 365 + 0 \times 1876$ | 1 | 0 |
| step 1 | $51 = 1876 - 5 \times 365$ | $-5$ | 1 |
| step 2 | $8 = 365 - 7 \times 51$ | $1 - 7(-5) = 36$ | $0 - 7(1) = -7$ |
| step 3 | $3 = 51 - 6 \times 8$ | $-5 - 6(36) = -221$ | $1 - 6(-7) = 43$ |
| step 4 | $2 = 8 - 2 \times 3$ | $36 - 2(-221) = 478$ | $-7 - 2(43) = -93$ |
| step 5 | $1 = 3 - 1 \times 2$ | $-221 - 1(478) = -699$ | $43 - 1(-93) = 136$ |

最终结果：$\gcd(365, 1876) = 1$，且 $1 = -699 \times 365 + 136 \times 1876$。

---

## 3. 模运算 (Modular Arithmetic)

### 定义
如果 $a$ 是整数，$n$ 是正整数，定义 $a \pmod n$ 为 $a$ 除以 $n$ 的余数。整数 $n$ 称为**模数 (modulus)**。
$$ a = qn + r, \quad 0 \le r < n $$
$$ a = \lfloor a/n \rfloor \times n + (a \pmod n) $$
例如：$11 \pmod 7 = 4$; $-11 \pmod 7 = 3$。

### 同余 (Congruence)
如果 $(a \pmod n) = (b \pmod n)$，则称整数 $a$ 和 $b$ **模 $n$ 同余 (congruent modulo n)**，记为 $a \equiv b \pmod n$。
*   **注意**：如果 $a \equiv 0 \pmod n$，则 $n \mid a$。

### 同余的性质
1.  $a \equiv b \pmod n$ 当且仅当 $n \mid (a - b)$。
2.  $a \equiv b \pmod n$ 蕴含 $b \equiv a \pmod n$。
3.  $a \equiv b \pmod n$ 且 $b \equiv c \pmod n$ 蕴含 $a \equiv c \pmod n$。

### 模运算规则
1.  $[(a \pmod n) + (b \pmod n)] \pmod n = (a + b) \pmod n$
2.  $[(a \pmod n) - (b \pmod n)] \pmod n = (a - b) \pmod n$
3.  $[(a \pmod n) \times (b \pmod n)] \pmod n = (a \times b) \pmod n$

**示例**：计算 $11^7 \pmod{13}$
*   $11^2 = 121 \equiv 4 \pmod{13}$
*   $11^4 = (11^2)^2 \equiv 4^2 = 16 \equiv 3 \pmod{13}$
*   $11^7 = 11 \times 11^2 \times 11^4 \equiv 11 \times 4 \times 3 = 132 \equiv 2 \pmod{13}$

### 模运算的性质 (集合 $Z_n$)
定义集合 $Z_n = \{0, 1, \dots, n-1\}$ 为小于 $n$ 的非负整数集。

| 性质 (Property) | 表达式 (Expression) |
| :--- | :--- |
| 交换律 (Commutative Laws) | $(w + x) \pmod n = (x + w) \pmod n$ <br> $(w \times x) \pmod n = (x \times w) \pmod n$ |
| 结合律 (Associative Laws) | $[(w + x) + y] \pmod n = [w + (x + y)] \pmod n$ <br> $[(w \times x) \times y] \pmod n = [w \times (x \times y)] \pmod n$ |
| 分配律 (Distributive Law) | $[w \times (x + y)] \pmod n = [(w \times x) + (w \times y)] \pmod n$ |
| 单位元 (Identities) | $(0 + w) \pmod n = w \pmod n$ <br> $(1 \times w) \pmod n = w \pmod n$ |
| 加法逆元 (Additive Inverse) | 对任意 $w \in Z_n$，存在 $z$ 使得 $w + z \equiv 0 \pmod n$ |

---

## 4. 素数 (Prime Numbers)

*   **定义**：整数 $p > 1$ 是素数，当且仅当它的因子只有 $\pm 1$ 和 $\pm p$。
*   **算术基本定理**：任何整数 $a > 1$ 都可以以唯一的方式分解为：
    $$ a = p_1^{a_1} \times p_2^{a_2} \times \dots \times p_t^{a_t} $$
    其中 $p_1 < p_2 < \dots < p_t$ 为素数，$a_i$ 为正整数。

*   **乘积性质**：
    给定 $a = \prod_{p \in P} p^{a_p}, b = \prod_{p \in P} p^{b_p}$。
    如果 $k = ab$，则 $k = \prod_{p \in P} p^{k_p}$，其中 $k_p = a_p + b_p$。
    如果 $a \mid b$，则对所有 $p$，有 $a_p \le b_p$。

---

## 5. 费马定理与欧拉定理 (Fermat’s and Euler’s Theorems)

### 费马定理 (Fermat’s Theorem)
如果 $p$ 是素数且 $a$ 是不能被 $p$ 整除的正整数，则：
$$ a^{p-1} \equiv 1 \pmod p $$

*   **另一种形式**：如果 $p$ 是素数且 $a$ 是任意正整数，则：
    $$ a^p \equiv a \pmod p $$

### 欧拉函数 (Euler’s Totient Function) $\phi(n)$
*   **定义**：$\phi(n)$ 是小于 $n$ 且与 $n$ 互素的正整数的个数。
*   对于素数 $p$，$\phi(p) = p - 1$。
*   **示例**：
    *   $\phi(37) = 36$ (因为37是素数)。
    *   $\phi(35)$：列出小于35且互素的数，共24个，所以 $\phi(35) = 24$。

### $\phi(n)$ 的计算性质
如果 $n = p \times q$，且 $p, q$ 为素数，则：
$$ \phi(n) = \phi(pq) = \phi(p) \times \phi(q) = (p-1) \times (q-1) $$
$$ = pq - p - q + 1 $$

### 欧拉定理 (Euler’s Theorem)
对于任意互素的 $a$ 和 $n$：
$$ a^{\phi(n)} \equiv 1 \pmod n $$
*   **另一种形式**：
    $$ a^{\phi(n)+1} \equiv a \pmod n $$

### 针对 $n=pq$ 的定理 (Euler's Formula for pq)
设 $p$ 和 $q$ 是不同的素数，且 $g = \gcd(p-1, q-1)$。
则对于所有满足 $\gcd(a, pq) = 1$ 的 $a$：
$$ a^{(p-1)(q-1)/g} \equiv 1 \pmod{pq} $$

**特例**：如果 $p, q$ 是奇素数，则：
$$ a^{(p-1)(q-1)/2} \equiv 1 \pmod{pq} $$

### 推论 (Corollary 3.1)
设 $\{p_i\}$ 为 $n$ 个不同的素数，且 $N = \prod_{i=1}^n p_i$。
则对于所有与 $N$ 互素的 $a$：
$$ a^{\text{lcm}((p_i-1) \mid i \in [1, n])} \equiv 1 \pmod N $$

### 命题 3.4 (关于RSA解的存在性与唯一性)
设 $p, q$ 为不同素数，$e \ge 1$ 满足 $\gcd(e, (p-1)(q-1)) = 1$。
$e$ 在模 $(p-1)(q-1)$ 下有逆元 $d$，即 $de \equiv 1 \pmod{(p-1)(q-1)}$。
则同余方程 $x^e \equiv c \pmod{pq}$ 有唯一解：
$$ x \equiv c^d \pmod{pq} $$

---

## 6. 素性测试 (Testing for Primality)

### Miller-Rabin 算法
测试整数 $n$ 是否为素数：
1.  找到整数 $k, q$ ($k>0, q$ 为奇数)，使得 $n-1 = 2^k q$。
2.  随机选择整数 $a$，$1 < a < n-1$。
3.  如果 $a^q \pmod n = 1$，则返回 "inconclusive" (可能是素数)。
4.  对于 $j = 0$ 到 $k-1$ 做：
    5.  如果 $a^{2^j q} \pmod n = n-1$，则返回 "inconclusive"。
6.  返回 "composite" (合数)。

**性质**：
*   如果 $n$ 是素数，算法总是返回 "inconclusive"。
*   如果 $n$ 是合数，算法返回 "composite" 的概率至少为 $1 - (1/4)^k$ (其中 $k$ 为测试次数)。

**引理**：
1.  如果奇数 $n \ge 3$，则 $n-1 = 2^k q$。
2.  $p$ 为素数，$a < p$，则 $x^2 \equiv 1 \pmod p$ 当且仅当 $x \equiv 1 \pmod p$ 或 $x \equiv -1 \pmod p$。

**命题**：
素数 $p>2$，$p-1=2^k q$。如果是整数 $1<a<p-1$，则：
1) $a^q \equiv 1 \pmod p$ 或者
2) 存在 $j (1 \le j \le k)$ 使得 $a^{2^{j-1}q} \equiv -1 \pmod p$。
如果两者都不满足，则 $p$ 是合数。

**示例**：
*   $n=29$ (素数): 测试通过。
*   $n=221 = 13 \times 17$ (合数):
    *   $a=21$: 返回 "inconclusive" (伪素数)。
    *   $a=5$: 返回 "composite"。

---

## 7. 寻找乘法逆元 (Finding Multiplicative Inverse)

问题：求解 $ax \equiv 1 \pmod n$ 中的 $x = a^{-1}$。

### 方法 1: 欧拉定理
$$ a^{\phi(n)} \equiv 1 \pmod n \Rightarrow a \cdot a^{\phi(n)-1} \equiv 1 \pmod n $$
$$ \therefore x = a^{\phi(n)-1} \pmod n $$

### 方法 2: 扩展欧几里得算法
如果 $\phi(n)$ 未知，使用扩展欧几里得算法求 $x$。

### 求解线性同余方程 $ax \equiv b \pmod n$
**定理**：令 $g = \gcd(a, n)$。如果 $g \mid b$，则方程有 $g$ 个解：
$$ x = [x_1 + t(n/g)] \pmod n, \quad t = 0, 1, \dots, g-1 $$
其中 $x_1$ 是 $(a/g)x \equiv (b/g) \pmod{(n/g)}$ 的解。

**示例**：解 $6x \equiv 4 \pmod{10}$。
*   $g = \gcd(6, 10) = 2$。因为 $2 \mid 4$，有 2 个解。
*   化简方程：$3x \equiv 2 \pmod 5$。
*   解得 $x_1 = 4$。
*   通解：$x = [4 + t(10/2)] \pmod{10} = [4 + 5t] \pmod{10}$。
*   $t=0 \Rightarrow x=4$。
*   $t=1 \Rightarrow x=9$。

---

## 8. 中国剩余定理 (The Chinese Remainder Theorem, CRT)

### 历史
源自《孙子算经》（3-5世纪）：“今有物不知其数，三三数之剩二，五五数之剩三，七七数之剩二，问物几何？”

### 定理 8.6
设 $d_1, \dots, d_t$ 为两两互素的整数，$n = d_1 d_2 \dots d_t$。则：
$f(x) \equiv 0 \pmod n$ 当且仅当 $f(x) \equiv 0 \pmod{d_i}$ 对所有 $1 \le i \le t$ 成立。

### 定理 8.7 (CRT)
设 $d_1, d_2, \dots, d_t$ 为两两互素的整数，$n = \prod d_i$。则方程组：
$$
\begin{cases}
x \equiv x_1 \pmod{d_1} \\
x \equiv x_2 \pmod{d_2} \\
\vdots \\
x \equiv x_t \pmod{d_t}
\end{cases}
$$
在 $[0, n-1]$ 内有唯一解。

**构造解**：
$$ x = \left[ \sum_{i=1}^t \frac{n}{d_i} y_i x_i \right] \pmod n $$
其中 $y_i$ 满足 $\frac{n}{d_i} y_i \equiv 1 \pmod{d_i}$（即 $y_i$ 是 $n/d_i$ 模 $d_i$ 的逆元）。

### CRT 算法
```text
Algorithm CRT (n, d1,..., dt, x1, ..., xt)
    x := 0
    for i := 1 to t do
        yi := (n/di)^(-1) mod di
        x := [x + (n/di) * yi * xi] mod n
    return x
```

### 应用 CRT 求解 $ax \equiv b \pmod n$
如果 $n = d_1 \dots d_t$ 且 $d_i$ 互素：
1.  分别求解 $ax \equiv b \pmod{d_i}$ 得到 $x_i$。
2.  使用 CRT 组合 $x_i$ 得到 $x$。

**示例**：求 $3x \equiv 1 \pmod{10}$。
*   $n=10, d_1=2, d_2=5$。
*   $3x \equiv 1 \pmod 2 \Rightarrow x_1 = 1$。
*   $3x \equiv 1 \pmod 5 \Rightarrow x_2 = 2$。
*   应用 CRT:
    *   $M_1 = 10/2 = 5, M_2 = 10/5 = 2$。
    *   $5y_1 \equiv 1 \pmod 2 \Rightarrow y_1 = 1$。
    *   $2y_2 \equiv 1 \pmod 5 \Rightarrow y_2 = 3$。
    *   $x = (5 \times 1 \times 1 + 2 \times 3 \times 2) \pmod{10} = (5 + 12) \pmod{10} = 17 \pmod{10} = 7$。

---

## 9. 离散对数 (Discrete Logarithms)

### 离散对数问题 (DLP)
设 $p$ 为素数，$a$ 为 $Z_p$ 的原根。给定 $a, b \in Z_p$，寻找 $x$ 使得：
$$ a^x \equiv b \pmod p $$
记为 $x = \log_a b \pmod p$。

*   **原根 (Primitive Root)**：如果 $a$ 是 $Z_p$ 的原根，则 $\{a^1, a^2, \dots, a^{p-1}\}$ 生成 $Z_p$ 的所有非零元素。
*   **困难性**：DLP 是计算困难的，最快的方法大约需要 $L(p) \approx 10^{77}$ 次操作（对于512位 $p$）。

### 使用 CRT 计算 DLP (Pohlig-Hellman Algorithm)
如果 $p-1$ 只有小的素因子，DLP 可以在 $O(\log_2 p)$ 时间内解决。

#### 情形 1: $p = 2^n + 1$
求解 $y = a^x \pmod p$。
1.  设 $x$ 的二进制表示为 $(b_{n-1}, \dots, b_0)_2$。
2.  确定最低位 $b_0$：
    计算 $y^{\frac{p-1}{2}} \pmod p$。若为 1 则 $b_0=0$，若为 -1 则 $b_0=1$。
3.  确定下一位 $b_1$：
    令 $z = y \cdot a^{-b_0} = a^{x_1} \pmod p$（其中 $x_1$ 移除了 $b_0$）。
    计算 $z^{\frac{p-1}{4}} \pmod p$ 来确定 $b_1$。
4.  重复此过程确定所有位。

#### 情形 2: 任意 $p$ (一般化)
如果 $p-1 = p_1^{n_1} p_2^{n_2} \dots p_k^{n_k}$。
通过 CRT，求解 $x \pmod{p-1}$ 等价于分别求解 $x \pmod{p_i^{n_i}}$。

**步骤 (对于每个 $p_i^{n_i}$)**：
1.  设 $x \pmod{p_i^{n_i}}$ 的 $p_i$ 进制表示为 $(b_{n_i-1}, \dots, b_0)_{p_i}$。
2.  确定 $b_0$：
    计算 $y^{\frac{p-1}{p_i}} \pmod p$。将其与 $a^{\frac{p-1}{p_i} \cdot k}$ 比较，确定 $k = b_0$。
3.  确定 $b_1, \dots$：
    利用 $z = y \cdot a^{-b_{k-1}} \pmod p$ 迭代求解。

**示例**：$p=601, a=7, y=262$，求 $x$。
*   $p-1 = 600 = 2^3 \times 3 \times 5^2$。
*   分别求解 $x \pmod{2^3}$, $x \pmod 3$, $x \pmod{5^2}$。
*   **计算 $x \pmod{2^3}$** (即 $x \pmod 8$):
    *   结果：$x \equiv 2 \pmod 8$。
*   **计算 $x \pmod 3$**:
    *   结果：$x \equiv 2 \pmod 3$。
*   **计算 $x \pmod{25}$**:
    *   结果：$x \equiv 1 \pmod{25}$。
*   **合并结果 (CRT)**:
    *   $x \equiv 2 \pmod 8$
    *   $x \equiv 2 \pmod 3$
    *   $x \equiv 1 \pmod{25}$
    *   解得 $x = 26$。
*   验证：$7^{26} \pmod{601} = 262$。

---

## 作业 (Assignments)

1.  令 $p=17, g=3$。
    *   求 $g$ 在 $Z_p$ 中的阶 (order)。
    *   找出 $Z_p$ 的所有原根。
2.  分别使用费马定理和欧几里得算法求解 $22x \equiv 1 \pmod{37}$ 中的 $x$。
3.  找出 $6x \equiv 9 \pmod{21}$ 的所有解。
4.  考虑方程组：
    $x \pmod p = x_1$ 或 $p - x_1$
    $x \pmod q = x_2$ 或 $q - x_2$
    其中 $n = pq$ ($p, q$ 为素数)。证明给出的四个解 $z_1, z_2, z_3, z_4$ 满足 $z_4 = n - z_1$ 和 $z_3 = n - z_2$。
5.  利用上一题的结果，求解 $x^2 \equiv 4 \pmod{77}$ 的4个解。（先求 $x^2 \equiv 4 \pmod 7$ 和 $x^2 \equiv 4 \pmod{11}$ 的解）。
6.  其他作业编号：1, 2, 3, 4, 6, 8, 9, 12, 19, 20 (对应教材章节习题)。