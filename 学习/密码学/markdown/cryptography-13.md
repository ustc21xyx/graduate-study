# 现代密码学理论与实践
**Chapter 13: Authentication, Signature & Secret Sharing (认证、签名与秘密共享)**

**讲师：** 苗付友 (mfy@ustc.edu.cn)
**个人主页：** http://202.38.64.11/~mfy
**网络视频：** http://wlkt.ustc.edu.cn/video/detail_3363_0.htm

---

# 目录 (Outline)

1.  **认证 (Authentication)**
2.  **签名 (Signature)**
    *   2.1 DSS - 数字签名标准 (Digital Signature Standard)
    *   2.2 基于公钥的签名 (Public key based Signature)
3.  **秘密共享 (Secret Sharing)**
    *   3.1 基于对称多项式 (Symmetric polynomial based)
    *   3.2 离散对数问题 (DLP)
    *   3.3 (t,n)-门限秘密共享 ((t,n)-threshold secret sharing)

---

# 1. 认证 (Authentication)

认证是一种验证通信有效性和真实性的方法，包括**身份认证**和**消息认证**，以保护通信的完整性。

**功能：**
*   消息的真实性 (Authenticity of message)
*   数据的真实性 (Authenticity of data)
*   接收方的不可否认性 (Irrepudiation of the recipient)
*   发送方的不可否认性 (Irrepudiation of the sender)
*   及时性 (Timeliness)

## 认证的基本方法 (Basic methods of authentication)

*   **单向认证 (One-way authentication)**
    *   通过对称加密 (Symmetrical encryption)
    *   通过公钥 (Public key):
        *   验证 A：B 发送给 A 一个随机数 $r$，A 用私钥加密 $r$，B 用 A 的公钥验证 $r$ 的加密结果。
*   **双向认证 (Two-way authentication)**
    *   通过对称加密 (3次握手，3 hand-shaking)
    *   通过公钥：A, B 使用不同的 $r$。
*   **可信第三方 (TTP) 认证**
    *   通过 KDC (密钥分发中心)
    *   通过 DASS (分布式认证安全服务)
*   **群组认证 (Group Authentication)**
    *   一次认证一组用户

## 双向认证协议 (Two-way authentication protocols)

### Needham-Schroeder 协议 (Needham-Schroeder Protocol)

基于 TTP 的早期认证协议之一，KDC 为 A 和 B 生成会话密钥。

**符号定义：**
*   $ID_A, ID_B$: A 和 B 的身份
*   $N_1, N_2$: 随机数 (nonce)
*   $Ks$: 会话密钥；$f$: 某种函数
*   $Ka$: A 和 KDC 之间的共享密钥
*   $Kb$: B 和 KDC 之间的共享密钥

**协议流程：**
1.  $A \rightarrow KDC: ID_A || ID_B || N_1$
2.  $KDC \rightarrow A: E_{Ka}[Ks || ID_B || N_1 || E_{Kb}[Ks || ID_A] ]$
3.  $A \rightarrow B: E_{Kb}[Ks || ID_A]$
4.  $B \rightarrow A: E_{Ks}[N_2]$
5.  $A \rightarrow B: E_{Ks}[f(N_2)]$

**特点与缺陷：**
*   用于 A 和 B 之间的会话密钥分发。
*   **易受重放攻击 (Replay attack)**：如果旧的会话密钥 $Ks$ 泄露，攻击者可以通过重发消息 (3) 发起攻击。
*   B 需要认证 A。
*   **改进方法：**
    *   添加时间戳 (Timestamp) - Denning 81
    *   使用随机数 (Nonce) - Neuman 93

### Denning 协议 (Denning’s protocol)

**Denning 81:**
1.  $A \rightarrow KDC: ID_A || ID_B$
2.  $KDC \rightarrow A: E_{Ka}[Ks || ID_B || T || E_{Kb}[Ks || ID_A || T] ]$
3.  $A \rightarrow B: E_{Kb}[Ks || ID_A || T]$
4.  $B \rightarrow A: E_{Ks}[N_1]$
5.  $A \rightarrow B: E_{Ks}[f(N_1)]$

