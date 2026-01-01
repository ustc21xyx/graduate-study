# 高级数据库系统 - 第1章 数据库系统概述

## 课程概述

### 课程目的

- 熟悉经典数据库系统结构
- 熟悉大数据存储与管理技术（NoSQL & NewSQL）

| 课程层级 | 课程名称 | 导向 |
| :--- | :--- | :--- |
| 本科课程 | 数据库原理/数据库系统及应用 | Application-Oriented |
| 硕士课程 | 高级数据库系统 | System-Oriented |

### 课程内容

**Part 1: Architecture of Classic Database Systems（经典数据库系统架构）**
- 数据表示与存储
- 缓冲区管理
- 索引结构
- 查询处理
- 事务处理

**Part 2: Implementation of Modern NoSQL Database Systems（现代 NoSQL 数据库系统实现）**
- SQL vs. NoSQL/NewSQL
- 系统架构
- 存储技术
- 高可用、高吞吐、高扩展技术

### 课程安排

**教学形式：** 讲课 + 实验
- 60 学时讲授，20 学时实验

**教材：**
- Database System Implementation (2th), H. Garcia-Molina, J. D. Ullman, J. Widom. 机械工业出版社
- 杜小勇，等. 数据库管理系统原理与实现，清华大学出版社，2024
- Literature from recent top conferences/journals

**参考文献：**
- Raghu Ramakrishnan et al. Database Management Systems (Third Edition), 2003
- Joseph M. Hellerstein, Michael Stonebraker and James Hamilton, Architecture of a Database System, 2007
- Peter Bailis, Joseph M. Hellerstein, Michael Stonebraker, Readings in Database Systems, 5th Edition, 2015
- Christof Strauch, NoSQL Databases
- Shashank Tiwari, Professional NoSQL, John Wiley & Sons, Inc., 2011

**考核方式：**
- 期末考试 60%
- 作业 20%：约 6 次作业
- 实验 20%：1 个实验，独立完成

**预备知识：**
- 数据库系统原理，SQL，数据库应用编程
- C/C++

---

## 一、数据库系统的基本概念

### 1. 数据 (Data)

**定义：** 数据是数据库中存储的基本对象，是人们用来反映客观世界而记录下来的可以鉴别的符号。

**数据的种类：**
- 数值数据：0-9
- 非数值数据：字符、文字、声音、图形、图像等

**数据的特点：** 数据与其语义是不可分的。

**示例 1：** 93 是一个数据
- 语义 1：学生某门课的成绩
- 语义 2：某人的体重
- 语义 3：计算机学院 2016 级学生人数

**示例 2：** 学生档案记录（李明，197205，中国科大，1990）
- 语义 1：学生，出生年月，所在学校，毕业年份
- 语义 2：学生，出生年月，录取大学，入学时间

### 2. 数据库 (Database, DB)

**定义：** 数据库是长期储存在计算机内、有组织的、可共享的大量数据的集合。

**基本特征：**
- 数据按一定的数据模型组织、描述和储存
- 可为各种用户共享
- 数据间联系密切，具有最小的冗余度和较高的独立性
- 服务于某个特定的应用

**示例：** 图书馆的图书数据库、机场的航班数据库、银行数据库等。

### 3. 数据库模式 (Schema)

**定义：** 数据库模式是数据库中全体数据的逻辑结构和特征的描述。

- **数据库** = 数据
- **数据库模式** = 数据的语义

**示例：**
```
模式：学生(学号:char, 姓名:char, 年龄:int)

数据库：
| 学号 | 姓名 | 年龄 |
| 001 | 张三 | 20 |
| 002 | 李四 | 21 |
| 003 | 王五 | 22 |
```

### 4. 数据库管理系统 (DBMS)

**定义：** DBMS (Database Management System) 是计算机程序的集合，用于创建和维护数据库。

**特点：**
- 位于操作系统和用户应用之间（传统架构）
- 总是基于某种数据模型
- 数据库厂商的产品通常指 DBMS，如 Oracle11g、Microsoft SQL Server 2008、DB2、MySQL 等

