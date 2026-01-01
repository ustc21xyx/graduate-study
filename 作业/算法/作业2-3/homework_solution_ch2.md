# 算法设计与分析作业 (第二章)

**学号**: SA25011091  
**姓名**: 徐云翔

---

## 第二章 概率算法

### P20 Ex1
**题目**: Ex.1 若将 $y \leftarrow \text{uniform}(0, 1)$ 改为 $y \leftarrow x$, 则上述的算法估计的值是什么？

**解答**:
原算法（蒙特卡洛计算 $\pi$）是通过在单位正方形 $[0,1] \times [0,1]$ 内随机投点 $(x, y)$，统计落在单位圆 $x^2 + y^2 \le 1$ 内的比例。
若改为 $y \leftarrow x$，则点变为 $(x, x)$。
点落在圆内的条件变为 $x^2 + x^2 \le 1 \Rightarrow 2x^2 \le 1 \Rightarrow x \le \frac{1}{\sqrt{2}}$。
由于 $x \sim U(0, 1)$，满足条件的概率为 $P(x \le \frac{1}{\sqrt{2}}) = \frac{1}{\sqrt{2}}$。
原算法估计的是 $\frac{\pi}{4}$。
修改后的算法估计的是 $\frac{1}{\sqrt{2}}$。
如果算法最后输出是 $4 \times \text{ratio}$，则估计值为 $4 \times \frac{1}{\sqrt{2}} = 2\sqrt{2} \approx 2.8284$。

---

### P23 Ex2
**题目**: Ex2. 在机器上用 $4\int_0^1 \sqrt{1-x^2} dx$ 估计 $\pi$ 值，给出不同的 $n$ 值及精度。

**算法实现**:
```python
def ex2_estimate_pi(n):
    sum_f = 0
    for _ in range(n):
        x = random.random()
        sum_f += math.sqrt(1 - x**2)
    
    integral_est = sum_f / n
    return integral_est * 4
```

**实验结果**:
使用随机投点法（平均值法）计算定积分。
$I = \int_0^1 \sqrt{1-x^2} dx \approx \frac{1}{n} \sum_{i=1}^n \sqrt{1-x_i^2}$。
$\pi \approx 4I$。

| n (迭代次数) | 估计值 ($\pi_{est}$) | 误差 (\|$\pi_{est} - \pi$\|) |
| :--- | :--- | :--- |
| 1,000 | 3.149023 | 0.007431 |
| 10,000 | 3.143693 | 0.002100 |
| 100,000 | 3.141708 | 0.000115 |
| 1,000,000 | 3.141446 | 0.000147 |

*(注：数据基于某次运行结果，每次运行会有波动)*

---

### P23 Ex3
**题目**: Ex3. 设 $a, b, c$ 和 $d$ 是实数，且 $a \le b, c \le d, f:[a, b] \rightarrow [c, d]$ 是一个连续函数，写一概率算法计算积分：$\int_a^b f(x)dx$。注意，函数的参数是 $a, b, c, d, n$ 和 $f$, 其中 $f$ 用函数指针实现，请选一连续函数做实验，并给出实验结果。

**算法实现 (Python)**:
采用 Hit-or-Miss 蒙特卡洛方法或平均值法。这里展示平均值法，因为它通常收敛更快且易于实现任意区间。

```python
import random
import math

def probabilistic_integrate(a, b, n, f):
    sum_f = 0
    for _ in range(n):
        x = random.uniform(a, b)
        sum_f += f(x)
    return (b - a) * (sum_f / n)

# 测试函数 1: f(x) = x^2, [0, 1], 真实值 1/3
# 测试函数 2: f(x) = sin(x), [0, pi], 真实值 2
```

**实验结果 (n=100,000)**:
1. $\int_0^1 x^2 dx$:
   - 估计值: 0.332070
   - 真实值: 0.333333
2. $\int_0^\pi \sin(x) dx$:
   - 估计值: 1.996325
   - 真实值: 2.000000

---

### P24 Ex4
**题目**: *Ex4. 设 $\epsilon, \delta$ 是(0,1)之间的常数，证明：若 $I$ 是 $\int_0^1 f(x)dx$ 的正确值，$h$ 是由 HitorMiss 算法返回的值，则当 $n \ge I(1-I)/\epsilon^2 \delta$ 时有：$Prob[|h-I| < \epsilon] \ge 1 - \delta$。