**及时性验证：**
A 和 B 通过以下方式验证及时性：
$|Clock - T| < \Delta t_1 + \Delta t_2$
*   $\Delta t_1$: KDC 与本地时钟的时间差
*   $\Delta t_2$: 网络延迟

### Neuman 协议 (Neuman’s protocol)

**Neuman 93:**
1.  $A \rightarrow B: ID_A || N_A$
2.  $B \rightarrow KDC: ID_B || N_B || E_{Kb}[ID_A || N_A || T_b]$
3.  $KDC \rightarrow A: E_{Ka}[ID_B || N_A || Ks || T_b] || E_{Kb}[ID_A || Ks || T_b] || N_B$
4.  $A \rightarrow B: E_{Kb}[ID_A || Ks || T_b] || E_{Ks}[N_B]$

**在预定义时间内，A 与 B 的交互：**
1.  $A \rightarrow B: E_{Kb}[ID_A || Ks || T_b], N'_a$
2.  $B \rightarrow A: N'_b, E_{Ks}[N'_a]$
3.  $A \rightarrow B: E_{Ks}[N'_b]$
*(三次握手 three hand-shakings)*

### Denning AS 协议 (基于公钥) (Denning AS Protocol by public key)

**Denning 81 提出的方案：**
1.  $A \rightarrow AS: ID_A || ID_B$
2.  $AS \rightarrow A: E_{KRas}[ID_A || KU_a || T] || E_{KRas}[ID_B || KU_b || T]$
3.  $A \rightarrow B: E_{KRas}[ID_A || KU_a || T] || E_{KRas}[ID_B || KU_b || T] || E_{KUb}[E_{KRa}[Ks || T]]$

*   AS: 认证服务器 (Authentication Server)
*   **时间戳 T (Timestamp T)**：用于阻止重放攻击，但需要时钟同步。

---

# 2. 数字签名 (Digital Signature)

将消息加密为密文，使接收者确信**消息来自合法发送者**，且身份已认证。

**要求：**
*   接收者能容易地验证签名。
*   任何人（包括接收者）都无法伪造签名。
*   如果发生争议，可由可信第三方解决。

**分类：**
*   **确定性签名 (Deterministic signature)**: 消息与签名一对一对应（私钥 + 消息 $\rightarrow$ 签名）。
*   **概率性签名 (Probabilistic signature)**: 一个消息可能对应不同的签名（私钥 + 消息 + 随机因子 $\rightarrow$ 签名）。

## 2.1 基于公钥的签名 (Public key based Signature)

**角色：** 签名者 (Signer) —— 验证者 (Verifier)
**签名方案 (Signature Scheme):**
1.  **KeyGen**: 密钥生成
2.  **Sig**: 签名者签署消息 $m$ 生成签名
3.  **Vrfy**: 验证者验证收到的签名

### 2.1.1 RSA 签名 (RSA Signature)

*   **Setup**: 设 $n = pq$，$p,q$ 为大素数，$ed \equiv 1 \mod \varphi(n)$。
    *   公钥: $(n,e)$
    *   私钥: $(n,d)$
*   **Signature**: $s = m^d \mod n$
*   **Verification**:
    *   $m = s^e \mod n = (m^d \mod n)^e \mod n = m^{ed} \mod n = m$

保密性和认证性可同时得到保证。

### 2.1.2 ElGamal 签名 (ElGamal Signature)

**ElGamal 加密回顾:**
*   **Setup**: 素数 $p$，原根 $\alpha$，$0 \le m \le p-1$，$\gcd(\alpha, p) = 1$。
*   **Encryption**: B 有私钥 $x_B$，公钥 $Y_B = \alpha^{x_B} \mod p$。A 选择 $k \in [0, p-1]$，计算 $K = (Y_B)^k \mod p$，密文 $c_1 = \alpha^k \mod p$，$c_2 = mK \mod p$。
*   **Decryption**: B 恢复 $K = c_1^{x_B} \mod p$，解密 $m = c_2 K^{-1} \mod p$。

**ElGamal 签名方案:**
*   **KeyGen**:
    *   A 的私钥: $x_A$
    *   公钥: $Y_A = \alpha^{x_A} \mod p$
    *   待签名消息: $m, 0 \le m \le p-1$
*   **Sign**: A 选择随机数 $k \in [0, p-1]$，$\gcd(k, p-1)=1$，计算：
    *   $r = \alpha^k \mod p$
    *   $s = (m - x_A r)k^{-1} \mod p-1$
    *   (使用私钥 $x_A$ 和随机因子 $k$ 对消息 $m$ 签名)
    *   $m$ 的签名: $(r, s), 0 \le r, s < p-1$
*   **Verification**: 给定 $m$ 和 $(r, s)$，B 检查：
    *   $\alpha^m \equiv Y_A^r r^s \mod p$
    *   **注意**: $k$ 绝不能重复使用。
    *   推导: $\alpha^m = \alpha^{x_A r + ks} = \alpha^{x_A r} \alpha^{ks} = Y_A^r r^s \mod p$

**示例 (Example):**
*   设 $p=17, \alpha=3, x_A=2, x_B=5, m=11, k=5$。
*   $Y_A = 3^2 \mod 17 = 9$。
*   **Signature**:
    *   $r = 3^5 \mod 17 = 5$
    *   求 $s$: $11 = (2 \times 5 + 5s) \mod 16 \Rightarrow 11 = (10 + 5s) \mod 16 \Rightarrow 5s \equiv 1 \mod 16 \Rightarrow s=13$。
    *   签名: $(5, 13)$。
*   **Verification**:
    *   $3^{11} \mod 17 = 7$
    *   $9^5 \times 5^{13} \mod 17 = 7$ (相等，验证通过)。

## 2.2 数字签名标准 - DSS (Digital Signature Standard)

*   作为 FIPS 186 标准发布。
*   使用 SHA 作为哈希算法。
*   设计于 1990 年代初。
*   DSS 是使用 **DSA (Digital Signature Algorithm)** 算法的标准。
*   DSA 是 ElGamal 和 Schnorr 签名的变体。
*   产生 320-bit 签名，安全性对应 512-1024 bits。
*   DSS 的安全性依赖于 DLP (离散对数问题)。

### 两种签名方法对比 (RSA vs DSS)
*   **RSA 方法**: 消息 $M \xrightarrow{H}$ 摘要 $\xrightarrow{KR_a (私钥)}$ 签名。验证时用 $KU_a (公钥)$。
*   **DSS 方法**: 消息 $M \xrightarrow{H}$ 摘要 + 全局公钥 $KU_G$ + 私钥 $KR_a$ + 随机数 $k$ $\rightarrow$ 签名 $(r, s)$。验证时用 $KU_G$ 和 $KU_a$。

### DSA 方案 (DSA Scheme)

**1. KeyGen (密钥生成):**
*   **公共参数 (Public Parameter) $(p, q, g)$**:
    *   $p$: $l$ 位的的大素数 ($l: 512 \text{-} 1024$ 位，且 $64|l$)。
    *   $q$: 160 位的素数，满足 $q | p-1$。
    *   $g$: 选择 $g$ 使得 $g = h^{\frac{p-1}{q}} \mod p$ (其中 $h < p-1, h^{\frac{p-1}{q}} \mod p > 1$)，即 $g$ 的阶为 $q$。
*   **用户密钥**:
    *   私钥: 选择 $x < q$。
    *   公钥: 计算 $y = g^x \mod p$。

**2. Signature (签名):**
*   签署消息 $M$，签名者产生随机私有数 $k$ ($k < q$)。
*   **注意**: $k$ 必须随机且不能重复使用。
*   计算签名 $(r, s)$:
    *   $r = (g^k \mod p) \mod q$
    *   $s = (k^{-1}(SHA(M) + x \times r)) \mod q$
*   发送 $(r, s)$ 和消息 $M$ 给验证者。

**3. Verification (验证):**
*   验证者收到 $M$ 和 $(r, s)$。
*   计算：
    *   $w = s^{-1} \mod q$
    *   $u_1 = (SHA(M) \times w) \mod q$
    *   $u_2 = (r \times w) \mod q$
    *   $v = (g^{u_1} y^{u_2} \mod p) \mod q$
*   如果 $v = r$，则签名通过验证。

*(附录 1: 证明 $v=r'$ 见 Slide 29)*

---

# 3. 秘密共享 (Secret Sharing - SS)

## 目录
3.1 基于对称多项式的方法 (Symmetric polynomial method)
3.2 DLP 方法 (DLP method)
3.3 (t, n) 门限秘密共享方案 ((t, n) Threshold Secret Sharing Scheme)
*   1) 拉格朗日插值 (t,n)-SS (Lagrange Interpolation)
*   2) 基于 CRT 的 (t,n)-SS
    *   2.1 Mignotte’s (t,n)-SS
    *   2.2 Asmuth-Bloom’s (t,n)-SS

