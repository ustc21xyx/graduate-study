# 事务处理 (I)：日志与恢复 (Log & Recovery)

**课程信息：**
*   **课程名称：** Advanced Database Systems (高级数据库系统)
*   **讲师：** 金培权 (jpq@ustc.edu.cn)

---

## 数据库保护 (Databases Protection)

数据库保护旨在排除和防止各种对数据库的干扰破坏，确保数据安全可靠，以及在数据库遭到破坏后尽快地恢复。

数据库保护通过四个方面来实现：
1.  **数据库的恢复技术 (Recovery)** [本章内容]：处理故障 (Deal with failure)。
2.  **并发控制技术 (Concurrency Control)** [第18 & 19章]：处理数据共享 (Deal with data sharing)。
3.  **完整性控制技术 (Integrity Control)**：启用约束 (Enable constraints)。
4.  **安全性控制技术 (Security Control)**：授权与认证 (Authorization and authentication)。

---

## 一、数据库的一致性 (Consistency)

### 完整性或一致性约束 (Integrity or consistency constraints)
*   数据必须满足的谓词 (Predicates)。
*   例如：
    *   $x$ 是关系 $R$ 的键 (Key)。
    *   $x \rightarrow y$ 在 $R$ 中成立。
    *   $Domain(x) = \{Red, Blue, Green\}$。

### 定义
*   **一致状态 (Consistent state)**：满足所有完整性约束的状态。
*   **一致的数据库 (Consistent DB)**：处于一致状态的数据库。

### 事务期间的一致性
数据库并不总是满足约束条件。
*   **示例**：约束 $a1 + a2 + \dots + an = TOT$。
*   **事务**：向 $a2$ 存款 $100。
    *   $a2 \leftarrow a2 + 100$
    *   $TOT \leftarrow TOT + 100$
*   **状态变化**：
    *   State 1 (一致) $\rightarrow$ State 2 (不一致，仅 $a2$ 更新，$TOT$ 未更新) $\rightarrow$ State 3 (一致，两者均更新)。

### 事务的 ACID 性质
*   **原子性 (Atomicity)**
*   **一致性 (Consistency)**
*   **隔离性 (Isolation)**
*   **持久性 (Durability)**

> **注意**：事务执行前后数据库是一致的，但在事务执行过程中（内部）不保证数据库的一致性。

---

## 二、事务的状态及原语操作

### 1. 事务 (Transaction)
*   定义：一个不可分割的操作序列，其中的操作要么都做，要么都不做。
*   **例子**：银行转账（A账户转账到B账户100元）。
    *   $A = A - 100$
    *   $B = B + 100$
    *   这两个操作是不可分的。

### 2. 事务的状态 [在日志中]
*   **`<Start T>`**：事务 $T$ 已开始。
*   **`<Commit T>`**：事务 $T$ 已成功完成，且所有修改都已反映到磁盘。
*   **`<Abort T>`**：事务 $T$ 已被终止，且所有修改都已被取消。

### 3. 事务的原语操作 (Primitives)
*   **`Input(x)`**：包含 $x$ 的磁盘块 $\rightarrow$ 内存。
*   **`Output(x)`**：包含 $x$ 的缓冲区块 $\rightarrow$ 磁盘。
*   **`Read(x,t)`**：
    1.  如有必要执行 `input(x)`。
    2.  $t \leftarrow$ 缓冲区中 $x$ 的值。
*   **`Write(x,t)`**：
    1.  如有必要执行 `input(x)`。
    2.  缓冲区中 $x$ 的值 $\leftarrow t$。

**事务示例 (银行转账 T1):**
```text
Read (A,t);
t ← t - 100;
Write (A,t);
Read (B,t);
t ← t + 100;
Write (B,t);
Output (A);
Output (B);
```
简记为：`r1(A)w1(A)r1(B)w1(B)`

### 4. SQL 对事务的支持
**SQL 标准**提供三个语句：
*   `Begin Transaction`
*   `Commit Transaction`
*   `Rollback Transaction`

**Oracle 数据库**：
*   语句：`Commit` (或 `Commit Work`)，`Rollback` (或 `Rollback Work`)。
*   **特点**：没有 `Begin Transaction` 语句。一旦连接数据库建立会话，就认为是一个事务的开始。

**Oracle 事务设置**：
```sql
SQL> set autocommit=on   -- 设置为每次语句执行都自动 Commit
SQL> set autocommit=off
SQL> update student set age=age-1;
SQL> rollback;           -- 取消前面的更新操作
SQL> update student set age=age-1;
SQL> commit;             -- 提交，修改生效不能再回退
```

**Oracle PL/SQL 中使用事务**：
若在程序中使用了 `Rollback` 或 `Commit`，则自动将之前的操作视为事务。

```sql
Create or Replace Procedure Transfer
(sender varchar2, receiver varchar2, amount number, val varchar2)
AS
  a Number:=0;
  b Number:=0;
  exp Exception;
Begin
  Select balance into a Where ID=sender;
  Select count(*) Into b From accounts where ID=receiver and name=val;
  If a<=amount or b=0 then
    Raise exp; -- 生成一个异常
  Else
    Update account Set balance=balance+100 where ID='B';
    Update account Set balance=balance-100 where ID='A';
  End If
  Commit;
EXCEPTION
  When exp Then
    Rollback;
    Raise_Application_Error(-20001, '余额不足或接收方账号有误');
End;
```

