# 7. 对称加密的应用 (Application of Symmetric Encryption)

**作者**: Fuyou Miao, Wenchao Huang
**联系方式**: mfy@ustc.edu.cn, huangwc@ustc.edu.cn
**参考教材**: Contemporary Cryptography: Principles and Practice

---

## 关键点 (Key Points)

*   **密钥分发 (Key distribution)**：将密钥传递给希望交换安全加密数据的双方的功能。
    *   需要某种机制或**协议 (protocol)** 来提供**密钥的安全分发 (secure distribution of keys)**。
*   **密钥分发**通常涉及使用：
    *   **主密钥 (master keys)**：不经常使用，且**持久有效 (long lasting)**。
    *   **会话密钥 (session keys)**：为双方之间的临时使用而生成和分发。
*   应用于多种加密功能的能力是**随机或伪随机数生成 (random or pseudorandom number generation)**。
    *   此能力的主要要求是生成的数字流是**不可预测的 (unpredictable)**。

---

## 1. 密钥分发 (Key distribution)

**问题**：如何为双方交换**对称密钥 (symmetric key)**？
*   密钥必须**受保护 (protected)**，防止他人获取。
*   通常希望**频繁更换密钥 (frequent key changes)**，以限制攻击者获取密钥后泄露的数据量。
*   **答案**：密钥分发技术。

### A 和 B 的密钥分发可能方案

1.  A 选择一个密钥并**物理 (physically)** 传递给 B。
2.  **第三方 (third party)** 选择密钥并**物理**传递给 A 和 B。
3.  如果 A 和 B 最近曾使用过一个密钥，一方可以将**新密钥 (new key)** 传输给另一方，并使用**旧密钥 (old key) 加密**。
4.  如果 A 和 B 各自与**第三方 C** 有**加密连接 (encrypted connection)**，C 可以在加密链路上传递密钥给 A 和 B。

**观察**：
*   方案 1-3 适合**链路加密 (link encryption)**。
*   但不适合**端到端 (end-to-end)** 加密。
*   **扩展性问题**：如果有 $N$ 个主机，所需的密钥数量是 $[N(N - 1)]/2$。
    *   1000 个节点需要 50,000 个密钥！
*   对于端到端加密，方案 4 的某种变体被广泛采用。**密钥分发中心 (Key Distribution Center, KDC)** 负责按需向用户对分发密钥。

### (1) 密钥层次结构 (A hierarchy of keys)

*   **端系统 (end systems)** 之间的通信使用临时密钥加密，通常称为**会话密钥 (session key)**。
*   会话密钥以加密形式传输，使用由**密钥分发中心 (KDC)** 和端系统或用户共享的**主密钥 (master key)** 进行加密。

### (2) 密钥分发场景 (A Key Distribution Scenario)

假设每个用户与 KDC 共享唯一的 Master Key。

**流程步骤**（见 Figure 14.3）：

1.  **A -> KDC**: $ID_A || ID_B || N_1$
    *   A 向 KDC 请求一个会话密钥以保护与 B 的逻辑连接。
    *   $N_1$ 是一个随机数 (nonce)。
2.  **KDC -> A**: $E(K_a, [K_s || ID_A || ID_B || N_1]) || E(K_b, [K_s || ID_A])$
    *   KDC 用 A 的主密钥 $K_a$ 加密响应。
    *   A 可以验证其原始请求在 KDC 接收前未被篡改。
    *   由于 nonce 的存在，A 确信这不是之前请求的**重放 (replay)**。
3.  **A -> B**: $E(K_b, [K_s || ID_A])$
    *   A **存储**会话密钥以备即将到来的会话使用。
    *   A 将源自 KDC 的信息**转发**给 B。
4.  **B -> A**: $E(K_s, N_2)$
5.  **A -> B**: $E(K_s, f(N_2))$
    *   步骤 (4) 和 (5) 向 B 保证其收到的原始消息（步骤 3）**不是重放**。
    *   注意：认证过程为步骤 (3) 和 (4,5)。

### (3) 会话密钥生命周期 (Session Key Lifetime)