## 3.1 基于对称多项式的方法 (Symmetric polynomial method)

*   一方 A 和一方 B 共享信息，$I_a, I_b$ 分别是 A 和 B 的公开信息。
*   第三方 T 私密地选择多项式：$f(x, y) = ax^2 + bxy + cy^2$。
*   T 发送给 A: $f_{I_a}(y) = f(I_a, y)$。
*   T 发送给 B: $f_{I_b}(x) = f(x, I_b)$。
*   A 和 B 共享秘密：$s = f_{I_a}(I_b) = f_{I_b}(I_a) = f(I_a, I_b)$。
*   可推广到 n 方。

## 3.2 DLP 方法 (DLP method)

**Diffie-Hellman 密钥交换:**
*   A 和 B 共享素数 $p$ 和原根 $\alpha$。
*   A 选择私钥 $x_A$，B 选择私钥 $x_B$，发布公钥：$Y_A = \alpha^{x_A} \mod P, Y_B = \alpha^{x_B} \mod P$。
*   A 和 B 共享 $K_{AB}$:
    *   A: $K = (Y_B)^{x_A} \mod P = \alpha^{x_A x_B} \mod P$
    *   B: $K = (Y_A)^{x_B} \mod P = \alpha^{x_B x_A} \mod P$

**改进的 DH 密钥交换 (Hughes):**
*   防止中间人攻击 (MITM)。
*   $K$ 异步生成，A 先生成密钥 $K$，B 解密后获得 $K$。
    *   A: $K = \alpha^k \mod P$ (A 生成 K)
    *   B: $Y = \alpha^{x_B} \mod P \rightarrow A$
    *   A: $X = Y^k \mod P = \alpha^{k x_B} \mod P \rightarrow B$ (用 B 的公钥加密 K 得到 X)
    *   B: $K' = X^{(x_B)^{-1}} \mod P = \alpha^{k x_B (x_B^{-1})} \mod P = \alpha^k \mod P = K$ (B 解密 X 得到 K)