---

## 三、数据库系统故障分析

数据库的一致性 (Consistency of DB) 可能由于故障而被破坏。

### 1. 事务故障 (Transaction Failure)
发生在单个事务内部的故障。
*   **可预期的事务故障**：应用程序可以发现的故障（如余额不足）。由应用程序处理（如使用 `Rollback`）。
*   **非预期的事务故障**：如运算溢出、死锁等，导致事务被异常中止。应用程序无法处理，由系统进行处理。

### 2. 介质故障 (Media Failure)
*   **硬故障 (Hard Crash)**：一般指磁盘损坏。
*   导致磁盘数据丢失，破坏整个数据库。
*   处理方法：重装副本。

### 3. 系统故障 (System Failure)
*   **软故障 (Soft Crash)**：由于 OS、DBMS 软件问题或断电导致内存数据丢失，但磁盘数据仍在。
*   影响所有正在运行的事务，破坏事务状态，但不破坏整个数据库。
*   **后果**：
    1.  未完成事务对数据库的更新可能已部分写入数据库。
    2.  已提交事务对数据库的更新可能还留在缓冲区没来得及写入数据库。

---

## 四、数据库系统故障恢复策略

*   **目的**：恢复 DB 到一致状态。
*   **基本原则**：冗余 (Redundancy)。
*   **实现方法**：
    1.  定期转储 (Dump) 整个数据库。
    2.  建立事务日志 (Log)。
    3.  通过备份和日志进行恢复。

**恢复过程 (The recovery process):**
1.  **介质故障**：首先重装副本，然后利用日志恢复。
2.  **系统故障/事务故障**：利用日志文件进行恢复，一直恢复到故障发生点。
    *   Undo (撤销) 未完成的事务。
    *   Redo (重做) 已提交但未写入磁盘的事务。

---

## 五、Undo 日志 (Undo Logging)

### 1. 基本概念
*   记录了所有更新操作的具体细节。
*   日志文件的登记严格按事务执行的时间次序。
*   **内容**：
    *   `<Start T>`
    *   `<Commit, T>` 或 `<Abort T>`
    *   更新操作记录：**`<T, x, old-value>`** (事务标识，对象，**更新前的值**)。

### 2. Undo 日志规则 (关键)
1.  事务的每一个修改操作都生成一个日志记录 `<T, x, old-value>`。
2.  **预写日志 (Write Ahead Logging, WAL)**：在数据 $x$ 被写到磁盘之前，对应修改的日志记录必须已被写到磁盘上。
3.  当事务的所有修改结果都已**写入磁盘后**，才将 `<Commit, T>` 日志记录写到磁盘上。

**为什么需要 WAL?**
*   **Write data** 和 **Write log** 是两次操作。
*   如果先写 Data 后写 Log：一旦写 Log 前发生故障，Data 已修改但无 Log 记录，无法恢复。
*   如果先写 Log 后写 Data：即使写 Data 前故障，DBMS 可借助 Log 知道不一致并恢复 (Undo)。

### 3. 基于 Undo 日志的恢复
**策略**：忽略已提交事务（因为 Undo 规则保证 `<Commit, T>` 写入前数据已落盘），只撤销未提交事务。

**恢复步骤**：
1.  **从头扫描日志**：找出所有**没有** `<Commit, T>` 或 `<Abort, T>` 的事务，放入事务列表 $L$ 中。
2.  **从尾部开始扫描日志 (反向)**：
    *   遇到日志记录 `<T, x, v>` (v是旧值)。
    *   如果 $T \in L$：
        *   执行 `write(X, v)`
        *   执行 `output(X)`
3.  对于列表 $L$ 中的每个事务 $T$：
    *   在日志中写入 `<Abort, T>`。

**Undo 日志总结**：
*   记录修改前的**旧值**。
*   写入 `<Commit, T>` 之前必须先将数据写入磁盘。
*   恢复时忽略已提交事务，只撤销未提交事务（有 `<Commit, T>` 的事务肯定已写回磁盘）。
*   **缺点**：频繁写磁盘（每次 Commit 都要强制刷盘数据），性能较差。

---

## 六、Redo 日志 (Redo Logging)

### 1. 基本概念与规则
*   **内容**：更新操作记录为 **`<T, x, v>`**，其中 **$v$ 是新值 (new value)**。
*   **规则**：
    1.  **WAL**：在 $x$ 被写到磁盘之前，对应修改的 Redo 日志记录必须已被写到磁盘上。
    2.  在数据写回磁盘**前**，先写 `<Commit, T>` 日志记录。

### 2. 基于 Redo 日志的恢复
**策略**：没有 `<Commit, T>` 的操作必定没有改写磁盘数据（规则保证），因此恢复时不理会；有 `<Commit, T>` 的结果可能还未写回磁盘，因此需要 Redo。

