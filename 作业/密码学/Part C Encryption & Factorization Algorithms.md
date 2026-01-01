### Part C: Encryption & Factorization Algorithms**

#### **C1: Construction of RSA-like System**
**解：**
1.  **系统参数计算**：
    给定 $p=77, q=65$，模数 $n = pq = 5005$。
    由于 $p, q$ 均为合数且互质，欧拉函数 $\phi(n)$ 应按积性函数计算：
    $$ \phi(5005) = \phi(77)\phi(65) = (60)(48) = 2880 $$
    
2.  **私钥 $d$ 推导**：
    需满足 $e \cdot d \equiv 1 \pmod{\phi(n)}$，即 $13d \equiv 1 \pmod{2880}$。
    应用扩展欧几里得算法：
    $$ 2880 = 221 \times 13 + 7 $$
    $$ 13 = 1 \times 7 + 6 $$
    $$ 7 = 1 \times 6 + 1 \implies 1 = 7 - (13-7) = 2(7) - 13 $$
    代回整理得 $1 = 2(2880 - 221 \times 13) - 13 \implies 1 \equiv -443 \times 13 \pmod{2880}$。
    $$ d \equiv -443 \equiv 2437 \pmod{2880} $$

3.  **加密计算**：
    明文 $m=25$，密文 $c = m^e \pmod n$。
    $$ c = 25^{13} \pmod{5005} $$
    经模重复平方计算：
    $25^2 = 625, 25^4 \equiv 235, 25^8 \equiv 170 \pmod{5005}$
    $c \equiv 170 \times 235 \times 25 \equiv 2755 \pmod{5005}$。
    **结果：** $c = 2755$。

4.  **安全性分析**：
    该系统极不安全。$p, q$ 数值过小且均为合数，不仅易被直接分解，且合数结构破坏了 RSA 基于大素数分解困难性的安全假设，攻击者可轻易计算 $\phi(n)$ 并恢复私钥。

#### **C2: Pollard’s p-1 Factorization**
**解：**
目标分解 $n = 1022851$。选取基数 $a=2$，界限 $B=9$。
1.  **计算指数 $M$**：
    $$ M = \text{lcm}(1, 2, \dots, 9) = 2^3 \cdot 3^2 \cdot 5 \cdot 7 = 2520 $$
2.  **模幂运算**：
    计算 $x = 2^{2520} \pmod{1022851}$。
    经计算得 $x \equiv 362422$。
3.  **求最大公约数**：
    计算 $d = \gcd(x-1, n) = \gcd(362421, 1022851)$。
    得 $d = 631$。
4.  **验证因子**：
    $1022851 \div 631 = 1621$。
    **结果：** 因子为 631 和 1621。
    *(注：$631-1=630$ 为 7-smooth 数，故算法有效)*。

#### **C3: Fermat Factorization (Difference of Squares)**
**解：**
目标分解 $n = 34387$。寻找 $a^2 - n = b^2$。
1.  初始测试值 $a_0 = \lceil \sqrt{34387} \rceil = 186$。
2.  迭代检测：
    *   $a=186 \implies 186^2 - 34387 = 209$ (非平方数)
    *   $a=187 \implies 187^2 - 34387 = 582$ (非平方数)
    *   ... (略去中间迭代) ...
    *   $a=194 \implies 194^2 - 34387 = 3249$
3.  验证平方数：
    $\sqrt{3249} = 57$，即 $b=57$。
4.  计算因子：
    $p = a - b = 194 - 57 = 137$
    $q = a + b = 194 + 57 = 251$
    **结果：** $34387 = 137 \times 251$。

#### **C4: Deriving Bob’s Private Key (Common Modulus Attack)**
**解：**
1.  **分解模数 $n$**：
    Alice 持有私钥 $(d_A, n)$，可知 $e_A d_A - 1 = k\phi(n)$。利用此关系或直接对较小的 $n=197459$ 进行分解。
    $n = 197459 = 379 \times 521$。
2.  **计算欧拉函数**：
    $\phi(n) = (379-1)(521-1) = 378 \times 520 = 196560$。
