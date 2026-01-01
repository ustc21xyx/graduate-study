# UTM 虚拟机安装 Windows 2003 教程 (Mac)

本教程适用于 Apple Silicon (M1/M2/M3/M4) 和 Intel Mac。

---

## 第一步：下载 UTM

### 方式 1：官网下载（免费）
1. 访问 https://mac.getutm.app
2. 点击 "Download" 下载 UTM.dmg
3. 双击安装，拖到 Applications 文件夹

### 方式 2：App Store（付费，支持开发者）
- 搜索 "UTM" 购买安装

---

## 第二步：下载 Windows 2003 镜像

你需要一个 Windows Server 2003 的 ISO 文件。

### 推荐下载源

1. **MSDN I Tell You**
   - 网址：https://msdn.itellyou.cn
   - 选择：Windows Server 2003 → 简体中文 → Enterprise Edition (32位)
   - 复制 ed2k 链接，用迅雷等下载

2. **Internet Archive**
   - 搜索 "Windows Server 2003 ISO"

### 注意事项
- 必须是 **32位 (x86)** 版本
- 不要下成 64位 (x64) 的

---

## 第三步：创建虚拟机

### 3.1 打开 UTM，点击 "+" 创建新虚拟机

### 3.2 选择虚拟化方式

```
┌─────────────────────────────────────┐
│  Virtualize（虚拟化）               │  ← Intel Mac 选这个
├─────────────────────────────────────┤
│  Emulate（模拟）                    │  ← Apple Silicon 选这个
└─────────────────────────────────────┘
```

**Apple Silicon Mac 必须选 Emulate**，因为需要模拟 x86 架构。

### 3.3 选择操作系统

选择 **Windows**

### 3.4 配置启动镜像

- 勾选 "Import UEFI/Legacy image"
- 点击 "Browse" 选择你下载的 Windows 2003 ISO 文件

### 3.5 配置硬件

| 选项 | 推荐值 | 说明 |
|------|--------|------|
| Architecture | x86_64 或 i386 | 模拟 x86 架构 |
| System | Standard PC (Q35) | 默认即可 |
| Memory | 1024 MB | 1GB 足够 |
| CPU Cores | 2 | 2核 |
| Storage | 10 GB | 10GB 足够 |

### 3.6 共享文件夹（可选）

可以设置一个共享文件夹，方便传文件。暂时跳过，后面再设。

### 3.7 完成创建

给虚拟机起个名字，比如 "Windows 2003"，点击 "Save" 保存。

---

## 第四步：安装 Windows 2003

### 4.1 启动虚拟机

点击播放按钮 ▶ 启动虚拟机。

### 4.2 开始安装

1. 出现 "Press any key to boot from CD" 时，**快速按任意键**
2. 等待加载（模拟模式下会比较慢，耐心等待）
3. 进入蓝色安装界面

### 4.3 安装步骤

```
1. 按 Enter 开始安装
2. 按 F8 同意许可协议
3. 选择磁盘分区（选择未分区的空间，按 Enter）
4. 选择 "用 NTFS 文件系统格式化磁盘分区（快）"
5. 等待格式化和文件复制
6. 自动重启
7. 继续完成安装向导（设置区域、用户名、密码等）
```

### 4.4 安装完成

安装完成后，进入 Windows 2003 桌面。

---

## 第五步：传输文件到虚拟机

### 方式 1：虚拟光驱（推荐）

1. 把 `homework.exe`, `homework.pdb` 放到一个文件夹
2. 制作 ISO：
   ```bash
   # 在 Mac 终端执行
   hdiutil makehybrid -iso -joliet -o homework.iso /path/to/文件夹
   ```
3. 在 UTM 中，点击虚拟机右上角的光盘图标
4. 选择 "Change" → 选择 homework.iso
5. 在虚拟机中打开"我的电脑"，光驱里就有文件了

### 方式 2：共享文件夹

1. 关闭虚拟机
2. 编辑虚拟机设置 → Sharing → 添加共享目录
3. 在虚拟机中通过网络邻居访问

### 方式 3：SPICE WebDAV（高级）

UTM 支持 SPICE，但 Windows 2003 可能需要额外驱动，不推荐。

---

## 第六步：安装 WinDbg

### 下载

在虚拟机中（或下载后传入）：
- 搜索下载 "Debugging Tools for Windows" 或 "Windows SDK"
- 选择适合 Windows 2003 的旧版本

### 旧版下载链接

Windows Server 2003 时代的调试工具：
- Debugging Tools for Windows 6.x 版本

或者使用 Windows SDK 7.1 中包含的调试工具。

### 安装

1. 运行安装程序
2. 选择安装 Debugging Tools for Windows
3. 安装完成后，在开始菜单找到 WinDbg

---

## 第七步：开始实验

1. 把 `homework.exe` 和 `homework.pdb` 放到同一个文件夹
2. 打开 WinDbg (x86)
3. File → Open Executable → 选择 homework.exe
4. 按照作业指导进行分析

---

## 常见问题

### Q: 启动虚拟机后黑屏很久？
**A:** 正常现象，模拟 x86 比较慢，可能需要等待 1-5 分钟。

### Q: 安装过程中卡住？
**A:**
- 确保分配了足够内存（至少 512MB）
- 尝试重启虚拟机

### Q: 鼠标无法使用/被捕获？
**A:**
- 按 `Ctrl + Option` 释放鼠标
- 安装 SPICE Guest Tools 可改善（但 Win2003 兼容性一般）

### Q: 速度太慢？
**A:**
- Apple Silicon 模拟 x86 确实慢，这是正常的
- 可以增加 CPU 核心数和内存
- 或者考虑借用 Intel Mac / Windows 电脑

### Q: 找不到 Windows 2003 镜像？
**A:**
- 尝试搜索 "cn_windows_server_2003_enterprise_edition_with_sp2"
- 或者使用 Windows XP 32位 代替（实验结果相同）

---

## 性能优化建议

如果觉得太慢：

| 设置 | 建议值 |
|------|--------|
| CPU Cores | 4（如果你的 Mac 核心数够多）|
| Memory | 2048 MB |
| 关闭不需要的 Mac 应用 | 释放更多资源 |

---

## 备选方案

如果 UTM 实在太慢或有问题：

1. **借同学的 Windows 电脑** - 最简单
2. **学校机房** - 通常有 Windows 系统
3. **云服务器** - 阿里云/腾讯云有 Windows Server 选项
4. **VMware Fusion (Intel Mac)** - 如果是 Intel Mac，用这个更快
