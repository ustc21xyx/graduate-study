# 第6章 3DES、操作模式与 RC4 (3DES, Mode of Operations, and RC4)

**主讲人**: Fuyou Miao, Wenchao Huang
**联系方式**: mfy@ustc.edu.cn, huangwc@ustc.edu.cn

---

## 1. 多重加密与 3DES (Multiple Encryption and Triple DES)

### 动机 (Motivation)
*   **DES 的缺点**: 密钥长度较短（56位），容易受到暴力破解攻击 (Brute-force attacks)。
*   **解决方法**:
    *   使用 AES。
    *   使用多重加密 DES（使用多个密钥进行多次加密）。
*   **问题**: 需要进行多少次加密阶段？

### (1) 双重 DES (Double DES)
*   **定义**: 多重加密的最简单形式，包含两个加密阶段和两个密钥。
*   **加密过程**: $C = E(K_2, E(K_1, P))$
*   **解密过程**: $P = D(K_1, D(K_2, C))$
*   **密钥长度**: $56 \times 2 = 112$ 位。

#### 中间相遇攻击 (Meet-in-the-middle attack)
虽然密钥长度看似为 112 位，但存在比暴力破解更有效的攻击方式。
*   **原理**:
    $$ \text{2DES}(K_1 \| K_2, M) = \text{DES}(K_2, \text{DES}(K_1, M)) $$
    给定已知明密文对 $(M, C)$，攻击者试图寻找 $K_1 \| K_2$。
    $$ C = E(K_2, E(K_1, P)) \implies D(K_2, C) = E(K_1, P) $$
*   **攻击步骤**:
    1.  **加密**: 对所有 $2^{56}$ 个可能的 $K_1$，计算 $X = E(K_1, P)$。将结果 $(X, K_1)$ 存入表中，并按 $X$ 排序。
    2.  **解密**: 对所有 $2^{56}$ 个可能的 $K_2$，计算 $Y = D(K_2, C)$。
    3.  **匹配**: 检查计算出的 $Y$ 是否存在于步骤1的表中。
    4.  **验证**: 如果找到匹配 ($X=Y$)，则测试对应的密钥对 $(K_1, K_2)$ 是否适用于新的明密文对。
*   **复杂度**: $2^{57}$ 次操作（而非 $2^{112}$）。
    *   存储空间: 需要存储 $2^{56}$ 个结果。
*   **误报率 (False Alarm Rate)**:
    *   给定一对 $(M, C)$，可能的密钥总数 $2^{112}$，密文空间 $2^{64}$。平均有 $2^{112}/2^{64} = 2^{48}$ 个密钥能产生该密文。
    *   给定两对 $(M, C)$，平均匹配密钥数为 $2^{128}/2^{112} \approx 2^{-16}$（极小概率误报）。因此通常需要两对明密文。

### (2) 双密钥 3DES (Triple DES with Two Keys)
*   **结构**: EDE (加密-解密-加密)。
*   **公式**:
    *   加密: $C = E(K_1, D(K_2, E(K_1, P)))$
    *   解密: $P = D(K_1, E(K_2, D(K_1, C)))$
*   **特点**:
    *   密钥长度: $56 \times 2 = 112$ 位 (实际上更强)。
    *   **向后兼容性**: 如果 $K_1 = K_2$，则等同于单次 DES。
*   **标准**: ANS X9.17 和 ISO 8732。
*   **安全性**:
    *   针对双密钥 3DES 的已知明文攻击 (Known-plaintext attack) 复杂度约为 $2^{120-\log_2 n}$。虽然比 $2^{112}$ 高，但仍引起担忧。

### (3) 三密钥 3DES (Triple DES with Three Keys)
*   **定义**: 使用三个独立密钥的 3DES。
*   **公式**: $C = E(K_3, D(K_2, E(K_1, P)))$
*   **密钥总长**: $56 \times 3 = 168$ 位。
*   **应用**: PGP, S/MIME。

---

## 2. 操作模式 (Modes of Operations)

操作模式是增强加密算法效果或使其适应特定应用（如数据流、块序列）的技术。NIST 标准化了五种模式。

### 模式汇总表