3.  **计算 Bob 私钥**：
    需解 $e_B \cdot d_B \equiv 1 \pmod{\phi(n)}$，即 $131 d_B \equiv 1 \pmod{196560}$。
    利用扩欧算法求逆：
    $d_B = 131^{-1} \pmod{196560} = 36011$。
    **结果：** Alice 推导出 Bob 的私钥为 36011。

---

### **Chapter 9 Selected Problems**

#### **9.2 RSA Encryption/Decryption Calculations**
**解：**
*   **a.** ($n=33, \phi(n)=20, e=7$) $\Rightarrow d=3$。
    Enc: $5^7 \equiv 14 \pmod{33}$。Dec: $14^3 \equiv 5 \pmod{33}$。
*   **b.** ($n=55, \phi(n)=40, e=3$) $\Rightarrow d=27$。
    Enc: $9^3 \equiv 14 \pmod{55}$。Dec: $14^{27} \equiv 9 \pmod{55}$。
*   **c.** ($n=77, \phi(n)=60, e=17$) $\Rightarrow d=53$。
    Enc: $8^{17} \equiv 57 \pmod{77}$。Dec: $57^{53} \equiv 8 \pmod{77}$。
*   **d.** ($n=143, \phi(n)=120, e=11$) $\Rightarrow d=11$。
    Enc: $7^{11} \equiv 106 \pmod{143}$。Dec: $106^{11} \equiv 7 \pmod{143}$。
*   **e.** ($n=527, \phi(n)=480, e=7$) $\Rightarrow d=343$。
    Enc: $2^7 \equiv 128 \pmod{527}$。Dec: $128^{343} \equiv 2 \pmod{527}$。

#### **9.3 Ciphertext Decryption**
**解：**
已知 $C=10, e=5, n=35$。
分解 $n=5 \times 7 \Rightarrow \phi(n) = 4 \times 6 = 24$。
私钥 $d = 5^{-1} \pmod{24} = 5$ (因 $5^2=25 \equiv 1$)。
明文 $M = C^d \pmod n = 10^5 \pmod{35}$。
计算得 **$M=5$**。

#### **9.4 Key Recovery**
**解：**
已知 $e=31, n=3599$。
1.  分解 $n$：观察 $3599 = 60^2 - 1 \Rightarrow p=59, q=61$。
2.  计算 $\phi(n) = 58 \times 60 = 3480$。
3.  求逆 $d \equiv 31^{-1} \pmod{3480}$。
    解得 $d = 3031$。
    **结果：** 私钥为 3031。

#### **9.6 Common Factor Vulnerability**
**解：**
**有帮助。**
若某明文块 $M$ 与 $n$ 有公因子 (且 $M \neq 0 \pmod n$)，则 $\gcd(M, n)$ 必为 $n$ 的一个素因子 $p$。
一旦获得 $p$，即可计算 $q=n/p$ 及 $\phi(n)$，进而利用公钥 $e$ 算出私钥 $d$，破解整个系统。

#### **9.7 Security of Key Reuse**
**解：**
**不安全 (Unsafe)。**
RSA 的安全性依赖于 $\phi(n)$ 的保密性。若攻击者已知旧密钥对 $(e, d)$，则可构建 $k = ed - 1$，该值为 $\phi(n)$ 的倍数。利用此信息通过概率算法可高效分解 $n$，进而破解该模数下任意新的公钥对 $(e', d')$。必须更换模数 $n$。

#### **9.9 Miller-Rabin & RSA Computation**
**解：**
*   **a. 素性测试 (233-241)**：
    使用 Miller-Rabin (Base 2) 测试：
    233 (Prime), 235 (Composite), 237 (Composite), 239 (Prime), 241 (Prime)。
*   **b. 加密**：
    $n = 233 \times 241 = 56153$, $e=23$, $M=2$。
    $C = 2^{23} \pmod{56153} = 8388608 \pmod{56153} = 21811$。
*   **c. 私钥计算**：
    $\phi(n) = 232 \times 240 = 55680$。
    $d \equiv 23^{-1} \pmod{55680}$。
    经扩欧计算得 $d = 19367$。
*   **d. 解密**：
    计算 $M = 21811^{19367} \pmod{56153}$。
    验证结果为 **$M=2$**。