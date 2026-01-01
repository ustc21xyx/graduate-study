### **Problem 8.1**

a.  假设存在列表中的素数 $p_m$ 能整除 $X$。既然 $p_m$ 能整除乘积 $p_1 p_2 \dots p_n$，那么它也必须能整除 $X - (p_1 p_2 \dots p_n)$，即 $p_m \mid 1$。这对于任何素数 $p_m$ 都是不可能的，因此假设不成立。

b.  $X$ 是一个大于1的整数，必然有素数因子，记为 $P$。由(a)可知，$P$ 不可能在 $\{p_1, \dots, p_n\}$ 之中。所以 $P$ 是一个新发现的素数。若记 $P = p_m$，则其索引 $m$ 必大于 $n$。

c.  采用反证法。若素数集合是有限的 $\{p_1, \dots, p_n\}$，则可以构造数 $X = 1 + p_1 p_2 \dots p_n$。此数 $X$ 必有一个素因子 $P$，$P$ 不属于该集合。这与该集合包含所有素数的假设相矛盾。故素数有无限个。

d.  构造 $X = 1 + p_1 p_2 \dots p_n$。令 $P$ 为 $X$ 的最小素因子。我们已知 $P > p_n$。而 $p_{n+1}$ 是大于 $p_n$ 的最小素数，因此 $p_{n+1} \le P$。又因为 $P$ 是 $X$ 的一个因子，有 $P \le X$。结合可得 $p_{n+1} \le X = 1 + p_1 p_2 \dots p_n$。

---

### **Problem 8.2**

a.  事件 $\gcd(a, b) = d$ 等价于 $d|a$，$d|b$ 且 $\gcd(a/d, b/d) = 1$。
    $$ \Pr[d|a \text{ and } d|b] = \frac{1}{d} \cdot \frac{1}{d} = \frac{1}{d^2} $$
    $$ \Pr\left[\gcd\left(\frac{a}{d}, \frac{b}{d}\right) = 1\right] = P $$
    因此，$\Pr[\gcd(a, b) = d] = P \cdot \frac{1}{d^2} = P/d^2$。

b.  所有可能结果的概率之和为1：
    $$ \sum_{d=1}^{\infty} \Pr[\gcd(a, b) = d] = 1 \implies \sum_{d=1}^{\infty} \frac{P}{d^2} = 1 $$
    $$ P \left( \sum_{d=1}^{\infty} \frac{1}{d^2} \right) = 1 $$
    利用 $\sum_{i=1}^{\infty} 1/i^2 = \pi^2/6$：
    $$ P \cdot \frac{\pi^2}{6} = 1 \implies P = \frac{6}{\pi^2} $$

---

### **Problem 8.3**
设 $d = \gcd(n, n+1)$。那么 $d$ 既是 $n$ 的因子，也是 $n+1$ 的因子。根据整除的性质，$d$ 必须也能整除它们的差。
$$ d \mid ((n+1) - n) \implies d \mid 1 $$
唯一能整除1的正整数是1，故 $\gcd(n, n+1) = 1$。

---

### **Problem 8.4**
根据费马小定理，对于素数11，有 $3^{10} \equiv 1 \pmod{11}$。
指数 $201$ 可以分解为 $201 = 20 \times 10 + 1$。
$$ 3^{201} = (3^{10})^{20} \cdot 3^1 \equiv 1^{20} \cdot 3 \pmod{11} \equiv 3 \pmod{11} $$

---

### **Problem 8.6**
对于素数模29，费马小定理给出 $x^{28} \equiv 1 \pmod{29}$。
指数 $85$ 可以分解为 $85 = 3 \times 28 + 1$。
$$ x^{85} = (x^{28})^3 \cdot x^1 \equiv 1^3 \cdot x \equiv x \pmod{29} $$
因此，原方程 $x^{85} \equiv 6 \pmod{29}$ 简化为 $x \equiv 6 \pmod{29}$。解为 $x=6$。

---