**恢复步骤**：
1.  **从头扫描日志**：找出所有**有** `<Commit, T>` 的事务，放入事务列表 $L$ 中。
2.  **从首部开始扫描日志 (正向)**：
    *   遇到日志记录 `<T, x, v>` (v是新值)。
    *   如果 $T \in L$：
        *   执行 `write(X, v)`
        *   执行 `output(X)`
3.  对于未提交的事务，在日志中写入 `<Abort, T>`。

### 3. Undo vs. Redo

| 特性 | Undo 日志 | Redo 日志 |
| :--- | :--- | :--- |
| **更新策略** | 立即更新 (乐观) | 延迟更新 (悲观) |
| **Commit 规则** | 数据落盘 **后** 写 Commit 记录 | 数据落盘 **前** 写 Commit 记录 |
| **记录的值** | 旧值 (Old value) | 新值 (New value) |
| **内存/磁盘代价** | 内存代价小 (不需缓存数据)，磁盘 I/O 高 (频繁写) | 内存代价高 (需缓存数据直到 Commit)，磁盘 I/O 低 |
| **恢复代价** | 恢复代价高 (可能需撤销很多) | 恢复代价小 (重做) |

---

## 七、Undo/Redo 日志

### 1. 基本概念
结合了 Undo 和 Redo 的特点。
*   **日志记录**：**`<T, x, v, w>`**
    *   $v$ 是旧值 (old value)
    *   $w$ 是新值 (new value)
*   **规则 (WAL)**：在 $x$ 被写到磁盘之前，对应修改的日志记录必须已被写到磁盘上。

### 2. 基于 Undo/Redo 日志的恢复
**步骤**：
1.  **正向扫描日志**：
    *   将有 `<commit>` 的事务放入 **Redo 列表**。
    *   将没有结束的事务放入 **Undo 列表**。
2.  **反向扫描日志 (Undo 阶段)**：
    *   对于 `<T, x, v, w>`，若 $T$ 在 Undo 列表中：
        *   执行 `Write(x, v)` (写入旧值)
        *   执行 `Output(x)`
3.  **正向扫描日志 (Redo 阶段)**：
    *   对于 `<T, x, v, w>`，若 $T$ 在 Redo 列表中：
        *   执行 `Write(x, w)` (写入新值)
        *   执行 `Output(x)`
4.  对于 Undo 列表中的 $T$，写入 `<abort, T>`。

**重要顺序**：**先 Undo 后 Redo**。
*   原因：如果同一数据项被不同事务多次修改，先 Redo 后 Undo 可能导致数据错误（例如 A 先变为 1100 后被 Undo 回 1000，若次序颠倒则最终值错误）。

---

## 八、检查点 (Checkpoint)

### 问题
当系统故障发生时，必须扫描整个日志来确定 Undo 和 Redo 列表。
*   搜索过程太耗时。
*   导致 Redo 列表很大，恢复时间过长。

### 1. 简单检查点 (Simple/Quiescent Checkpoint)
**周期性执行**：
1.  **停止接受新事务**。
2.  等待所有当前事务结束 (commit/abort)。
3.  将所有日志记录刷新到磁盘 (flush log)。
4.  将所有缓冲区数据刷新到磁盘 (flush buffers/DB)。
5.  在日志中写入 `<checkpoint>` 记录。
6.  恢复事务处理。

### 2. 基于检查点的恢复 (Checkpoint-based recovery)
*   **原理**：检查点技术保证 `<checkpoint>` 之前的所有 commit 操作结果已写回数据库，恢复时**不需要 REDO** 检查点之前的事务。
*   **恢复范围**：只需从检查点开始扫描日志。

**恢复逻辑 (针对非静止检查点概念)**：
假设检查点开始于 $ts$ (`Start CHPT`)，结束于 $te$ (`End CHPT`)，故障发生于 $tf$。
*   $T1, T3$ 在检查点前已提交 $\rightarrow$ 忽略。
*   $T2$ 在检查点前开始，检查点中未提交，后 Abort $\rightarrow$ 需要处理。
*   $T4$ 在检查点期间开始，故障前提交 $\rightarrow$ **REDO**。
*   $T5$ 在检查点后开始，故障时未提交 $\rightarrow$ **UNDO**。

**分类**：
*   **UNDO 列表**：故障发生时未提交的事务（如 T5）。
*   **REDO 列表**：故障发生前已提交，但在检查点之后活动的事务（如 T4）。

> **非静止检查点 (Non-quiescent checkpoint)**：允许在检查点期间开启新事务（详情参见教材 17.2.5, 17.3.3, 17.4.3）。

---

## 九、日志轮转技术 (Log Rotation)

*   **问题**：数据库日志产生很快，占用大量磁盘。但大部分旧日志随时间推移已失效（数据已安全落盘）。
*   **解决方案**：采用日志轮转节省存储。
*   **机制**：
    *   **联机日志文件 (Online Log)**：循环使用 (Log.1 -> Log.2 -> ... -> Log.6 -> Log.1)。
    *   **归档日志文件 (Archived Log)**：将旧的日志归档到廉价磁盘或磁带，用于长期备份。