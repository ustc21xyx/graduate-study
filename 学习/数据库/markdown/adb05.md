# 缓冲区管理 (Buffer Management)

**核心思想**：通过将可能被访问的页面（Pages）保留在内存（Buffer Frames）中，最大限度地减少磁盘 I/O 的次数。

## 一、缓冲区结构

### 1. 结构层次
*   **上层请求 (Page Requests from Higher Levels)**：来自查询计划、执行引擎等。
*   **缓冲池 (BUFFER POOL)**：位于主存 (MAIN MEMORY) 中。
    *   由多个 **帧 (Frame)** 组成。
    *   **磁盘页 (Disk Page)**：数据存在磁盘上。
    *   **空闲帧 (Free Frame)**：内存中未被占用的位置。
*   **磁盘 (DISK)**：存储数据库 (DB)。
*   **机制**：
    *   DBMS 操作数据必须在内存 (RAM) 中进行。
    *   缓冲区管理器 (Buffer Mgr) 隐藏了部分数据不在内存中的事实。
    *   帧的选择由 **置换策略 (Replacement Policy)** 决定。

### 2. Frame 的参数
每个 Frame 维护以下状态信息：
*   **Dirty (脏位)**：Frame 中的块是否已被修改。
*   **Pin-count (引用计数)**：Frame 中的块已被请求且尚未释放的计数（即当前的使用者数量）。
*   **Latch (锁)**：是否加锁（*其他参数）。

### 3. 操作流程

#### 当请求块时 (Request Block)
1.  **若请求的块不在缓冲池中**：
    *   选择一个 Frame 用于置换 (Replacement)。
    *   **若该 Frame 为 Dirty**（块被修改且未写回磁盘）：将其写回磁盘。
    *   将请求的块读入选定的 Frame。
2.  **Pin (固定)**：增加该 Frame 的 `pin-count`，并返回其内存地址。

#### 当释放块时 (Release Block)
1.  **Unpin (取消固定)**：请求者必须对包含该块的 Frame 进行 unpin 操作（减少 `pin-count`）。
2.  **Set Dirty**：请求者必须指示块是否已被修改（使用 `dirty` 位标记）。

---

## 二、缓冲区置换策略

*   **基本原则**：
    *   通过 **置换策略 (Replacement Policy)** 选择被置换的 Frame。
    *   只有 `pin-count = 0` 的 Frame 才是置换的候选者。
    *   策略对 I/O 次数影响巨大，取决于 **访问模式 (Access Pattern)**。

### 1. 理论最优算法：OPT 算法 (Belady's Algorithm)
*   **原理**：每次都置换以后永远也用不到的页面；如果都有用，则淘汰“最久以后”才会被再用到的页面。
*   **特点**：
    *   必须预先知道全部的页面访问序列。
    *   在实际 DBMS/OS 中无法实现，仅具理论意义。
    *   在实验中作为算法性能的**上界**进行对比。

### 2. LRU (Least-Recently-Used)
*   **应用**：Oracle, Sybase, Informix。
*   **原理**：
    *   所有 Frame 按照最近一次访问时间排列成一个链表。
    *   基于 **时间局部性 (Temporal Locality)** 假设：越是最近访问的，未来被访问概率越高。
    *   总是替换 LRU 端（最近最少使用）的 Frame。
*   **优点 (Pros)**：
    *   对于热点页面的重复访问效果好。
    *   选择受害页 (Victim selection) 的复杂度为 $O(1)$。
*   **缺点 (Cons)**：
    *   **缓存污染 (Sequential flooding)**：LRU + 重复的顺序扫描 (Sequential Scans) 会导致缓存被只用一次的数据充满。
    *   每次访问都需要修改 LRU 链表，并发性能差。
    *   如果访问不满足时间局部性，性能较差。
    *   只考虑最近一次访问，不考虑访问频率。

### 3. LRU-K
*   **背景**：LRU 不考虑 Frame 的访问频率。
*   **原理**：如果某个 Frame 的访问次数达到了 $K$ 次以上，则应当尽量不置换。
*   **实现**：维护 2 个 LRU 链表。
    1.  **访问次数 < K 的链表**：优先按照 LRU 策略置换。
    2.  **访问次数 ≥ K 的链表**：保证高频访问的页尽量在 Buffer 中。