**架构层次：**
```
用户应用
   ↓
  DBMS
   ↓
操作系统
```

**新趋势：DBOS (Database-Oriented Operating System)**
- 2020-2022 年，Michael Stonebraker 等人提出将 DBMS 与操作系统深度融合的概念

### 5. 数据库系统 (DBS)

**定义：** DBS (DataBase System) 指在计算机系统中引入了数据库后的系统，即采用了数据库技术的计算机系统。

**组成结构：**
```
终端用户 → 应用程序 → 应用程序开发工具 (.NET, JAVA)
                         ↓
              数据库管理系统 (Oracle/DB2/SQL Server)
                         ↓
                  操作系统 (Windows/Linux)
                         ↓
                       数据库
```

### 6. 数据库系统中的三个主要问题

| 问题 | 描述 | 课程 |
| :--- | :--- | :--- |
| **DBMS 实现问题** | 如何设计和实现一个 DBMS 来高效的组织和管理数据库？ | 研究生课程内容 |
| **数据库设计问题** | 如何针对特定应用的需求设计一个合理的数据库结构？ | 本科课程内容 |
| **数据库存取问题** | 应用程序如何有效地存取数据库中的数据？ | 本科课程内容 |

---

## 二、DBMS 实现问题

### 1. 虚拟 DBMS：Megatron 2000

**系统概述：**
- UNIX 下的关系型 DBMS，支持 SQL
- 关系通过文件（ASCII）存储，如 R 存储在 `/usr/db/R` 中
- 数据库模式存储在特定的文件（ASCII）中

**数据文件格式：**
```
Smith # 123 # CS
Jones # 522 # EE
```

**模式文件格式：**
```
R1 # A # INT # B # STR …
R2 # C # STR # A # INT …
```

### 2. Megatron 2000 使用示例

**启动系统：**
```
% MEGATRON2000
  Welcome to MEGATRON 2000!
&
```

**简单查询：**
```sql
& select *
  from R #
    name   id    dept
    SMITH  123   CS
&
```

**连接查询：**
```sql
& select A,B
  from R,S
  where R.A = S.A and S.C > 100 #
    A    B
    123  CAR
    522  CAT
&
```

### 3. Megatron 2000 如何执行查询？

**单表查询 `select * from R where condition`：**
1. 读数据字典获取 R 的属性
2. 读 R 对应的文件，对于每一行数据：
   - 检查条件
   - 如果条件满足，则输出

**连接查询 `select A,B from R,S where condition`：**
1. 读数据字典获取 R 和 S 的属性
2. 读 R 文件，对于每一行数据：
   - 读 S 文件，对于每一行数据：
     - 生成连接元组
     - 检查条件
     - 若条件满足，则输出

### 4. Megatron 2000 存在的问题

#### 问题 1：元组平铺在磁盘上
- 将 'EE' 改为 'ECON'，需要重写整个文件
- ASCII 存储过于昂贵
- 删除操作同样代价很高

#### 问题 2：低级的查询处理
```sql
select *
from Student S, SC
where S.sno = SC.sno and SC.credit > 3
```
- 先做连接比先做选择效率要低
- 未考虑更高效的连接算法

#### 问题 3：没有缓冲区管理
- 数据直接从磁盘存取，磁盘 I/O 的代价昂贵
- 需要 Buffer 来加速数据存取效率

**缓冲区工作原理：**
```
User 1: Select * From R Where R.A = 1
         ↓ (1)
    [Buffer/page] ← (2) I/O ← [Disk]
         ↓ (3)
User 2: Select * From R Where R.A = 1 → (4)(5) 直接从 Buffer 读取
```

#### 问题 4：没有并发控制
多用户同时存取数据时数据一致性得不到保证。

**示例：** 账户 A 初始余额 600
- User T1：存 100（Read(A), A=A+100, Write(A)）
- User T2：取 100（Read(A), A=A-100, Write(A)）
- 执行顺序：R1(A) R2(A) W1(A) W2(A)
- 结果：A=500（应为 600，丢失了 T1 的更新）

