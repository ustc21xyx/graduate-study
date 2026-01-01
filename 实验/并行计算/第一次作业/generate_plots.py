"""
生成Problem 1所需的性能分析图表
包含：
1. 性能曲线图 (performance_curves.png)
2. 最大节点数分析图 (max_nodes_analysis.png)
"""

import matplotlib.pyplot as plt
import numpy as np

# 配置中文字体
plt.rcParams['font.sans-serif'] = ['Arial Unicode MS', 'PingFang SC', 'STHeiti', 'SimHei']
plt.rcParams['axes.unicode_minus'] = False

# ============================================================================
# 图1: 性能曲线图
# ============================================================================

# 数据
P_values = [1, 4, 16, 64, 256, 1024]
S_actual = [1.0, 3.977, 15.659, 59.115, 194.063, 455.329]
S_ideal = P_values
E_actual = [s/p for s, p in zip(S_actual, P_values)]

# 创建图表
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 5))

# 子图1: 加速比曲线
ax1.plot(P_values, S_actual, 'o-', linewidth=2, markersize=8,
         label='实际加速比 $S_{actual}(P)$', color='#2E86AB')
ax1.plot(P_values, S_ideal, '--', linewidth=2,
         label='理想加速比（线性）', color='#A23B72')
ax1.set_xlabel('节点数 P', fontsize=12)
ax1.set_ylabel('加速比 S(P)', fontsize=12)
ax1.set_title('强扩展性：实际加速比 vs 理想加速比', fontsize=14, fontweight='bold')
ax1.set_xscale('log', base=4)
ax1.set_yscale('log')
ax1.grid(True, alpha=0.3, linestyle='--')
ax1.legend(fontsize=10)
ax1.set_xticks(P_values)
ax1.set_xticklabels([str(p) for p in P_values])

for p, s in zip(P_values[1:], S_actual[1:]):
    ax1.annotate(f'{s:.1f}', xy=(p, s), xytext=(5, 5),
                textcoords='offset points', fontsize=9)

# 子图2: 并行效率曲线
ax2.plot(P_values, [e*100 for e in E_actual], 'o-', linewidth=2, markersize=8,
         label='实际并行效率 $E(P)$', color='#F18F01')
ax2.axhline(y=60, color='red', linestyle='--', linewidth=1.5, label='60%效率阈值')
ax2.axhline(y=100, color='gray', linestyle=':', linewidth=1, alpha=0.5, label='理想效率')
ax2.set_xlabel('节点数 P', fontsize=12)
ax2.set_ylabel('并行效率 E(P) (%)', fontsize=12)
ax2.set_title('并行效率随节点数的变化', fontsize=14, fontweight='bold')
ax2.set_xscale('log', base=4)
ax2.grid(True, alpha=0.3, linestyle='--')
ax2.legend(fontsize=10)
ax2.set_xticks(P_values)
ax2.set_xticklabels([str(p) for p in P_values])
ax2.set_ylim([0, 110])

for p, e in zip(P_values[1:], E_actual[1:]):
    ax2.annotate(f'{e*100:.1f}%', xy=(p, e*100), xytext=(5, -15),
                textcoords='offset points', fontsize=9)

plt.tight_layout()
plt.savefig('performance_curves.png', dpi=300, bbox_inches='tight')
print("✓ 性能曲线图已保存: performance_curves.png")
plt.close()

# ============================================================================
# 图2: 最大节点数分析图
# ============================================================================

# 参数
T_1 = 419.9304
T_serial = 0.5
T_parallel = 419.4304
T_comm_coef = 0.4096

# 二次不等式系数
constant = T_1 - 0.6 * T_parallel
a = 0.6 * T_serial
b = 0.6 * T_comm_coef
c = -constant

# 求解
delta = b**2 - 4*a*c
x2 = (-b + np.sqrt(delta)) / (2*a)
P_max = int(x2**2)

# 定义函数
def T_P(P):
    return T_serial + T_parallel/P + T_comm_coef/np.sqrt(P)

def E_P(P):
    return T_1 / (P * T_P(P))

# 创建图表
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 5))

# 子图1：二次函数
x_range = np.linspace(0, 35, 1000)
y_range = a * x_range**2 + b * x_range + c

ax1.plot(x_range, y_range, linewidth=2.5, color='#2E86AB',
         label=f'{a}x² + {b}x + {c:.2f}')
ax1.axhline(y=0, color='red', linestyle='--', linewidth=1.5, label='y = 0')
ax1.axvline(x=x2, color='green', linestyle=':', linewidth=2, alpha=0.7,
           label=f'x = {x2:.2f}')
ax1.fill_between(x_range, y_range, 0, where=(y_range <= 0) & (x_range >= 0),
                alpha=0.3, color='green', label='解区域')
ax1.plot(x2, 0, 'ro', markersize=10)
ax1.annotate(f'x = {x2:.2f}\n(√P_max)', xy=(x2, 0), xytext=(x2+3, -20),
            fontsize=10, bbox=dict(boxstyle='round,pad=0.5', facecolor='yellow', alpha=0.7),
            arrowprops=dict(arrowstyle='->', color='black', lw=1.5))
ax1.set_xlabel('x = √P', fontsize=12)
ax1.set_ylabel(f'{a}x² + {b}x + {c:.2f}', fontsize=12)
ax1.set_title('二次不等式: ax² + bx + c ≤ 0', fontsize=13, fontweight='bold')
ax1.grid(True, alpha=0.3, linestyle='--')
ax1.legend(fontsize=9)
ax1.set_xlim([0, 35])
ax1.set_ylim([-50, 100])

# 子图2：效率曲线
P_range = np.arange(1, 800, 1)
E_range = [E_P(p)*100 for p in P_range]

ax2.plot(P_range, E_range, linewidth=2.5, color='#F18F01', label='E(P)')
ax2.axhline(y=60, color='red', linestyle='--', linewidth=2, label='60%阈值')
ax2.axvline(x=P_max, color='green', linestyle=':', linewidth=2, alpha=0.7,
           label=f'P_max = {P_max}')
ax2.plot(P_max, E_P(P_max)*100, 'ro', markersize=10)
ax2.annotate(f'P_max = {P_max}\nE = {E_P(P_max)*100:.2f}%',
            xy=(P_max, E_P(P_max)*100), xytext=(P_max+100, E_P(P_max)*100-5),
            fontsize=10, bbox=dict(boxstyle='round,pad=0.5', facecolor='yellow', alpha=0.7),
            arrowprops=dict(arrowstyle='->', color='black', lw=1.5))
ax2.fill_between(P_range, 60, E_range, where=(np.array(E_range) >= 60),
                alpha=0.3, color='green', label='有效区域')
ax2.set_xlabel('节点数 P', fontsize=12)
ax2.set_ylabel('并行效率 E(P) (%)', fontsize=12)
ax2.set_title('效率约束: E(P) ≥ 60%', fontsize=13, fontweight='bold')
ax2.grid(True, alpha=0.3, linestyle='--')
ax2.legend(fontsize=9)
ax2.set_xlim([0, 800])
ax2.set_ylim([0, 105])

plt.tight_layout()
plt.savefig('max_nodes_analysis.png', dpi=300, bbox_inches='tight')
print("✓ 最大节点数分析图已保存: max_nodes_analysis.png")
plt.close()

print(f"\n满足 E(P) ≥ 60% 的最大节点数: P_max = {P_max}")
print("\n图表生成完成！")