*   **结论**：
    *   实验表明 $K$ 并非越大越好，**LRU-2** 性能较好。
    *   **缺点**：需要额外记录访问次数（历史信息）。

### 4. 2Q
*   **原理**：与 LRU-2 类似。
*   **区别**：访问 1 次的队列采用 **FIFO** (先进先出)，而不是 LRU。

### 5. S3-FIFO
*   **全称**：Simple, Scalable caching with three Static FIFO queues (SOSP 2023)。
*   **结构**：2 个 FIFO + 1 个 ghost FIFO 队列。
*   **目的**：让 "one-hit wonder" (只访问一次) 的对象能够被快速逐出。

### 6. Second-Chance FIFO
*   **原理**：
    *   所有 Frame 组成 FIFO 链表，每个 Frame 附加一个 `bit` 位，初始为 0。
    *   当页面被访问时，`bit` 置为 1。
    *   **置换逻辑**：当队首 (F0) 页被选中置换时：
        *   若 `bit = 1`：置为 0 并移到队尾 (FI)，给予第二次机会。
        *   若 `bit = 0`：被选中置换。
*   **特点**：
    *   避免高频访问但最近一轮未被访问的 Frame 被换出。
    *   空间代价低（仅 1 bit）。
    *   **缺点**：置换时需要移动多个元素，理论性能比 LRU 差。

### 7. CLOCK
*   **应用**：MS SQL Server, PostgreSQL, GaussDB。
*   **目的**：避免 Second-Chance FIFO 每次访问时的链表调整代价。
*   **实现**：
    *   将 Second-Chance FIFO 组织成 **环形**。
    *   $N$ 个 Frame 组成环形，`current` 指针指向当前 Frame。
    *   每个 Frame 有一个 `referenced` 位（初始 0，被访问置 1）。
*   **置换逻辑**：
    *   从 `current` 开始检查：
        1.  若 `pin-count > 0`：`current` 增加 1（跳过）。
        2.  若 `referenced = 1`：将其关闭（置 0）并增加 `current`（给予机会，保证最近的不被替换）。
        3.  若 `pin-count = 0` 且 `referenced = 0`：替换该 Frame，同时 `current` 加 1。
*   **注意**：`Current` 指针只在置换时更新，访问命中时不改变。

### 8. SIEVE (NSDI’24 Best Paper)
*   **背景**：解决 Second Chance FIFO 和 Clock "被访问页面提升太激进" 的问题。
*   **区别**：
    *   **Lazy Promotion (延迟提升)**：访问过的页不移到队首 (FI)，而是留在原地。
    *   **Quick Demotion (快速降级)**：不总是从队首 (FO) 选择替换，而是从当前 hand 指针选择。
    *   让 one-hit 页面快速换出。

### 9. SSD 上的置换算法 (SSD-aware)
*   **背景**：闪存读快写慢，且写次数有限。减少对闪存的写是重要指标。
*   **常见算法**：
    *   **CFLRU (Clean-First LRU)**：优先置换干净页 (Clean-first)。
    *   **LRU-WSR (Write Sequence Reordering)**：Clean-first + cold flag。置换顺序：clean > cold dirty > hot dirty。
    *   **AD-LRU**：Cold LRU list + Hot LRU list，动态调整两个 LRU。

### 10. 操作系统 vs DBMS 缓冲区
**为何不直接使用 OS 缓冲区管理？**
1.  **预测能力**：DBMS 经常能预测访问模式 (Access Pattern)，可以使用更专门的策略，有利于 **预取 (pre-fetch)** 策略的有效使用。
2.  **强制写回 (Forced Write-Back)**：DBMS 需要强制写回磁盘的能力（如 WAL 协议）。OS 的缓冲写回通常推迟实际磁盘修改，不能保证写顺序。

---

## 三、缓冲区管理器的实现

### 1. 总体架构
*   **调用层级**：
    1.  **文件/记录/索引管理**：处理 `Insert_Record`, `Create_Table` 等 -> 发出 **Record 请求**。
    2.  **Buffer Manager**：处理 `FindFrame`, `FixPage` 等 -> 发出 **Frame 请求**。
    3.  **Storage Manager**：处理物理 I/O -> 发出 **Page 请求**。