#### 问题 5：没有索引，数据查询效率低
- 不能快速地根据给定键值查询元组
- 总是要读入整个关系

**性能估算（page size = 8 KB, page I/O 10ms）：**

| 数据大小 | 页数 | I/O 时间 |
| :--- | :--- | :--- |
| 1 MB | 128 pages | 1.28 s |
| 128 MB | 16384 pages | 163.8 s |
| 1 GB | 131072 pages | 1310.7 s ≈ 21.8 min |

#### 问题 6：没有可靠性
- 发生数据库系统故障时没有恢复机制
- 易出现数据不一致的情形

#### 问题 7：其他问题
- 没有应用程序编程接口（API）
- 糟糕的数据字典组织

**结论：** Megatron 2000 完全不能满足实际应用的要求！

---

## 三、数据库设计问题

### 核心问题
- 如何把现实世界数据表达到数据库系统中？
- 针对一个具体应用，应该如何构造一个适合的数据库模式？

### 数据库模式设计不规范带来的问题

**示例关系模式：** R(Tname, Addr, C#, Cname)
- 一个教师只有一个地址（户口所在地）
- 一个教师可教多门课程
- 一门课程只有一个任课教师
- 主码是（C#）

| Tname | Addr | C# | Cname |
| :--- | :--- | :--- | :--- |
| T1 | A1 | C1 | N1 |
| T1 | A1 | C2 | N2 |
| T1 | A1 | C3 | N3 |
| T2 | A2 | C4 | N4 |
| T2 | A2 | C5 | N5 |
| T3 | A3 | C6 | N6 |

#### 问题 1：数据冗余
教师 T1 教了三门课程，他的地址被重复存储了 2 次。

#### 问题 2：更新异常
如果 T1 的地址变了，则需要改变 3 个元组的地址；若有一个未更改，就会出现数据不一致。但 DBMS 无法获知这种不一致。

#### 问题 3：插入异常
如果要增加一名教师，但他还未带课，则 C# 和 Cname 为空，但由于 C# 是主码，为空违反了实体完整性，所以这名教师将无法插入到数据库中。

#### 问题 4：删除异常
如果教师 T3 现在不带课了，则需将 T3 的元组删去，但同时也把他的姓名和地址信息以及 C6 课程信息删掉了。

### 解决方法：模式分解

**方法 1：**
- R1(Tname, Addr)
- R2(C#, Cname)
- **问题：** 授课信息丢失了

**方法 2：**
- R1(Tname, Addr, C#)
- R2(C#, Cname)
- **问题：** R1 中问题依然存在

**方法 3：**
- R1(Tname, Addr)
- R2(Tname, C#, Cname)
- **评价：** 基本解决问题，但又带来 join 查询代价，可能会导致数据库性能不能满足需求

**核心问题：** 到底什么样的数据库模式才合理？怎么分解才能满足要求？标准是什么？如何实现？—— 这是数据库设计要解决的主要问题。

---

## 四、数据库存取问题

### 数据库存取的三个方面
- 数据库的存取：增、删、改、查
- 数据库模式的存取
- 数据库访问控制信息的存取

### 用户与数据库的唯一接口——数据库语言

DBMS 支持用户通过数据库语言进行数据存取，有三类数据库语言：

| 语言类型 | 全称 | 作用 |
| :--- | :--- | :--- |
| DDL | Data Definition Language（数据定义语言） | 存取数据库模式 |
| DML | Data Manipulation Language（数据操纵语言） | 存取数据库数据 |
| DCL | Data Control Language（数据库控制语言） | 存取访问控制信息 |

### SQL 的基本组成

```
SQL
├── DDL
│   ├── Create Table / Alter Table / Drop Table：定义基本表
│   ├── Create View / Drop View：视图操作
│   └── Create Index / Drop Index：索引操作
│
├── DML（数据记录操作）
│   ├── Insert
│   ├── Delete
│   ├── Select
│   └── Update
│
└── DCL（访问控制）
    ├── Grant
    └── Revoke
```

---

## 五、数据库技术的发展

### 发展历程

| 年份 | 事件 |
| :--- | :--- |
| 1961 | GE 的 C.W. Bachman 设计了历史上第一个 DBMS——网状数据库系统 IDS (Integrated DataStore) **[1973 图灵奖]** |
| 1968 | IBM 设计了层次数据库系统 IMS |
| 1969 | CODASYL 的 DBTG 发表了网状数据模型报告，奠定了网状数据库技术 |
| 1970 | IBM 的 E.F. Codd 提出了关系数据模型，奠定了关系数据库理论基础 **[1981 图灵奖]** |
| 1974 | IBM 的 Boyce 和 Chamberlin 设计了 SQL 语言 |
| 1973-1976 | E.F. Codd 设计了 System R，M. Stonebraker 设计了 Ingres |
| 1976 | IBM 的 Jim Gray 提出了一致性、锁粒度等设计，奠定了事务处理基础 **[1998 图灵奖]** |
| 1977 | Larry Ellison 创建了 Oracle 公司，1979 年发布 Oracle 2.0，1986 年 Oracle 上市 |
| 1983 | IBM 发布 DB2 |
| 1985 | 面向对象数据库技术提出 |
| 1987 | Sybase 1.0 发布 |
| 1990 | M. Stonebraker 发表"第三代数据库系统宣言"，提出对象关系数据模型 **[2014 图灵奖]** |
| 1987-1994 | Sybase 和 Microsoft 合作，发布 Sybase SQL Server 4.2。破裂后 Sybase 继续发布 Sybase ASE 11.0 |
| 1996 | Microsoft 发布 Microsoft SQL Server 6.5；开源的 MySQL 正式发布 |
| 1998 | 提出了半结构化数据模型（XML1.0） |
| 2005 | M. Stonebraker 等开发完成 C-Store，Column-based DBMS |
| 2007 | NoSQL（非关系型数据库）在 Web 领域大行其道 |
| 2011 | NewSQL |
| 2021 | Vector Database |

### NoSQL/NewSQL 数据库分类

**OldSQL（事务）：**
- Informix, Netezza, ParAccel, SAP Sybase IQ
- Teradata, EMC, Calpont, IBM InfoSphere
- Aster Data, Greenplum, VectorWise, HP Vertica
- Oracle, IBM DB2, SQL Server, JustOne
- MySQL, Ingres, PostgreSQL

**NoSQL（Web）：**

| 类型 | 代表产品 |
| :--- | :--- |
| 键值数据库 | Redis, BerkeleyDB, RocksDB, LevelDB |
| 文档数据库 | CouchDB, MongoDB, RavenDB, DocumentDB, RethinkDB |
| 列存储数据库 | Cassandra, BigTable, SimpleDB, HBase, MonetDB |
| 图数据库 | InfiniteGraph, Neo4J, OrientDB, GraphDB |

**NewSQL（分析）：**
- Amazon RDS, SQL Azure, Database.com
- FathomDB, Xeround, Akiban, MySQL Cluster
- Clustrix, Drizzle, GenieDB, ScalArc
- Schooner MySQL, CodeFutures, Tokutek, ScaleBase
- NimbusDB, Continuent, VoltDB, Translattice

---

## 六、数据库领域的出版物

### 国际会议

| 级别 | 会议名称 |
| :--- | :--- |
| A 类 | SIGMOD、VLDB、ICDE（DB 三大会议） |
| B 类 | EDBT、ICDT、CIDR、CIKM、DASFAA |
| C 类 | DEXA、APWeb-WAIM、ER、SSTD、SSDBM、MDM、WebDB、ADBIS 等 |
| 国内 | 中国数据库学术会议 NDBC |

### 国际期刊

| 级别 | 期刊名称 |
| :--- | :--- |
| A 类 | VLDB Journal、TKDE、TODS（DB 三大期刊） |
| B 类 | DKE、Information Systems、GeoInformatica 等 |

> 可参考 CCF 计算机国际会议与期刊排名

---

## 本章小结

- 数据库系统的基本概念
- DBMS 实现问题
- 数据库设计问题
- 数据库存取问题
- 数据库技术的发展

**下一章：** 数据存储