| 模式 | 描述 (中文/英文) | 加密公式 | 解密输入 | 应用场景 |
| :--- | :--- | :--- | :--- | :--- |
| **ECB** | 电码本 (Electronic CodeBook) | $C_i = E_K(P_i)$ | $C_i$ | 单个数值加密 (如密钥) |
| **CBC** | 密文分组链接 (Cipher Block Chaining) | $C_i = E_K(P_i \oplus C_{i-1})$ | $C_i, C_{i-1}$ | 通用块传输、认证 |
| **CFB** | 密文反馈 (Cipher FeedBack) | $C_i = P_i \oplus \text{Select}_s(E_K(\text{ShiftReg}))$ | $C_i, \text{ShiftReg}$ | 通用块传输、认证、流模式 |
| **OFB** | 输出反馈 (Output FeedBack) | $C_i = P_i \oplus O_i, O_i = E_K(O_{i-1})$ | $O_{i-1}$ | 噪声信道上的流传输 |
| **CTR** | 计数器 (Counter) | $C_i = P_i \oplus E_K(\text{Counter}_i)$ | $\text{Counter}_i$ | 通用块传输、高速需求 |

---

### (1) ECB (电码本模式)
*   **过程**: 直接对明文块加密。
*   **观察**:
    *   适合单个数据的加密（如密钥）。
    *   **缺点**: 对于长消息可能不安全，因为相同的明文块会产生相同的密文块（模式保留），容易被统计分析。

### (2) CBC (密文分组链接模式)
*   **过程**: 当前明文块先与前一个密文块异或 (XOR)，再进行加密。第一块使用初始化向量 (IV)。
    *   加密: $C_i = E_K(P_i \oplus C_{i-1})$
    *   解密: $P_i = D_K(C_i) \oplus C_{i-1}$
*   **观察**:
    *   实现了保密性。
    *   可用于认证 (Authentication)。
    *   **误差传播**: 密文块的错误会影响当前块和下一块解密。

### (3) CFB (密文反馈模式)
*   **过程**: 将前一个密文块移位进入寄存器进行加密，取输出的 $s$ 位与明文异或。
*   **观察**:
    *   可视作流密码 (Stream Cipher)。
    *   需要移位寄存器。

### (4) OFB (输出反馈模式)
*   **过程**: 加密算法的输出反馈到下一次加密的输入。产生的密钥流与明文异或。
    *   $O_i = E_K(O_{i-1})$
    *   $C_i = P_i \oplus O_i$
*   **观察**:
    *   类似于 CFB，但反馈的是算法输出而非密文。
    *   **优点**: 传输中的比特错误不会扩散 (bit errors do not propagate)。
    *   **缺点**: 相比 CFB，更容易受到消息流篡改攻击 (message stream modification attack)。

### (5) CTR (计数器模式)
*   **过程**: 加密一个递增的计数器值，结果与明文异或。
*   **观察**:
    *   **效率 (Efficiency)**: 支持并行处理，可预处理 (Preprocessing)。
    *   **安全性 (Provable security)**: 具有可证明的安全性。
    *   **简单性 (Simplicity)**: 加解密仅需加密函数。

---

### (6) 磁盘加密模式 (Mode in Disk Encryption)

#### 存储加密需求 (P1619 standard, XTS-AES)
*   密文对攻击者完全可见。
*   数据布局在存储介质上不改变。
*   数据以固定大小的块独立访问（通常16字节块）。
*   除数据块在数据集中的**位置**外，不使用其他元数据。
*   同一明文在不同位置应加密为不同密文；同一位置重写相同明文应得到相同密文。

#### XTS-AES
*   **定义**: 基于 XEX 的带密文窃取 (ciphertext stealing) 的调整电码本模式 (tweaked-codebook mode)。
*   **应用**: Mac OS X FileVault 2, Windows 10 BitLocker 等。
*   **单块加密原理**:
    *   使用两个密钥 $Key_1, Key_2$。
    *   引入 **Tweak ($T$)**: 结合了扇区号 ($i$) 和块号 ($j$) 的调整值。
    *   $T = E_{Key_2}(i) \otimes \alpha^j$ （$\alpha$ 是 $GF(2^{128})$ 中的生成元）。
    *   加密: $C = E_{Key_1}(P \oplus T) \oplus T$。
    *   这使得同一明文在不同扇区或不同块位置生成的密文不同。