*   会话密钥交换得越**频繁 (frequently)**，就越**安全 (secure)**。
*   对于**面向连接 (connection-oriented)** 的协议，明显的选择是：
    *   在连接开启期间使用**同一个会话密钥 (same session key)**。
    *   或者为每个**新会话 (new session)** 使用**新会话密钥 (new session key)**。
    *   对于长寿命连接，**定期 (periodically)** 更换会话密钥。
*   对于**无连接 (connectionless)** 协议：
    *   **最安全 (most secure)** 的方法是每次交换都使用新的会话密钥。
    *   **更好的策略 (better strategy)** 是在一段固定的时期内或一定数量的交易中使用给定的会话密钥。

### (4) 透明密钥控制方案 (A Transparent Key Control Scheme)

1.  主机发送请求连接的数据包。
2.  安全服务缓存数据包；向 KDC 请求会话密钥。
3.  KDC 向双方主机分发会话密钥。
4.  传输缓存的数据包。

### (5) 去中心化密钥控制 (Decentralized Key Control)

密钥控制可以是去中心化的（Figure 14.5）：

1.  **A -> B**: $ID_A || N_1$
    *   A 向 B 请求会话密钥并包含一个 nonce $N_1$。
2.  **B -> A**: $E(K_m, [K_s || ID_A || ID_B || f(N_1) || N_2])$
    *   B 用共享的主密钥 $K_m$ 加密响应。包含 B 选择的会话密钥 $K_s$、B 的 ID、$f(N_1)$ 和另一个 nonce $N_2$。
3.  **A -> B**: $E(K_s, f(N_2))$
    *   A 使用新的会话密钥返回给 B。

### (6) 控制密钥使用 (Controlling Key Usage)

*   根据用途对会话密钥进行分类：
    *   **数据加密密钥 (Data-encrypting key)**：用于网络上的一般通信。
    *   **PIN 加密密钥 (PIN-encrypting key)**：用于电子资金转账和销售点应用中的个人识别码 (PIN)。
    *   **文件加密密钥 (File-encrypting key)**：用于加密存储在公开位置的文件。
*   按类型分离密钥的价值：防止滥用（例如，防止滥用主密钥）。
*   **灵活的方案**：使用**控制向量 (Control vector)**。
    *   Hash(Control vector) XOR Master Key -> 作为加密/解密函数的 Key input。

---

## 2. 伪随机数生成 (Pseudorandom Number Generation)

### 随机数的使用 (The Use of Random Numbers)
*   **密钥分发**和相互认证方案（例如 nonce）。
*   **会话密钥生成 (Session key generation)**。
*   **RSA** 公钥加密算法的密钥生成。
*   **对称流加密 (symmetric stream encryption)** 的比特流生成。

### 要求 (Requirements)

*   **随机性 (Randomness)**
    *   **均匀分布 (Uniform distribution)**：0 和 1 出现的频率应大致相等。
    *   **独立性 (Independence)**：序列中的任何子序列都不能从其他子序列推断出来。
*   **不可预测性 (Unpredictability)**
    *   序列的**后续成员 (successive members)** 是不可预测的。

### 技术 (Techniques)
*   **TRNG** = 真随机数生成器 (true random number generator)。
    *   源自真正的随机性来源 -> 转换为二进制 -> 随机比特流。
*   **PRNG** = 伪随机数生成器 (pseudorandom number generator)。
    *   种子 (Seed) -> 确定性算法 -> 伪随机比特流。
*   **PRF** = 伪随机函数 (pseudorandom function)。
    *   种子 + 上下文特定值 -> 确定性算法 -> 伪随机值。

### 随机性要求与测试
*   **NIST SP 800-22** (用于加密应用的随机和伪随机数生成器统计测试套件)：
    *   **均匀性 (Uniformity)**：在生成的任何点，0 或 1 出现的概率相等。
    *   **可扩展性 (Scalability)**：适用于序列的测试也应适用于随机提取的子序列。
    *   **一致性 (Consistency)**：生成器的行为在不同的种子下必须一致。仅测试单个种子的输出是不够的。
*   **随机性测试 (Test of randomness)**：
    *   **频率测试 (Frequency test)**：确定序列中 1 和 0 的数量是否近似相同。
    *   **游程测试 (Runs test)**：关注序列中游程 (run) 的总数（游程是相同比特的连续序列）。
    *   **Maurer 通用统计测试**：检测序列是否能在不丢失信息的情况下被显著压缩。