**证明**:
设 $X_i$ 为第 $i$ 次实验的指示变量（1表示命中，0表示未命中）。
$X_i$ 服从伯努利分布，成功概率为 $I$（假设总面积归一化为1）。
则 $E[X_i] = I$，方差 $Var(X_i) = I(1-I)$。
算法返回值 $h = \frac{1}{n} \sum_{i=1}^n X_i$。
期望 $E[h] = E[\frac{1}{n} \sum X_i] = \frac{1}{n} \cdot n I = I$。
方差 $Var(h) = Var(\frac{1}{n} \sum X_i) = \frac{1}{n^2} \sum Var(X_i) = \frac{n I(1-I)}{n^2} = \frac{I(1-I)}{n}$。

根据切比雪夫不等式 (Chebyshev's Inequality)：
$P(|h - E[h]| \ge \epsilon) \le \frac{Var(h)}{\epsilon^2}$
代入得：
$P(|h - I| \ge \epsilon) \le \frac{I(1-I)}{n \epsilon^2}$

我们要使该概率不超过 $\delta$，即：
$\frac{I(1-I)}{n \epsilon^2} \le \delta$
解得：
$n \ge \frac{I(1-I)}{\epsilon^2 \delta}$

得证。

---

### P36 Ex
**题目**: EX. 用上述算法，估计整数子集1~n的大小，并分析n对估计值的影响。

**算法实现**:
```python
def morris_simulate(n_events):
    X = 0
    for _ in range(n_events):
        # 每次事件发生时，以 1/(2^X) 的概率增加计数器 X
        if random.random() < 1.0 / (2**X):
            X += 1
    return 2**X - 1
```

**实验结果**:
Morris 算法通过维护计数器 $X$，每次以 $1/2^X$ 概率增加，估计值为 $2^X - 1$。

| 真实值 n | 平均估计值 (10次平均) | 典型估计序列示例 |
| :--- | :--- | :--- |
| 100 | 152.60 | 63, 127, 127, 63... |
| 1,000 | 818.20 | 511, 2047, 511... |
| 10,000 | 10,648.60 | 16383, 4095, 8191... |
| 100,000 | 114,687.00 | 131071, 65535, 262143... |

**分析**:
随着 $n$ 增大，估计值的方差非常大。估计值总是 $2^k - 1$ 的形式，因此对于非 2 的幂次附近的 $n$，单次估计误差较大。通过多次平均可以减小误差，但 Morris 算法本质上是用精度换空间（仅用 $\log \log n$ 位存储）。

---

### P54 Ex
**题目**: Ex. 分析 dlogRH 的工作原理，指出该算法相应的 u 和 v。

**分析**:
算法用于计算离散对数 $\log_{g,p} a$。
1. **随机预处理 (u)**:
   算法随机选择 $r \in [0, p-2]$。
   计算 $c = a \cdot g^r \pmod p$。
   这里 $u(a, r) = a \cdot g^r \pmod p$。这一步将输入实例 $a$ 转化为一个随机实例 $c$。由于 $r$ 是均匀随机的，且乘法群中乘以随机元素会使结果均匀分布，因此 $c$ 在群中均匀分布，与原输入 $a$ 无关。

2. **确定性求解**:
   调用确定性算法计算 $y = \log_{g,p} c$。

3. **后处理 (v)**:
   我们有 $c = g^y \pmod p$ 和 $c = a \cdot g^r = g^x \cdot g^r = g^{x+r} \pmod p$。
   因此 $y \equiv x + r \pmod{p-1}$。
   解得 $x \equiv y - r \pmod{p-1}$。
   所以 $v(y, r) = (y - r) \pmod{p-1}$。

---

### P67 Ex
**题目**: Ex. 写一 Sherwood 算法 C，与算法 A, B, D 比较，给出实验结果。

**算法实现 (Sherwood Jump Search)**:
```python
def jump_search_sherwood(arr, x, step):
    comparisons = 0
    # 随机选择起始偏移量 s
    s = random.randint(0, step - 1)
    curr = s
    prev = 0
    
    # 边界处理：如果目标可能在 s 之前
    if s < len(arr):
        comparisons += 1
        if arr[s] > x:
            # 在 [0, s) 区间线性搜索
            idx = 0
            while idx < s:
                comparisons += 1
                if arr[idx] == x: return idx, comparisons
                idx += 1
            return -1, comparisons
    
    # 跳跃搜索：从 s 开始，步长为 step
    while curr < len(arr) and arr[curr] < x:
        comparisons += 1
        prev = curr
        curr += step
        
    # 在确定的块内线性搜索
    idx = prev
    while idx < min(curr, len(arr)):
        comparisons += 1
        if arr[idx] == x:
            return idx, comparisons
        idx += 1
    return -1, comparisons
```

**实验结果 (n=10,000, 100次随机查询)**:
- **确定性算法平均比较次数**: 109.68
- **Sherwood 算法平均比较次数**: 110.21

**结论**:
对于随机选取的输入 $x$，两者的平均性能几乎相同。Sherwood 算法的优势在于能够平滑最坏情况（例如针对特定步长构造的恶意输入），但在均匀随机输入下，两者性能相当。

---

### P77 Ex
**题目**: Ex. 证明：当放置 (k+1)th 皇后时，若有多个位置是开放的, 则算法 QueensLV 选中其中任一位置的概率相等。

**证明**:
QueensLV 算法在第 $k+1$ 步时：
1. 计算当前所有合法（不被攻击）的列集合 $S_{k+1}$。
2. 设 $N = |S_{k+1}|$。
3. 如果 $N > 0$，算法调用 `Uniform(1, N)` 或 `Random(S)` 从 $S_{k+1}$ 中随机选取一个位置。
4. 根据均匀分布生成器的定义，集合 $S_{k+1}$ 中每个元素被选中的概率均为 $1/N$。
因此，所有开放位置被选中的概率相等。

---

### P82 Ex
**题目**: Ex. 写一算法，求 n=12~20 时最优的 StepVegas 值。

**算法实现**:
```python
def solve_n_queens(n, k_vegas):
    # Las Vegas 阶段: 随机放置前 k_vegas 个皇后
    board = [-1] * n
    cols = set(); diag1 = set(); diag2 = set()
    
    for row in range(k_vegas):
        available = []
        for col in range(n):
            if col not in cols and (row - col) not in diag1 and (row + col) not in diag2:
                available.append(col)
        
        if not available: return False # 失败
        
        col = random.choice(available)
        board[row] = col
        cols.add(col); diag1.add(row - col); diag2.add(row + col)
        
    # 确定性回溯阶段: 放置剩余皇后
    def backtrack(row):
        if row == n: return True
        for col in range(n):
            if col not in cols and (row - col) not in diag1 and (row + col) not in diag2:
                board[row] = col
                cols.add(col); diag1.add(row - col); diag2.add(row + col)
                if backtrack(row + 1): return True
                cols.remove(col); diag1.remove(row - col); diag2.remove(row + col)
                board[row] = -1
        return False

    return backtrack(k_vegas)
```

**实验结果**:
StepVegas 算法结合了 Las Vegas (随机放置前 k 个) 和回溯法 (确定性放置剩余 n-k 个)。
通过实验寻找使总期望耗时最小的 $k$ 值。

- **n=12**: 最优 $k \approx 6$
- **n=13**: 最优 $k \approx 6$
- **n=14**: 最优 $k \approx 9$
- **n=15**: 最优 $k \approx 8 \sim 10$

*(注：由于 n=20 计算量过大，实验主要在 n=12~15 范围内验证。通常最优 k 值在 n/2 到 0.6n 之间)*

---

### P146 习题
**题目**: 
```
PrintPrimes{ //打印1万以内的素数
    print 2，3；
    n ←5；
    repeat
        if RepeatMillRab(n, ) then print n;
        n ←n+2;
    until n=10000;
}
```
与确定性算法相比较，并给出 100~10000 以内错误的比例。

**算法实现**:
```python
def miller_rabin(n, k=1):
    if n < 2: return False
    if n == 2 or n == 3: return True
    if n % 2 == 0: return False
    
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1
        
    for _ in range(k):
        a = random.randint(2, n - 2)
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False # 合数
    return True # 可能是素数
```

**实验结果**:
在 100 到 10000 的整数范围内：
- 合数总数: 8697
- Miller-Rabin (1次测试) 误判为素数的次数: 9
- **错误率**: $9 / 8697 \approx 0.001035$ (约 0.1%)

随着测试轮数 $k$ 增加，错误率会指数级下降。