## 3.3 (t, n) 门限秘密共享 ((t, n) Threshold Secret Sharing)

**定义:**
*   分发者 (Dealer) 将秘密 $s$ 分割成 $n$ 个影子 (shadows/shares) $s_1, s_2, ..., s_n$。
*   如果获得 $t$ 个或更多份额，则可以恢复秘密 $s$。
*   如果获得的份额少于 $t$ 个，则无法恢复秘密 $s$。
*   即使丢失了一些份额，只要有不少于 $t$ 个份额，秘密 $s$ 就可以被重建。

**功能:** 信息重建的**鲁棒性 (Robustness)** + **保密性 (Secrecy)**。

### 1) 拉格朗日插值 (t,n)-SS (Shamir's Scheme 1979)

*   **Share Generation (份额生成):**
    *   Dealer 私密地选择 $t-1$ 次多项式：
        $f(x) = (a_{t-1}x^{t-1} + a_{t-2}x^{t-2} + ... + a_1 x + a_0) \mod p$
    *   秘密: $s = a_0, s < p, n << p, GF(p)$。
    *   给定 $f(x)$，则 $s=f(0)$。每个持有公开信息 $x_i$ 的股东持有份额 $s_i = f(x_i), i=1,...,n$。
    *   点对 $(x_i, s_i)$ 是 $f(x)$ 上的点，其中 $x_1, ..., x_n \in GF(p)$ 是公开的。