### 种子要求 (SP800-90)
*   种子由 **TRNG** 生成。
*   作为 PRNG 输入的种子必须是安全的。
*   TRNG 可能无法以**足够的速率 (sufficient rate)** 生成比特。

### PRNG 类型与算法

#### (1) 线性同余发生器 (Linear Congruential Generators)
*   **算法参数**：
    *   $m$, 模数 (modulus), $m > 0$
    *   $a$, 乘数 (multiplier), $0 \le a \le m$
    *   $c$, 增量 (increment), $0 \le c \le m$
    *   $X_0$, 初始值或种子 (starting value/seed), $0 \le X_0 \le m$
*   **迭代方程**：$X_{n+1} = (aX_n + c) \mod m$
*   **三个测试**：
    1.  函数应该是**全周期 (full-period)** 生成函数（生成 0 到 $m$ 之间的所有数字后才重复）。
    2.  生成的序列应表现出**随机 (random)**。
    3.  函数应能用 **32位算术 (32-bit arithmetic)** 高效实现。
*   **解决方案**：
    *   希望 $m$ 非常大。例如使用素数 $m = 2^{31}-1$。
    *   $X_{n+1} = (aX_n) \mod (2^{31}-1)$。
    *   只有少数乘数能通过所有三个测试。
*   **优点**：如果参数选择得当，生成的序列在统计上与随机序列无法区分。
*   **讨论**：为了使实际使用的序列**不可重现 (nonreproducible)**，可以在一段时间后**重启 (restart)** 序列（使用新种子）。

#### (2) Blum Blum Shub (BBS) 发生器
*   选择两个大素数 $p, q$，满足 $p \equiv q \equiv 3 (\mod 4)$。
*   令 $n = pq$，选择随机数 $s$，满足 $\gcd(s,n)=1$。
*   生成比特序列 $B$：
    *   $X_0 = s^2 \mod n$
    *   **for** $i = 1$ **to** $\infty$
        *   $X_i = (X_{i-1})^2 \mod n$
        *   $B_i = X_i \mod 2$
*   **特性**：
    *   基于分解 $n$ 的困难性。
    *   通过了**下一位测试 (next-bit test)**：给定序列的前 $k$ 位，没有实用的算法能以显著大于 1/2 的概率预测下一位是 1 (或 0)。

#### (3) 使用分组密码的工作模式 (Using modes of operation)
*   **CTR 模式**：SP 800-90, X9.82 和 RFC 4086。
    *   加密计数器值 $V$。
*   **OFB 模式**：X9.82 和 RFC 4086。
    *   加密前一个 PRNG 块的输出。

#### (4) PRNG: ANSI X9.17
*   **密码学上最强 (strongest)** 的 PRNG 之一。
*   **加密算法**：3DES (EDE)。
*   **第 i 阶段输入**：
    *   $K_1, K_2$：密钥。
    *   $DT_i$：日期/时间值。
    *   $V_i$：种子值。
*   **输出**：
    *   $R_i$：生成的伪随机数。
    *   $V_{i+1}$：新种子。

---

## 作业 (Homework)

**7.1** If we take the linear congruential algorithm with an additive component of 0,
$$X_{n+1} = (aX_n) \mod m$$
Then it can be shown that if $m$ is prime and if a given value of $a$ produces the maximum period of $m - 1$, then $a^k$ will also produce the maximum period, provided that $k$ is less than $m$ and that $k$ and $m - 1$ are relatively prime. Demonstrate this by using $X_0 = 1$ and $m = 31$ and producing the sequences for $a^k = 3, 3^2, 3^3$, and $3^4$.

**7.2**
a. What is the maximum period obtainable from the following generator?
$$X_{n+1} = (aX_n) \mod 2^4$$
b. What should be the value of $a$?
c. What restrictions are required on the seed?

**7.4** With the linear congruential algorithm, a choice of parameters that provides a full period does not necessarily provide a good randomization. For example, consider the following two generators:
$$X_{n+1} = (6X_n) \mod 13$$
$$X_{n+1} = (7X_n) \mod 13$$
Write out the two sequences to show that both are full period. Which one appears more random to you?