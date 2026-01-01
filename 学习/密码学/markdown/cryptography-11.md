# 第11章 消息认证与哈希函数 (Message Authentication & Hash Function)

**苗付友**
fy@ustc.edu.cn
http://202.38.64.11/~mfy
Nov. 2022

## 提纲 (Outline)

1.  **11.1 消息认证 (Message Authentication)**
    *   要求 (Requirements)
2.  **11.2 认证方法 (Authentication Methods)**
    *   11.2.1 消息加密 (Message Encryption)
        *   1) 常规加密 (Conventional encryption)
        *   2) 公钥加密 (Public key encryption)
    *   11.2.2 消息认证码 (Message Authentication Code -- MAC)
    *   11.2.3 哈希函数 (Hash Function)
3.  **11.3 消息认证码 (MAC)**
4.  **11.4 哈希函数 (Hash Function)**
    *   11.4.1 要求 (Requirements)
    *   11.4.2 强哈希函数 (Strong Hash Function)
    *   11.4.3 针对哈希函数的攻击 (Attack against Hash Function)
        *   1) Rabin 的方法 (Rabin's Method)
        *   2) Yuval 的方法 (Yuval's Method)

---

## 11.1 消息认证 (Message Authentication)

### 消息认证的目标 (Message Authentication aims to)
*   **消息的完整性 (Integrity of Message)**
*   **发送者身份的真实性 (Authenticity of sender's Identity)**
*   **消息的不可否认性 (Non-repudiation of Message)**

### 消息认证的三种方法 (Three Methods of Message Authentication)
1.  消息加密 (Message Encryption)
2.  消息认证码 (Message Authentication Code, MAC)
3.  哈希函数 (Hash Function)

### 消息认证的要求 (Message Authentication Requirements)
旨在防止以下情况：
1.  **泄露 (Disclosure)**：将消息内容释放给没有适当加密密钥的任何人或进程。
2.  **流量分析 (Traffic analysis)**：发现各方之间的流量模式。
3.  **伪装 (Masquerade)**：从欺诈源向网络中插入消息。
4.  **内容修改 (Content modification)**：对消息内容的更改，包括插入、删除、换位和修改。
5.  **序列修改 (Sequence modification)**：对各方之间消息序列的任何修改，包括插入、删除和重新排序。
6.  **计时修改 (Timing modification)**：消息的延迟或重放。
7.  **源否认 (Source repudiation)**：源拒绝传输了消息。
8.  **目的地否认 (Destination repudiation)**：目的地拒绝接收了消息。

---

## 11.2 认证方法 (Authentication Methods)

*   消息加密 (Message Encryption)
    *   常规加密 (Conventional Encryption) / 公钥加密 (Public Key Encryption)
*   消息认证码 (Message Authentication Code, MAC)
*   哈希函数 (Hash Function)

### 11.2.1 加密 (Encryption)

#### 常规加密 (Conventional Encryption)
*   接收者 (验证者 Verifier) 确信消息来自发送者 (证明者 Prover)，因为只有接收者和发送者拥有密钥。
*   解密后的明文需要具有验证者可以识别的已知模式 (Known pattern)。

#### 公钥加密 (签名) (Public Key Encryption (Signature))
*   发送者 A 使用其私钥 $KR_a$ (签名) 加密消息，接收者使用发送者的公钥 $KU_a$ 解密接收到的消息。
*   如果 A 先用 $KR_a$ 加密，再用 $KU_b$ 加密，B 用 $KR_b$ 解密，再用 $KU_a$ 解密，则**保密性 (Confidentiality)** 和 **真实性 (Authenticity)** 都能得到保证。
*   解密后的消息如果没有已知模式，则消息可能被伪造。

*(图示说明：Figure 11.1 各种加密方式)*

| 方式 | 描述 | 提供特性 |
| :--- | :--- | :--- |
| **A -> B: $E_K[M]$** | 对称加密 | • **保密性 (Confidentiality)**: 只有 A 和 B 共享 $K$<br>• **一定程度的认证 (Authentication)**: 只能来自 A；传输中未被修改；需要一些格式/冗余<br>• **不提供签名 (No signature)**: 接收者可伪造消息；发送者可否认消息 |
| **A -> B: $E_{KU_b}[M]$** | 公钥加密 (加密) | • **保密性 (Confidentiality)**: 只有 B 有 $KR_b$ 解密<br>• **不提供认证 (No authentication)**: 任何一方都可以用 $KU_b$ 加密消息并声称是 A |
| **A -> B: $E_{KR_a}[M]$** | 公钥加密 (签名) | • **认证和签名 (Authentication and signature)**: 只有 A 有 $KR_a$ 加密；传输中未被修改；需要一些格式/冗余；任何一方都可以用 $KU_a$ 验证签名 |
| **A -> B: $E_{KU_b}[E_{KR_a}(M)]$
** | 公钥加密 (先签名后加密) | • **保密性 (Confidentiality)**: 因为 $KU_b$<br>• **认证和签名 (Authentication and signature)**: 因为 $KR_a$ |

#### 如何让消息具有模式？ (How to make a message have a pattern?)
*   要求明文具有模式，给消息附加一个帧校验序列 (FCS)。
*   在 FCS 的情况下，加密的顺序很重要。
    *   (a) 内部错误控制 (Internal error control): $E_K[M || F(M)]$ (先校验后加密)
    *   (b) 外部错误控制 (External error control): $E_K[M] || F(E_K[M])$ (先加密后校验)
*   **模式增强了消息认证 (A pattern enhances Message Authentication)**
    *   例如 TCP/IP 协议中的 TCP 段 (TCP segment)，具有特定结构（源端口、目的端口、序列号等）。

### 11.2.2 消息认证码 (Message Authentication Code - MAC)

*   仅允许特定的接收者。
*   发送者 A 和接收者 B 预先共享一个密钥 $K$。
*   A 计算 $MAC = C_K(M)$，发送 $(M || MAC)$ 给 B。
*   如果 B 接收到 $(M' || MAC')$，它计算 $C_K(M')$ 并检查 $MAC' = C_K(M')$ ?
*   如果相等，则接收者 B 确信：
    *   $M$ 未被修改；
    *   消息来自 A。
*   **消息认证不保证保密性 (Message Authentication does not guarantee confidentiality)**。
*   MAC 类似于加密，而不是签名，不需要是单向的。

#### MAC 的属性 (Properties of MAC)
*   **MAC 函数 $C_k(\cdot)$**
    *   $MAC = C_k(M)$
    *   以长度可变的 $k$ 和 $M$ 为输入，输出固定长度的 MAC。
*   **MAC: 多对一函数 (Many-to-one function)**
    *   $M$ 可以是任意长度，$MAC = C_k(M)$ 具有固定长度 $n$ 位。
    *   如果有 $N$ 个消息 $M$，则 $N \gg 2^n$。如果密钥是 $k$ 位，则有 $2^k$ 个可能的密钥。
    *   例如：$N=100$位, $n=10$位, $k=5$位长度。总共有 $2^{10}$ 个 MACs，和 $2^{100}$ 个消息 $M$。平均来说，一个 MAC 可以由 $2^{100}/2^{10} = 2^{90}$ 个消息 $M$ 生成。每个密钥 $K$ 定义了一个从消息 $M$ 到 MACs 的映射。

#### MAC 的基本用法 (Basic Uses of MAC)
*(参见 Figure 11.4)*

| 方式 | 描述 | 提供特性 |
| :--- | :--- | :--- |
| **(a) A -> B: $M || C_K(M)$** | 消息认证 | • **认证 (Authentication)**: 只有 A 和 B 共享 $K$ |
| **(b) A -> B: $E_{K_2}[M || C_{K_1}(M)]$
** | 认证 + 保密 (认证与明文绑定) | • **认证 (Authentication)**: 只有 A 和 B 共享 $K_1$<br>• **保密性 (Confidentiality)**: 只有 A 和 B 共享 $K_2$ |
| **(c) A -> B: $E_{K_2}[M] || C_{K_1}(E_{K_2}[M])$
** | 认证 + 保密 (认证与密文绑定) | • **认证 (Authentication)**: 使用 $K_1$<br>• **保密性 (Confidentiality)**: 使用 $K_2$ |

### 11.2.3 哈希函数 (Hash Function)

*   **哈希函数 $H(M)$**: 
    *   输入一条消息 $M$。
    *   输出一个固定长度的代码 $H(M)$，即**消息摘要 (Message Digest)**。
*   $H(M)$ 是 $M$ 所有位的函数
    *   改变 $M$ 的任何一位都会产生不同的 $H(M)$。
*   **$H(M)$ 的用途**: 
    *   加密 $M$ 和 $H(M)$。
    *   仅使用常规加密 (Conventional Encryption) 加密 $H(M)$。
    *   仅使用公钥加密 (Public Key Encryption) 加密 $H(M)$（作为**数字签名**），以保证保密性和真实性。
    *   将 $M$ 与使用常规加密加密的 $H(M)$ 一起加密。
    *   其他。

#### 哈希函数的基本用法 (Basic Uses of Hash Function)
*(参见 Figure 11.5 和 Table 11.3)*

| 方式 | 描述 | 提供特性 |
| :--- | :--- | :--- |
| **(a) A -> B: $E_K[M || H(M)]$
** | 加密消息加哈希码 | • **保密性**: 只有 A, B 共享 K<br>• **认证**: H(M) 被密码保护 |
| **(b) A -> B: $M || E_K[H(M)]$
** | 加密哈希码 (共享密钥) | • **认证**: H(M) 被密码保护<br>• **无保密性** |
| **(c) A -> B: $M || E_{KR_a}[H(M)]$
** | 加密哈希码 (发送者私钥) | • **认证和数字签名**: H(M) 被密码保护，只有 A 能创建 $E_{KR_a}[H(M)]$
 |
| **(d) A -> B: $E_K[M || E_{KR_a}[H(M)]]$
** | 加密 (c) 的结果 (共享密钥) | • **认证、数字签名和保密性** |
| **(e) A -> B: $M || H(M || S)$
** | 计算消息加秘密值的哈希 | • **认证**: 只有 A, B 共享 S |
| **(f) A -> B: $E_K[M || H(M) || S]$
** | (e) 的变体 | • **认证和保密性** |

---

## 11.3 MAC 的要求 (Requirements for MAC)

1.  **计算上不可行 (Computationally infeasible)**：对于给定的 $M$ 和 $C_K(M)$，找到 $M'$ 使得 $C_K(M') = C_K(M)$ 是不可行的。
2.  **$C_K(M)$ 具有均匀分布 (Uniform distribution)**：$Pr[C_K(M') = C_K(M)] = 2^{-n}$，对于任何不同的 $M, M'$，$n$ 是 $C_K(M)$ 的长度。
3.  如果 $M' = f(M)$，其中 $f$ 是翻转 1 位或多位的函数，则 $Pr[C_K(M') = C_K(M)] = 2^{-n}$。
4.  **基于 DES 的 MAC (DES-based MAC) FIPS PUB 113**
    *   使用 CBC 模式和 $IV=0$ 的 DES 构建。
    *   数据认证算法 (Data Authentication Algorithm) 如图 11.6 所示。

---

## 11.4 哈希函数 (Hash Function)

### 哈希函数
*   以可变长度消息 $M$ 为输入，产生固定长度代码 $H(M)$，即消息摘要 (Message Digest)。
*   $H(M)$ 是 $M$ 所有位的函数，改变任何位都会导致 $H(M)$ 的变化。

### 消息摘要的原理 (Principle of Message Digest)
*   给定任意长度的消息 $M$，哈希函数 $H$ 产生固定长度 $H(M)$。
*   $H(M)$ 可用于认证或数字签名，因为 $H(M)$ 是 $M$ 的指纹。
*   $H(M)$ 的签名意味着 $M$ 的签名，但签名效率更高。

### 11.4.1 $H(\cdot)$ 的要求 (Requirements for H(.))

1.  **H** 可以将任意大小的 **M** 作为输入。
2.  **H** 产生固定长度的输出。
3.  对于任何给定的 **x**，计算 **H(x)** 是高效的。
4.  **单向性 (One-way)**：计算上不可行找到 **x** 使得 **H(x)=h** (对于给定的 **h**)。
5.  **弱抗碰撞性 (Weak collision resistance)**：计算上不可行找到 **y** 使得 **H(x)=H(y)** (对于给定的 **x**)。
6.  **强抗碰撞性 (Strong collision resistance)**：计算上不可行找到任何对 **(x,y)** 使得 **H(x)=H(y)**。

### 11.4.2 强哈希函数 (Strong Hash Function)

*   如果满足 1, 2, 3, 4，则为 **单向 (One-way)**。
*   **5** 是哈希函数用于签名的保证。否则，给定 $m$ 及其签名，很容易伪造新消息 $m'$ 的签名。
*   **生日攻击 (Birthday attack)** 由 **6** 防止。
*   如果满足 1-5，**H** 被称为 **弱哈希函数 (Weak Hash Function)**。
*   如果满足 1-6，**H** 被称为 **强哈希函数 (Strong Hash Function)**。
*   签名方案要求 **H** 为强哈希函数。

#### 一个简单的哈希函数 (A Simple Hash Function)
*   $C_i = b_{i1} \oplus b_{i2} \oplus ... \oplus b_{im}$
*   $C_i = $ 哈希码的第 $i$ 位，$i=1...n$
*   $m = $ 输入中 n-bit 块的数量
*   $b_{ij} = $ 第 $j$ 个块中的第 $i$ 位
*   $\oplus = $ 异或操作 (XOR operation)
*   **不安全! (Not secure!)**

#### 基于密码块链接的哈希函数 (Hash Functions Based on Cipher Block Chaining)
*   1978年，Rabin 提出了一种基于 CBC 模式 DES 的简单哈希函数。
*   将消息 $M$ 分为固定大小的块 $M_1, M_2, ..., M_N$，并使用对称加密系统（如 DES）计算哈希码 $G$：
    *   $H_0 = $ 初始值 (initial value)
    *   $H_i = E(M_i, H_{i-1})$ (CBC 模式)
    *   $G = H_N$ (最终输出)
*   容易受到 **生日攻击 (Birthday Attack)**。

#### 安全哈希算法 (Secure Hash Algorithm - SHA)
*(Table 11.3 比较了 SHA 参数)*

| 算法 | 消息大小 (Message Size) | 块大小 (Block Size) | 字大小 (Word Size) | 消息摘要大小 (Message Digest Size) |
| :--- | :--- | :--- | :--- | :--- |
| SHA-1 | $< 2^{64}$ | 512 | 32 | 160 |
| SHA-224 | $< 2^{64}$ | 512 | 32 | 224 |
| SHA-256 | $< 2^{64}$ | 512 | 32 | 256 |
| SHA-384 | $< 2^{128}$ | 1024 | 64 | 384 |
| SHA-512 | $< 2^{128}$ | 1024 | 64 | 512 |
| SHA-512/224 | $< 2^{128}$ | 1024 | 64 | 224 |
| SHA-512/256 | $< 2^{128}$ | 1024 | 64 | 256 |

*注：所有尺寸均以位 (bits) 为单位。*

#### SHA-512 结构
*   **输入**: 长度 $\le 2^{128}$ 位及其消息，每个 1024 位块。
*   **输出**: 512 位消息摘要。
*   (图 11.9 展示了 SHA-512 的消息摘要生成过程)

### 11.4.3 针对哈希函数的攻击 (Attacks against Hash function)

#### 生日悖论 (Birthday Paradox)
*   给定 $M$ 和 $H(M)$，需要尝试多少个消息才能找到 $M'$ 使得 $H(M')=H(M)$？
    *   (弱抗碰撞性 weak collision resistance)
*   或者，需要多少人才能使其中两人的生日相同的概率大于 1/2？

#### 1) Rabin 的方法 (Rabin's Method)
*   假设 $H$ 有 $n$ 个可能的输出，给定某个输出 $H(y)$。
*   随机选取 $x_1, x_2, ..., x_k$ 作为 $H$ 的输入，若要满足至少有一个 $x_i$ 使得 $H(x_i) = H(y)$ 的概率 $\ge 1/2$，则 $k$ 应该多大？
*   对于任意 $y$, $P[H(x) = H(y)] = 1/n$，且 $P[H(x) \neq H(y)] = 1 - 1/n$。
*   所有 $k$ 个输入都不满足 $H(x) = H(y)$ 的概率为 $(1 - 1/n)^k$。
*   至少有一个输入满足 $H(x) = H(y)$ 的概率是 $1 - (1 - 1/n)^k$。
*   根据二项式定理，当 $n$ 很大时，约为 $1 - e^{-k/n} \approx k/n$ (幻灯片近似)。
*   因此，如果要概率 $\ge 1/2$，则需要 $k \ge n/2$。
*   对于 64 位哈希函数 H，有 $2^{64}$ 个可能的值，需要 $2^{64}/2 = 2^{63}$ 个不同的输入消息才能有 $> 1/2$ 的成功机会。

#### 2) Yuval 的方法 (Yuval's Method) - 针对强抗碰撞性
*   如果任何 2 个人的生日相同的概率大于 1/2，则 $k$ 应该多大？
*   (强抗碰撞性 strong collision resistance)
*   对于 $k$ 个人，有 $365^k$ 种生日排列。任何一对 $k$ 个人有不同生日的排列数是 $P(365, k) = 365! / (365-k)!$。
*   $k$ 个人中任何两人生日不相同的概率 $Q(365, k) = P(365, k) / 365^k$。
*   至少有 2 人生日相同的概率 $P(365, k) = 1 - Q(365, k)$。
*   $P(365, k) > 1/2$ 需要 $k \ge 23$ (因为 $P(365, 23) = 0.5073$)。
*   此外，如果 $k=100$， $P(365, 100) = 0.999997$。

#### 生日悖论图表 (Figure 11.11)
*   随着 $k$ 的增加，概率迅速上升。

#### 哈希的通用结构 (General Structure of Hash)
*   (Figure 11.10 展示了安全哈希代码的通用结构，使用迭代压缩函数 $f$)
    *   $IV =$ 初始值 (Initial value)
    *   $CV =$ 链接变量 (Chaining variable)
    *   $Y_i =$ 第 $i$ 个输入块
    *   $f =$ 压缩算法 (Compression algorithm)
    *   $L =$ 输入块的数量
    *   $n =$ 哈希码的长度
    *   $b =$ 输入块的长度

---

## 作业 (Assignments)
11.1 什么是 MAC 的属性？ (What is the properties of MAC?)
11.2 安全哈希函数需要什么特性？ (What characteristics are needed in a secure hash function?)
11.3 弱抗碰撞性和强抗碰撞性有什么区别？ (What is the difference between weak and strong collision resistance?)
11.4 设 n 为 H 的可能值，k 为输入 H 以找到碰撞的输入数量，碰撞概率与 n 和 k 的关系是什么？ (Let n be the possible values of H, k be the number of inputs to H to find a collision, what is the relationship of the probability of collision with n and k respectively.)