*   **Reconstruction (重建):**
    *   重建 $f(x)$ 需要 $f(x)$ 上的 $t$ 个点。
    *   给定任意 $m \ge t$ 个份额 (如 $s_1, ..., s_t$)，可通过拉格朗日插值公式恢复 $f(x)$：
        $f(x) = \sum_{i=1}^{m} s_i \prod_{j=1, j \ne i}^{m} \frac{x - x_j}{x_i - x_j} \mod p$
    *   秘密 $s = f(0)$。
    *   在 $GF(p)$ 中，除以 $m$ 意味着乘以 $m^{-1} \mod p$。

**示例:** $t=3, n=5, p=17, s=13$。
$f(x) = (2x^2 + 10x + 13) \mod 17$。
计算 $f(1)...f(5)$ 得到份额。恢复时使用插值公式。

**理想秘密共享 (Ideal Secret Sharing):**
*   **完善保密性 (Perfect secrecy)**: 即使有 $t-1$ 个份额，也不会泄露关于秘密的信息。
*   **最大比率 (Maximum ratio)**: $length(s) / length(s_i) = 1$。
*   Shamir 的 (t,n)-SS 是理想秘密共享方案。

### 2) 基于 CRT 的 (t,n)-SS (CRT-based)

#### 2.1) Mignotte’s (t,n)-SS

*   **Share Generation:**
    *   股东 $U_i, i=1,2,...,n$；两两互素的整数 $p_i$，满足 $p_1 < p_2 < ... < p_n$。
    *   $\beta = p_{n-t+2} p_{n-t+3} ... p_n < \alpha = p_1 p_2 ... p_t$。
    *   Dealer 选择秘密 $s \in (\beta, \alpha)$，计算 $U_i$ 的份额 $s_i = s \mod p_i$。
*   **Reconstruction:**
    *   利用 CRT 从任意 $m \ge t$ 个份额中恢复 $s$。
    *   $s = \sum_{i=1}^{m} \frac{N}{p_i} y_i s_i \mod N$, 其中 $N = p_1 ... p_m$, $y_i$ 是逆元。
*   **安全性:**
    *   不是完善保密 (Not perfect secrecy)。
    *   信息泄露: $s = s' + k\beta$，在只有 $t-1$ 个份额时，可能的 $k$ 范围有限 ($\alpha/\beta$)。

#### 2.2) Asmuth-Bloom’s SS

*   **Setup:**
    *   Dealer 选择 $p_0$ 和两两互素的模数 $p_1 < ... < p_n$。
    *   条件: $p_0 p_{n-t+2} ... p_n < p_1 p_2 ... p_t$ 且 $\gcd(p_0, p_i)=1$。
    *   选择随机整数 $\alpha$ 和秘密 $s \in [0, p_0)$。
    *   计算 $A = s + \alpha p_0 \in [p_{n-t+2}...p_n, p_1...p_t)$。
*   **Share Distribution:**
    *   份额 $s_i = A \mod p_i$。
*   **Reconstruction:**
    *   从 $m \ge t$ 个份额中，先利用 CRT 恢复 $x = A \mod N$。
    *   秘密 $s = x \mod p_0$。
*   **安全性:**
    *   **完善保密性 (Perfect secrecy)**: 给定 $t-1$ 个份额，无法获得关于秘密的额外信息。

### 2.3) 基于多项式环 CRT 的秘密共享 (Secret sharing based on CRT for polynomial over $F_p$)

*   **Setup:**
    *   素数 $p$，整数 $d_0 \ge 1$，多项式 $m_0(x)$ 且 $\deg(m_0(x)) = d_0$。
    *   两两互素的多项式 $m_i(x) \in F_p[x]$。
    *   $d_i = \deg(m_i(x))$。
    *   满足度数条件: $d_0 + \sum_{i=n-t+2}^{n} d_i \le \sum_{i=1}^{t} d_i$。
*   **Share Distribution:**
    *   Dealer 选择秘密 $s(x)$, $\deg(s(x)) < d_0$，随机 $\alpha(x)$。
    *   $f(x) = s(x) + \alpha(x)m_0(x)$。
    *   份额 $s_i(x) = f(x) \mod m_i(x)$。
