# 第10章 其他公钥密码体制 (Other Public Key Cryptosystem)

**授课教师**：苗付友 (mfy@ustc.edu.cn)

---

## 10.1 基于 DLP 的其他密码体制 (Other DLP based Cryptosystem)

### 10.1.1 离散对数问题 (Recap DLP)

*   **DLP 定义**：给定素数 $p$ 的本原根 (primitive root) $a$ 和整数 $b$，寻找整数 $x$ 使得：
    $$b \equiv a^x \pmod p$$
*   **计算难度 (Time Complexity)**：
    $$T = e^{(\ln p \ln \ln p)^{\frac{1}{2}}}$$
    *   若 $p$ 为 200 位，计算 $T \approx 2.7 \times 10^{11} \mu s$，耗时约 2-3 天。
    *   若 $p$ 为 664 位，$T \approx 1.2 \times 10^{23}$，耗时约 $2.739 \times 10^9$ 年。
*   **DLP 与 DHP**：
    *   **DHP (Diffie-Hellman Problem)**：$g$ 是 $F_p$ 的生成元，给定 $g^x \pmod p$ 和 $g^y \pmod p$，求 $g^{xy} \pmod p$。
    *   **关系**：
        *   DLP $\rightarrow$ DHP (解决了 DLP 就能解决 DHP)
        *   DLP $=?$ DHP (DLP 是否等价于 DHP 尚无定论)

### 10.1.2 Diffie-Hellman 密钥交换 (Diffie-Hellman Key Exchange)

*   **流程**：
    1.  Alice 和 Bob 共享大素数 $q$ 和整数 $\alpha$ ($\alpha < q$ 且为 $q$ 的本原根)。
    2.  Alice 生成私钥 $X_A < q$，计算公钥 $Y_A = \alpha^{X_A} \pmod q$。
    3.  Bob 生成私钥 $X_B < q$，计算公钥 $Y_B = \alpha^{X_B} \pmod q$。
    4.  双方交换公钥。
    5.  Alice 计算共享密钥 $K = (Y_B)^{X_A} \pmod q$。
    6.  Bob 计算共享密钥 $K = (Y_A)^{X_B} \pmod q$。
    *   注：$K = \alpha^{X_B X_A} \pmod q = \alpha^{X_A X_B} \pmod q$。
*   **安全性**：易受**中间人攻击 (Man-in-the-middle attack)** 威胁。

### 10.1.3 Pohlig-Hellman 加密 (Pohlig-Hellman Encryption)

*   **机制**：安全性依赖于 DHP。
*   **加密 (Encryption)**：
    $$c = m^e \pmod p$$
*   **解密 (Decryption)**：
    $$m = c^d = (m^e)^d \pmod p$$