*   **反面教材**：直接基于文件系统（如直接使用 `fopen`, `fseek`, `fwrite`）会导致：
    *   不能保证 WAL。
    *   不利于查询优化。
    *   不适应应用需求。

### 2. 概念对比
| 概念 | 描述 | 对应关系 |
| :--- | :--- | :--- |
| **Disk File** | 物理形式是 bits/bytes。Block 是 OS/DBMS 对文件的抽象（通过 offset 控制）。 | File = Set of pages |
| **Buffer** | 内存中的结构。 | Buffer = Set of frames |
| **映射** | | 通常：**Frame 大小 = Page 大小** |

### 3. 数据结构定义

#### Frame 存储结构
Buffer 是 Frame 的列表，每个 Frame 存放一个磁盘块。
```c
#define FRAMESIZE 4096
struct bFrame {
    Char field [FRAMESIZE];
};
#define BUFSIZE 1024 // frame数目
bFrame buf[BUFSIZE]; // 也可以是用户配置的值
```

#### Buffer Control Block (BCB)
维护 Buffer 中所有 Frame 的信息。
```c
struct BCB {
    BCB();
    int page_id;   // 对应的页号
    int frame_id;  // 在Buffer中的位置
    int count;     // Pin count
    int time;      // 访问时间/LRU信息
    /* int latch; */ // 锁
    int dirty;     // 脏位
    BCB * next;    // 链表指针
};
```

### 4. Frame 的查找 (Lookup)
*   **读磁盘块**：根据 `page_id` 确定 Buffer 中是否存在 Frame。
*   **写磁盘块**：根据 `frame_id` 快速找到文件中对应的 `page_id`。
*   **索引机制**：建立 Frame-Page 之间的索引，通常使用 **Hash Table**（需要建立 2 个）：
    1.  `BCB hTable[BufferSize]`：Page to Frame。
    2.  `int hTable[BufferSize]`：Frame to Page。
    *   简单 Hash 函数示例：$H(k) = (page\_id) \% (buffersize)$。

### 5. Buffer Manager 基本功能 (API)
*   **FixPage(int page_id)**：将对应 `page_id` 的页读入 Buffer。如果 Buffer 已满，需选择换出的 Frame。
*   **FixNewPage()**：在插入数据时申请一个新 Page 并将其放在 Buffer 中。
*   **SelectVictim()**：选择换出的 `frame_id`。
*   **FindFrame(int page_id)**：查找给定的 Page 是否已在某个 Frame 中。
*   **SetDirty(int frame_id)**：标记 Frame 为脏。

### 6. 数据库文件组成
*   **数据文件**：首块在 `Insert_Record` 时创建（调用 `FixNewPage`），块号一般从 0 开始。
*   **系统目录文件**：首块一般在 `Create_Table` 时创建（调用 `FixNewPage`）。
*   **注意**：所有数据和元数据操作都**唯一通过 Buffer Manager** 来请求 Page。

### 7. 存储管理器 (Storage Manager)
*   **功能**：从磁盘读写物理数据，为 Buffer Manager 提供 Page 抽象。
*   **接口**：
    *   `OpenFile(string filename)` / `CloseFile()`
    *   `ReadPage(int page_id)`
    *   `WritePage(int frame_id, bFrame frm)`
    *   `FileSeek(int offset, int pos)`
    *   `GetNumPages()` / `IncreaseNumPages()`

### 8. 总体结构图
```mermaid
graph TD
    A[File, Record & Access Methods] -->|Record请求| B[Buffer Manager]
    B -->|Page请求| C[Storage Manager]
    B <-->|管理| D[Buffer (Main Memory)]
    C -->|Disk I/O| E[Database File]

    subgraph BM_Functions [Buffer Manager Functions]
        B1[FixPage]
        B2[FixNewPage]
        B3[SelectVictim]
        B4[Hash Lookup]
        B5[SetDirty]
    end

    subgraph SM_Functions [Storage Manager Functions]
        C1[OpenFile/CloseFile]
        C2[ReadPage/WritePage]
        C3[FileSeek]
        C4[Inc/GetNumPages]
    end
```