*   **密文窃取 (Ciphertext Stealing)**:
    *   用于处理最后不足 128 位的数据块，无需填充 (padding)，保持密文长度与明文一致。

---

## 3. 流密码与 RC4 (Stream cipher and RC4)

### 流密码概览
*   **原理**: 生成一个伪随机字节流（密钥流），与明文流进行逐位或逐字节异或 (XOR)。
*   **设计考量**:
    *   加密序列应具有长周期 (large period)。
    *   密钥流应尽可能接近真随机数 (true random number) 的性质。
    *   伪随机数生成器的输出应取决于输入密钥。

### RC4 算法
*   **背景**: 1987年由 Ron Rivest 设计。
*   **特点**: 周期大于 $10^{100}$，速度快（每输出字节仅需8-16次机器操作）。
*   **应用**: SSL/TLS, WEP, WPA (现已废弃)。
*   **算法流程**:
    *   **输入**: 可变长密钥 $K$ (1-256字节)。
    *   **状态向量 $S$**: 0-255 的排列。
    *   **步骤 1: 初始化 S (KSA - Key Scheduling Algorithm)**
        ```c
        /* Initialization */
        for i = 0 to 255 do
            S[i] = i;
            T[i] = K[i mod keylen]; // 填充临时向量 T

        /* Initial Permutation of S */
        j = 0;
        for i = 0 to 255 do
            j = (j + S[i] + T[i]) mod 256;
            Swap(S[i], S[j]);
        ```
    *   **步骤 2: 密钥流生成 (PRGA - Pseudo-Random Generation Algorithm)**
        ```c
        /* Stream Generation */
        i, j = 0;
        while (true)
            i = (i + 1) mod 256;
            j = (j + S[i]) mod 256;
            Swap(S[i], S[j]);
            t = (S[i] + S[j]) mod 256;
            k = S[t]; // 输出密钥流字节 k
            // 输出 k 与明文 XOR
        ```

### RC4 的安全性问题
*   **现状**: 不安全 (See Usenix Security ’15)。
*   **历史**: WEP (1997), WPA (2003), SSL (1995), TLS (1999)。
*   **2015年**: TLS 中废弃 RC4。

#### 分布偏差问题 (Biases)
RC4 的输出分布不是均匀随机的，存在偏差。
1.  **短期偏差 (Short-Term Biases)**:
    *   前几个字节存在偏差。
    *   例如：第2个字节 $Z_2=0$ 的概率约为 $2/256$ (即 $1/128$)，远高于随机的 $1/256$。
    *   AlFardan et al. (2013) 发现前256个字节都有偏差。
2.  **长期偏差 (Long-Term Biases)**:
    *   Fluhrer-McGrew (2000): 某些连续值存在偏差（如 0,0 和 0,1）。
    *   Mantin's ABSAB Bias (2005): 字节对 $(A, B)$ 重复出现的概率偏差。

#### RC4 NOMORE 攻击 (Usenix Security ’15)
*   **目标**: 彻底攻破 RC4。
*   **手段**: 结合新发现的偏差 + 明文恢复技术。
*   **成果**: 破解 WPA-TKIP (1小时)，攻击 HTTPS (75小时)。
*   **攻击条件**: 需要周围有已知明文 (Surrounding known plaintext)。
*   **HTTPS 攻击场景**:
    *   利用 HTTP 请求头（User-Agent, Host 等）作为已知明文。
    *   Cookie 是攻击目标（被已知明文包围）。
    *   攻击者诱导受害者访问恶意网站，注入代码不断生成请求。
    *   捕获加密流量，统计密文分布，利用偏差推算出 Cookie 内容。
    *   网站: [rc4nomore.com](http://www.rc4nomore.com)

---

## 作业 (Homework)

*   **6.4**: 分析 ECB 和 CBC 模式下的误差传播（单块错误和单位错误的影响）。
*   **6.8**: 分析 8-bit CFB 模式下密文字符传输错误的传播范围。
*   **6.10**: 在 CTR 模式下，若已知某计数器值对应的明文块，如何推导加密函数的输出？
*   **7.8**: 什么样的 RC4 密钥会导致初始化后 S 数组保持不变（即仍为 0-255 升序排列）？