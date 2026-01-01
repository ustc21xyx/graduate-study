#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
生成Problem 2性能测试图表
"""

import matplotlib.pyplot as plt
import numpy as np
import matplotlib
matplotlib.rcParams['font.sans-serif'] = ['Arial Unicode MS', 'SimHei']
matplotlib.rcParams['axes.unicode_minus'] = False

# 测试数据（从测试结果提取）
threads = np.array([1, 2, 4, 8, 16])

# 前缀和数据
prefix_omp_speedup = np.array([0.91, 0.56, 0.69, 0.53, 0.54])
prefix_pthread_speedup = np.array([0.57, 0.54, 0.53, 0.54, 0.54])

# 高斯卷积数据
conv_omp_speedup = np.array([1.02, 1.83, 3.41, 2.76, 3.57])
conv_pthread_speedup = np.array([1.05, 1.90, 2.46, 3.17, 3.58])

# 计算并行效率
prefix_omp_efficiency = prefix_omp_speedup / threads * 100
prefix_pthread_efficiency = prefix_pthread_speedup / threads * 100
conv_omp_efficiency = conv_omp_speedup / threads * 100
conv_pthread_efficiency = conv_pthread_speedup / threads * 100

# 创建图表
fig, axes = plt.subplots(2, 2, figsize=(14, 10))
fig.suptitle('Problem 2: 并行性能测试结果', fontsize=16, fontweight='bold')

# 1. 前缀和加速比
ax1 = axes[0, 0]
ax1.plot(threads, prefix_omp_speedup, 'o-', label='OpenMP', linewidth=2, markersize=8)
ax1.plot(threads, prefix_pthread_speedup, 's-', label='Pthreads', linewidth=2, markersize=8)
ax1.plot(threads, threads, '--', color='gray', alpha=0.5, label='理想线性加速')
ax1.set_xlabel('线程数', fontsize=12)
ax1.set_ylabel('加速比', fontsize=12)
ax1.set_title('(a) 前缀和加速比', fontsize=13, fontweight='bold')
ax1.legend(fontsize=10)
ax1.grid(True, alpha=0.3)
ax1.set_xscale('log', base=2)

# 2. 前缀和并行效率
ax2 = axes[0, 1]
ax2.plot(threads, prefix_omp_efficiency, 'o-', label='OpenMP', linewidth=2, markersize=8)
ax2.plot(threads, prefix_pthread_efficiency, 's-', label='Pthreads', linewidth=2, markersize=8)
ax2.axhline(y=100, color='gray', linestyle='--', alpha=0.5, label='100%效率')
ax2.set_xlabel('线程数', fontsize=12)
ax2.set_ylabel('并行效率 (%)', fontsize=12)
ax2.set_title('(b) 前缀和并行效率', fontsize=13, fontweight='bold')
ax2.legend(fontsize=10)
ax2.grid(True, alpha=0.3)
ax2.set_xscale('log', base=2)

# 3. 高斯卷积加速比
ax3 = axes[1, 0]
ax3.plot(threads, conv_omp_speedup, 'o-', label='OpenMP', linewidth=2, markersize=8)
ax3.plot(threads, conv_pthread_speedup, 's-', label='Pthreads', linewidth=2, markersize=8)
ax3.plot(threads, threads, '--', color='gray', alpha=0.5, label='理想线性加速')
ax3.set_xlabel('线程数', fontsize=12)
ax3.set_ylabel('加速比', fontsize=12)
ax3.set_title('(c) 高斯卷积加速比', fontsize=13, fontweight='bold')
ax3.legend(fontsize=10)
ax3.grid(True, alpha=0.3)
ax3.set_xscale('log', base=2)

# 4. 高斯卷积并行效率
ax4 = axes[1, 1]
ax4.plot(threads, conv_omp_efficiency, 'o-', label='OpenMP', linewidth=2, markersize=8)
ax4.plot(threads, conv_pthread_efficiency, 's-', label='Pthreads', linewidth=2, markersize=8)
ax4.axhline(y=100, color='gray', linestyle='--', alpha=0.5, label='100%效率')
ax4.set_xlabel('线程数', fontsize=12)
ax4.set_ylabel('并行效率 (%)', fontsize=12)
ax4.set_title('(d) 高斯卷积并行效率', fontsize=13, fontweight='bold')
ax4.legend(fontsize=10)
ax4.grid(True, alpha=0.3)
ax4.set_xscale('log', base=2)

plt.tight_layout()
plt.savefig('problem2_performance.png', dpi=300, bbox_inches='tight')
print("图表已保存: problem2_performance.png")

# 创建对比图
fig2, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 5))
fig2.suptitle('Problem 2: OpenMP vs Pthreads 性能对比', fontsize=16, fontweight='bold')

# 加速比对比
ax1.plot(threads, prefix_omp_speedup, 'o-', label='前缀和 (OpenMP)', linewidth=2, markersize=8)
ax1.plot(threads, prefix_pthread_speedup, 's--', label='前缀和 (Pthreads)', linewidth=2, markersize=8)
ax1.plot(threads, conv_omp_speedup, '^-', label='卷积 (OpenMP)', linewidth=2, markersize=8)
ax1.plot(threads, conv_pthread_speedup, 'd--', label='卷积 (Pthreads)', linewidth=2, markersize=8)
ax1.plot(threads, threads, ':', color='black', alpha=0.3, label='理想线性')
ax1.set_xlabel('线程数', fontsize=12)
ax1.set_ylabel('加速比', fontsize=12)
ax1.set_title('(a) 加速比对比', fontsize=13, fontweight='bold')
ax1.legend(fontsize=9)
ax1.grid(True, alpha=0.3)
ax1.set_xscale('log', base=2)

# 并行效率对比
ax2.plot(threads, prefix_omp_efficiency, 'o-', label='前缀和 (OpenMP)', linewidth=2, markersize=8)
ax2.plot(threads, prefix_pthread_efficiency, 's--', label='前缀和 (Pthreads)', linewidth=2, markersize=8)
ax2.plot(threads, conv_omp_efficiency, '^-', label='卷积 (OpenMP)', linewidth=2, markersize=8)
ax2.plot(threads, conv_pthread_efficiency, 'd--', label='卷积 (Pthreads)', linewidth=2, markersize=8)
ax2.axhline(y=100, color='gray', linestyle='--', alpha=0.5)
ax2.set_xlabel('线程数', fontsize=12)
ax2.set_ylabel('并行效率 (%)', fontsize=12)
ax2.set_title('(b) 并行效率对比', fontsize=13, fontweight='bold')
ax2.legend(fontsize=9)
ax2.grid(True, alpha=0.3)
ax2.set_xscale('log', base=2)

plt.tight_layout()
plt.savefig('problem2_comparison.png', dpi=300, bbox_inches='tight')
print("图表已保存: problem2_comparison.png")

# 打印数据摘要
print("\n========== 性能测试数据摘要 ==========")
print("\n前缀和 (n=100,000,000):")
print(f"{'线程数':<8} {'OpenMP加速比':<15} {'Pthreads加速比':<15} {'OpenMP效率':<12} {'Pthreads效率':<12}")
for i in range(len(threads)):
    print(f"{threads[i]:<8} {prefix_omp_speedup[i]:<15.2f} {prefix_pthread_speedup[i]:<15.2f} "
          f"{prefix_omp_efficiency[i]:<12.1f}% {prefix_pthread_efficiency[i]:<12.1f}%")

print("\n高斯卷积 (200x200, k=5):")
print(f"{'线程数':<8} {'OpenMP加速比':<15} {'Pthreads加速比':<15} {'OpenMP效率':<12} {'Pthreads效率':<12}")
for i in range(len(threads)):
    print(f"{threads[i]:<8} {conv_omp_speedup[i]:<15.2f} {conv_pthread_speedup[i]:<15.2f} "
          f"{conv_omp_efficiency[i]:<12.1f}% {conv_pthread_efficiency[i]:<12.1f}%")

print("\n图表生成完成！")