### **Problem 8.8**
模数 $n=35$ 是合数，使用欧拉定理。
$\phi(35) = \phi(5)\phi(7) = 4 \times 6 = 24$。所以 $x^{24} \equiv 1 \pmod{35}$。
指数 $85 = 3 \times 24 + 13$。
$$ x^{85} = (x^{24})^3 \cdot x^{13} \equiv 1^3 \cdot x^{13} \equiv x^{13} \pmod{35} $$
方程变为 $x^{13} \equiv 6 \pmod{35}$。为求 $x$，需找到13在模24下的逆元。
$13 \times 13 = 169 = 7 \times 24 + 1$，所以13的逆元是13。
对方程两边取13次方：
$$ (x^{13})^{13} \equiv 6^{13} \pmod{35} \implies x \equiv 6^{13} \pmod{35} $$
计算 $6^{13} \pmod{35}$。注意到 $6^2 = 36 \equiv 1 \pmod{35}$。
$$ 6^{13} = (6^2)^6 \cdot 6 \equiv 1^6 \cdot 6 \equiv 6 \pmod{35} $$
所以 $x=6$。

---

### **Problem 8.9**
对于 $n > 2$，$\phi(n)$ 为偶数可分两种情况：
1.  若 $n$ 存在奇素数因子 $p$，则 $n=p^k m$。$\phi(n) = \phi(p^k)\phi(m)$。由于 $p-1$ 是偶数，$\phi(p^k) = p^{k-1}(p-1)$ 是偶数，从而 $\phi(n)$ 是偶数。
2.  若 $n$ 不存在奇素数因子，则 $n=2^k$。因 $n > 2$，所以 $k \ge 2$。$\phi(2^k) = 2^{k-1}$。当 $k \ge 2$ 时，$k-1 \ge 1$，$2^{k-1}$ 为偶数。

---

### **Problem 8.12**
给定 $a$ 的素数分解 $a = p_1^{a_1} p_2^{a_2} \dots p_t^{a_t}$。
由于各项 $p_i^{a_i}$ 两两互质，可利用 $\phi$ 函数的积性：
$$ \phi(a) = \phi(p_1^{a_1}) \cdot \phi(p_2^{a_2}) \cdot \dots \cdot \phi(p_t^{a_t}) $$
再对每一项应用素数幂的公式 $\phi(p^k) = p^{k-1}(p-1)$：
$$ \phi(p_i^{a_i}) = p_i^{a_i-1}(p_i-1) $$
代入上式，即得：
$$ \phi(a) = \prod_{i=1}^{t} [p_i^{a_i-1}(p_i - 1)] $$

---

### **Problem 8.19**
该问题可建模为求解一个同余方程组，其中 $x$ 为天数：
$$ \begin{cases} x \equiv 3 \pmod 4 \\ x \equiv 5 \pmod 6 \\ x \equiv 1 \pmod 5 \\ x \equiv 0 \pmod 7 \end{cases} $$
(已简化，去除了 $x \equiv 5 \pmod 6$ 蕴含的冗余条件)
解 $x \equiv 3 \pmod 4$ 和 $x \equiv 5 \pmod 6$ 得 $x \equiv 11 \pmod{12}$。
再结合 $x \equiv 1 \pmod 5$ 解得 $x \equiv 11 \pmod{60}$。
最后，解 $x \equiv 11 \pmod{60}$ 和 $x \equiv 0 \pmod 7$：
$$ 60k + 11 \equiv 0 \pmod 7 \implies 4k + 4 \equiv 0 \pmod 7 \implies k+1 \equiv 0 \pmod 7 $$
这给出 $k \equiv 6 \pmod 7$。取最小非负整数 $k=6$，得 $x = 60(6) + 11 = 371$。
所以，第371天是他们首次全部停课的日子。

---

### **Problem 8.20**
寻找模25的原根，即寻找阶为 $\phi(25) = 20$ 的元素。
要验证 $g$ 的阶是20，只需验证 $g^4 \not\equiv 1 \pmod{25}$ 且 $g^{10} \not\equiv 1 \pmod{25}$。
测试 $g=2$：
-   $2^4 = 16 \not\equiv 1 \pmod{25}$
-   $2^{10} = 1024 \equiv -1 \not\equiv 1 \pmod{25}$
因此，2是模25的一个原根。
其他原根的形式为 $2^k \pmod{25}$，其中 $\gcd(k, 20) = 1$。
$k \in \{1, 3, 7, 9, 11, 13, 17, 19\}$。
计算这些幂，得到原根集合为 **{2, 3, 8, 12, 13, 17, 22, 23}**。
例如：$2^3=8$，$2^7=128 \equiv 3$，$2^9 \equiv 12$，$2^{11} \equiv -2 \equiv 23$，等等。