*   **参数要求**：
    *   $ed \equiv 1 \pmod {\varphi(p)}$，其中 $\varphi(p)=p-1$ (Euler's totient function)。
    *   由于 $p$ 已知，$\varphi(p)$ 已知，因此 $e$ 和 $d$ 都必须保密。
*   **示例**：
    *   $p = 11, \varphi(p) = 10, d = 7$
    *   计算 $e = d^{-1} = 7^{-1} \pmod{10} = 3$
    *   设 $m = 5$：
        *   加密：$c = 5^3 \pmod{11} = 125 \pmod{11} = 4$
        *   解密：$m = 4^7 \pmod{11} = 16384 \pmod{11} = 5$

### 10.1.4 ElGamal 密码体制 (ElGamal Cryptosystem)

A 和 B 共享大素数 $p$ 和本原根 $a$。A 发送消息 $m$ 给 B ($0 \le m \le p-1$)。

#### 过程
1.  **加密 (Encryption)**：
    *   A 选择随机数 $k \in [1, p-1]$ (A 的临时私钥/Ephemeral private key)。
    *   A 获取 B 的公钥 $Y_B = a^{x_B} \pmod p$ ($x_B$ 为 B 的私钥)。
    *   计算：
        $$K = (Y_B)^k \pmod p \quad (\text{即 } K = (a^{x_B})^k \pmod p)$$
        $$c_1 = a^k \pmod p \quad (\text{A 的临时公钥})$$
        $$c_2 = mK \pmod p$$
    *   密文：$(c_1, c_2)$
2.  **解密 (Decryption)**：
    *   B 恢复 $K$：$K = c_1^{x_B} \pmod p = a^{kx_B} \pmod p$
    *   B 恢复 $m$：$m = (c_2 / K) \pmod p = c_2 K^{-1} \pmod p$

#### 特性与安全性
1.  **k 不可重复使用**：
    *   如果对不同消息 $m_1, m_2$ 使用相同的 $k$，则 $c_{1,1} = c_{1,2} = a^k$。
    *   会有 $m_1/m_2 = c_{2,1}/c_{2,2} \pmod p$。若已知 $m_1$，则可求出 $m_2$（**易受已知明文攻击**）。
2.  **概率性加密 (Probabilistic)**：
    *   由于随机数 $k$ 的存在，同一明文在不同时间可能被加密成不同的密文。
3.  **加密效率**：
    *   **50% 加密比率**：明文大小是密文大小的一半（密文由 $c_1, c_2$ 两部分组成）。
4.  **依赖基础**：DLP/DHP。

#### 示例
*   参数：$p=17, \alpha=3, x_A=2, x_B=5$。A 发送 $m=11$ 给 B。
*   B 的公钥：$Y_B = 3^5 \pmod{17} = 5$。
*   A 选择 $k=7$：
    *   $K = (Y_B)^k = 5^7 \pmod{17} = 10$
    *   $c_1 = \alpha^k = 3^7 \pmod{17} = 11$
    *   $c_2 = mK = 11 \times 10 \pmod{17} = 8$
    *   密文 $C = (11, 8)$
*   B 解密：
    *   $K = c_1^{x_B} = 11^5 \pmod{17} = 10$
    *   $K^{-1} \pmod{17} \rightarrow 10 K^{-1} \equiv 1 \pmod{17} \rightarrow K^{-1} = 12$
    *   $m = c_2 K^{-1} = 8 \times 12 \pmod{17} = 11$

---

## 10.2 椭圆曲线 (Elliptical Curve)

### 概述
*   **ECC 优势**：RSA 和 DH 需要非常大的模数，导致计算繁重、存储需求大。ECC 可以在更小的安全参数下提供同等安全级别。
*   **阿贝尔群 (Abelian Group) $\{G, *\}$ 定义**：
    *   A1 **封闭性 (Closure)**: $a, b \in G \Rightarrow a * b \in G$
    *   A2 **结合律 (Associative)**: $a * (b * c) = (a * b) * c$
    *   A3 **单位元 (Identity)**: 存在 $e \in G$，使得 $\forall a \in G, a * e = e * a = a$
    *   A4 **逆元 (Inverse)**: $\forall a \in G$，存在 $a' \in G$，使得 $a * a' = a' * a = e$
    *   A5 **交换律 (Commutative)**: $a * b = b * a$

### 10.2.1 实数域上的椭圆曲线 (Elliptical Curve over Real Number)

*   **Weierstrass 方程**：
    $$y^2 + axy + by = x^3 + cx^2 + dx + e$$
*   **简化形式**：
    $$E(a,b): y^2 = x^3 + ax + b$$
    *   条件：$4a^3 + 27b^2 \neq 0$ (保证有互异的解/非奇异)。
*   **群结构**：
    *   点集：$E(a,b)$ 上的所有点 $(x,y)$ 加上无穷远点 $\boldsymbol{O}$。
    *   运算：点加法 $+$。
    *   单位元：$\boldsymbol{O}$ (无穷远点)。
*   **几何运算规则**：
    1.  **单位元**：$P + \boldsymbol{O} = P$。
    2.  **逆元 (Inverse)**：$P(x,y)$ 的逆元是 $-P(x, -y)$（关于 x 轴对称）。$P + (-P) = \boldsymbol{O}$。
    3.  **点加 (Add)**：$P \neq Q$。连接 $P, Q$ 的直线与曲线交于第三点 $R'$，则 $P+Q = R$（$R$ 为 $R'$ 关于 x 轴的对称点，即 $-R'$）。
    4.  **倍点 (Double)**：$P + P = 2P$。过点 $P$ 做切线，与曲线交于点 $S'$，则 $2P = -S'$（$S$ 为 $S'$ 关于 x 轴的对称点）。

*   **代数描述 (Algebraic Description)**：
    *   直线 $g$ 斜率 $s$：
        *   若 $P \neq Q$ (点加)：$s = \frac{y_Q - y_P}{x_Q - x_P}$
        *   若 $P = Q$ (倍点)：$s = \frac{3x_P^2 + a}{2y_P}$
    *   结果点 $R(x_R, y_R)$ ($R = P+Q$)：
        $$x_R = s^2 - x_P - x_Q$$
        $$y_R = -y_P + s(x_P - x_R) \quad \text{或者} \quad y_R = -(s \cdot x_R + y_0)$$

### 10.2.2 有限域上的椭圆曲线 (Elliptical Curve over Finite Field)

#### 1. 模 $p$ 上的椭圆曲线 (EC over $F_p$)
*   方程：$y^2 = x^3 + ax + b \pmod p$
*   适合软件实现。
*   包含点 $(x,y)$ 和单位元 $\boldsymbol{O}$。
*   示例 $E_{23}(1,1)$ ($p=23, y^2=x^3+x+1$)：
    *   条件检测：$4 \times 1^3 + 27 \times 1^2 = 31 \equiv 8 \neq 0 \pmod{23}$。
    *   **阶 (Order)**：群中点的数量 $n$。
    *   $E_{23}(1,1)$ 表格显示有点 $(0,1), (0,22), (1,7) \dots$ 等。

#### 2. 模 $2^n$ 上的椭圆曲线 (EC over $GF(2^n)$)
*   定义：$2^n$ 个多项式，系数为 $0$ 或 $1$。
*   形式：$y^2 + xy = x^3 + ax^2 + b$
    *   变量 $x, y \in GF(2^n)$，系数 $a, b \in GF(2^n)$。
*   适合硬件实现。
*   示例 $E_{2^4}(g^4, 1)$：使用 $f(x)=x^4+x+1$ 定义 $GF(2^4)$。

### 10.2.3 运算示例 (Example of Operation)

**$E_{11}(1, 6): y^2 = x^3 + x + 6 \pmod{11}$**
*   基点 $P=(2, 4)$
*   **计算 $2P = P+P$**：
    *   斜率 $s = \frac{3(2)^2 + 1}{2(4)} = \frac{13}{8} = \frac{2}{8} = 2 \cdot 8^{-1}$。
    *   在 mod 11 下，$8^{-1}=7$ (因 $7 \times 8 = 56 = 1 \pmod{11}$)。
    *   $s = 2 \cdot 7 = 14 \equiv 3$。
    *   $x_{2P} = s^2 - 2x_P = 3^2 - 2(2) = 9 - 4 = 5$。
    *   $y_{2P} = s(x_P - x_{2P}) - y_P = 3(2 - 5) - 4 = 3(-3) - 4 = -9 - 4 = -13 \equiv 9$。
    *   结果：$2P = (5, 9)$。
*   **计算 $3P = 2P+P$** ($P_1=(2,4), P_2=(5,9)$)：
    *   斜率 $s = \frac{9-4}{5-2} = \frac{5}{3} = 5 \cdot 3^{-1}$。
    *   $3^{-1} \pmod{11} = 4$。
    *   $s = 5 \cdot 4 = 20 \equiv 9$。
    *   $x_{3P} = s^2 - x_P - x_{2P} = 81 - 2 - 5 = 74 \equiv 8$。
    *   $y_{3P} = s(x_P - x_{3P}) - y_P = 9(2-8) - 4 = 9(-6) - 4 = -54 - 4 = -58 \equiv 8$。
    *   结果：$3P = (8, 8)$。

---

## 10.3 椭圆曲线密码学 (Elliptical Curve Cryptography)

### 10.3.1 椭圆曲线离散对数问题 (ECDLP)

*   **定义**：
    *   $P$ 是某 EC 上的基点。
    *   **DLP on EC**：给定 $P$ 和 $Q$，寻找整数 $k$ 使得 $Q = kP$ (即 $P$ 加 $k$ 次)。
    *   **DHP on EC**：给定 $Q_1 = k_1 P$ 和 $Q_2 = k_2 P$，求 $Q = k_1 k_2 P$。
*   **难度**：已知 $P, k$ 求 $Q$ 很简单；已知 $P, Q$ 求 $k$ 很困难。

### 10.3.2 ECC 基础与安全性

*   **定义**：
    *   有限域上的 EC。
    *   参数 $a, b$ 定义曲线。
    *   基点 (Base point) $\boldsymbol{G}$，阶为 $n$ (即 $n\boldsymbol{G} = \boldsymbol{O}$)。
*   **密钥生成**：
    *   选择私钥 $d < n$。
    *   计算公钥 $\boldsymbol{Q} = d\boldsymbol{G}$。
*   **安全性**：
    *   基于 ECDLP。
    *   目前已知最快算法是 Pollard rho 算法。
    *   **优势**：相比 RSA/FAC，ECC 密钥更短，计算更高效。

### 10.3.3 ECC 应用 (Applications)

#### 1. Diffie-Hellman 密钥交换 (ECDH)
*   **协议**：
    *   共享参数：$EC_p(a,b)$，基点 $\boldsymbol{G}$，阶 $n$。
    *   A 选择私钥 $a < n$，公钥 $\boldsymbol{Q}_A = a\boldsymbol{G}$。
    *   B 选择私钥 $b < n$，公钥 $\boldsymbol{Q}_B = b\boldsymbol{G}$。
    *   交换公钥。
    *   共享密钥计算：
        *   A: $K = a(\boldsymbol{Q}_B) = ab\boldsymbol{G}$
        *   B: $K = b(\boldsymbol{Q}_A) = ba\boldsymbol{G}$
*   **示例** ($p=211, E_p(0,-4), \boldsymbol{G}=(2,2), n=211$)：
    *   A: 私钥 $n_A=121$, 公钥 $\boldsymbol{Q}_A=121(2,2)=(115, 48)$。
    *   B: 私钥 $n_B=203$, 公钥 $\boldsymbol{Q}_B=203(2,2)=(130, 203)$。
    *   密钥 $K = 121(130, 203) = 203(115, 48) = (161, 169)$。

#### 2. Massey-Omura 密码体制
*   **前提**：EC 上的点数 $n$ 为素数。
*   **密钥**：
    *   A: 加密钥 $e_A$, 私钥 $d_A$，满足 $e_A d_A \equiv 1 \pmod n$。
    *   B: 加密钥 $e_B$, 私钥 $d_B$，满足 $e_B d_B \equiv 1 \pmod n$。
*   **流程** (三次传递)：
    1.  A 将消息 $m$ 嵌入为点 $\boldsymbol{P}_m$。发送 $e_A \boldsymbol{P}_m$ 给 B。
    2.  B 加密：发送 $e_B (e_A \boldsymbol{P}_m)$ 给 A。
    3.  A 解密自己的一层：$d_A (e_B e_A \boldsymbol{P}_m) = e_B \boldsymbol{P}_m$，发送给 B。
    4.  B 解密：$d_B (e_B \boldsymbol{P}_m) = \boldsymbol{P}_m$。

#### 3. ElGamal 加密 (ECC 版本)
*   **设置**：基点 $\boldsymbol{G}$，阶 $n$。B 的私钥 $b$，公钥 $b\boldsymbol{G}$。
*   **流程**：
    1.  A 将 $m$ 嵌入 $\boldsymbol{P}_m$。
    2.  A 选随机数 $k$。
    3.  A 发送：$(k\boldsymbol{G}, \boldsymbol{P}_m + k(b\boldsymbol{G}))$。
    4.  B 解密：计算第二部分减去 $b$ 倍的第一部分。
        $$(\boldsymbol{P}_m + k b \boldsymbol{G}) - b(k\boldsymbol{G}) = \boldsymbol{P}_m$$

### 10.3.4 ECC 加密 (General Encryption over ECC)

与 ElGamal 类似，标准描述：
1.  **准备**：$F_q$, $E_q(a,b)$, 基点 $\boldsymbol{G}$ 阶为 $n$。
2.  **B 的密钥**：私钥 $n_B < n$，公钥 $\boldsymbol{P}_B = n_B \times \boldsymbol{G}$。
3.  **A 加密**：
    *   将消息 $m$ 嵌入为点 $\boldsymbol{P}_m$。
    *   选择随机数 $k$ ($0 < k < n$)。
    *   密文 $\boldsymbol{C}_m = \{k\boldsymbol{G}, \boldsymbol{P}_m + k\boldsymbol{P}_B\}$。
4.  **B 解密**：
    *   $\boldsymbol{P}_m + k\boldsymbol{P}_B - n_B(k\boldsymbol{G}) = \boldsymbol{P}_m + k(n_B \boldsymbol{G}) - n_B k \boldsymbol{G} = \boldsymbol{P}_m$。

**示例**：
*   $p=751, E_p(-1, 188), \boldsymbol{G}=(0, 376)$。
*   消息嵌入 $\boldsymbol{P}_m = (562, 201)$。
*   B 公钥 $\boldsymbol{P}_B = (201, 5)$。
*   A 选择 $k=386$。
    *   $k\boldsymbol{G} = 386(0, 376) = (676, 558)$。
    *   $k\boldsymbol{P}_B = 386(201, 5) = (385, 328)$。
    *   $\boldsymbol{P}_m + k\boldsymbol{P}_B = (562, 201) + (385, 328) = (385, 328)$ (原文数据如此)。
    *   密文 $\boldsymbol{C}_m = \{(676, 558), (385, 328)\}$。

### 密钥长度对比 (Security Comparison)

| Symmetric Key | RSA (bits) | ECC (bits) |
| :--- | :--- | :--- |
| 80 | 1024 | 160-223 |
| 112 | 2048 | 224-255 |
| 128 | 3072 | 256-383 |
| 192 | 7680 | 384-511 |
| 256 | 15360 | 512+ |

---

## 作业与测验 (Assignments & Quiz)

### Assignments
*   **10.1** DH Key Exchange ($q=157, a=5$).
    *   a. Given $X_A=15$, find $Y_A$.
    *   b. Given $X_B=27$, find $Y_B$.
    *   c. Find shared secret.
*   **10.2** DH Key Exchange ($q=23, a=5$).
    *   a. Given $Y_B=10$, find $X_B$.
    *   b. Given $Y_A=8$, find shared key $K$.
    *   c. Show 5 is primitive root of 23.
*   **10.3** Protocol analysis: What if participants send $x^a$ instead of $a^x$? Can Eve break it?
*   **10.6** ElGamal ($q=157, a=5$).
    *   a. $Y_B=10, k=3, M=9$. Find Ciphertext.
    *   b. If $C=(25, C_2)$ for $M=9$, find $C_2$.
*   **10.10** Real curve $y^2 = x^3 - (17/12)x + 1$. $P=(0,1), Q=(1.5, 1.5)$. Find $P+Q$ and $2P$.
*   **10.12** Finite field curve $E_7(2,1): y^2 = x^3 + 2x + 1 \pmod 7$. Determine all points.
*   **10.13** Negatives of points over $Z_7$: $P=(3,5), Q=(2,5), R=(5,0)$.
*   **10.15** ECC Encryption ($E_{11}(1,7), G=(3,2), n_B=7$).
    *   a. Find $P_B$.
    *   b. Encrypt $P_m=(10,7)$ with $k=5$. Find $C_m$.
    *   c. Show recovery calculation.

### Quiz
1.  **Extended Euclidean Algorithm**: Solve $2x = 10 \pmod{14}$.
2.  **Chinese Remainder Theorem**: Solve $3x = 9 \pmod{15}$.
3.  **RSA Signature**: Let $p=17, q=11$, public key $(3, 187)$. Find private key to sign $m=8$, and find the signature.