*   **Reconstruction:**
    *   任意 $k \ge t$ 个参与者，通过多项式环的 CRT 恢复 $f(x)$。
    *   $s(x) = f(x) \mod m_0(x)$。

**“我们的”理想方案 (Our Ideal Scheme - 可能是讲义作者提出的方案):**
*   **特例设置:** $d_0 = d_1 = ... = d_n$ 且取等号。
*   **信息率:** 1 (理想)。
*   **完善保密性:** $Pr[s(x)|t-1 \text{ shares}] = 1/p^{d_0+1}$。
*   **Shamir 方案是特例:** 当 $d_0=1$ 时。
    *   Shamir (Lagrange over $F_p$) $\Leftrightarrow$ CRT for Polynomial Ring over $F_p$。
    *   $f(x_i) = f(x) \mod (x - x_i)$ (多项式剩余定理)。

### 3) 面向群组的秘密共享 (Group Oriented Secret Sharing)

*   **典型攻击:** 在异步通信中，如果 $m > t$ 个参与者没有同时汇集份额，一个拥有无效份额的攻击者可能通过收集其他 $m-1$ 个有效份额恢复秘密，而其他人得到错误的秘密。
*   **目标:** 保证只有当所有参与者都拥有有效份额时才能恢复秘密。
*   **方法:**
    *   基于 Shamir 方案的 Group Oriented (t,n)-SS：添加扰动 (Randomized Component)。
        *   $i$-th Component: $c'_i = (f(x_i)\prod \frac{0-x_j}{x_i-x_j} + r_i q) \mod p$。
    *   基于多项式环 CRT 的 Group Oriented SS：
        *   添加非交互式扰动。
        *   $C_i(x) = (s_i(x)M_i(x)M'_i(x) + r_i(x)m_0(x)) \mod M(x)$。
    *   是否存在基于 Shamir 方案的**理想** Group Oriented (t,n)-SS？(Slide 52 讨论了信息泄露问题)。

---

# 作业 (Assignments)

13.1 如果创建 DSA 签名时使用的 $k$ 值被泄露，会发生什么？
13.2 DSA 文档包含一个推荐的素数测试算法 (Slide 53)。
    *   a. 解释算法如何工作。
    *   b. 证明它等同于第8章描述的 Miller-Rabin 测试。
13.3 在 DSA 中，因为每个签名都生成新的 $k$，即使同一消息在不同场合签名两次，签名也会不同。RSA 签名并非如此。这种差异的实际含义是什么？
13.4 考虑 DSA 域参数生成问题 (Slide 54)。假设已有素数 $p, q$ 使得 $q|(p-1)$。需找到阶为 $q$ 的 $g \in Z_p$。
    *   a/b. 算法 1 和算法 2 中如果选中 $q$ 会怎样？
    *   c. 假设 $p=499, q=83$，预期算法 1 需要多少次循环？
    *   d. 如果 $p$ 512位，$q$ 128位，推荐用算法 1 吗？
    *   e. 算法 2 第一次循环就找到生成元的概率？
13.5 ElGamal 系统中，设 $p=13, \alpha=7, x_A=5, x_B=3$。
    *   若 A 发送 $m=3$ 给 B，临时私钥 $k=8$，密文是什么？详细解密步骤？
    *   若 A 签署 $m=7$，随机 $k=5$，签名是什么？详细验证步骤？
13.6 Shamir 秘密共享中，私有多项式 $f(x) = 3x^3 + 5x + 2 \mod 7$，实现 (4,5)-SS。
    *   $x_1=2, x_2=4, x_3=3, x_4=5, x_5=7$ 的份额是多少？
    *   如何从 $s_1, s_2, s_3, s_5$ 恢复秘密？
    *   能否从 $s_1, s_2, s_3, s_4$ 直接计算 $s_8 = f(x_8)$？如何做？
13.7 分别给出 Mignotte SS 和 Asmuth-Bloom SS 的 (2,4)-秘密共享的 2 个例子，并分析它们在安全性上的差异。
13.8 是否可能基于 Shamir 的 SS 方案构建**理想**的面向群组的 (t,n)-SS？