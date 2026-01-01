import numpy as np
import pandas as pd
from collections import defaultdict
import matplotlib.pyplot as plt

def load_pagerank_data(filepath):
    """加载PageRank数据集"""
    edges = []
    nodes = set()

    with open(filepath, 'r') as f:
        next(f)  # 跳过表头
        for line in f:
            if line.strip():
                source, target = map(int, line.strip().split(','))
                edges.append((source, target))
                nodes.add(source)
                nodes.add(target)

    return edges, list(nodes)

def compute_pagerank_iterative(edges, nodes, damping_factor=0.85, max_iter=100, tolerance=1e-6):
    """使用迭代方法计算PageRank值，避免构建大矩阵"""
    node_to_idx = {node: idx for idx, node in enumerate(nodes)}
    idx_to_node = {idx: node for node, idx in node_to_idx.items()}
    n = len(nodes)

    # 统计出度和入度链接
    out_links = defaultdict(list)
    in_links = defaultdict(list)

    for source, target in edges:
        out_links[source].append(target)
        in_links[target].append(source)

    # 初始化PageRank值
    pr = np.ones(n) / n

    # 找出悬挂节点
    dangling_nodes = [node for node in nodes if node not in out_links]

    for iteration in range(max_iter):
        pr_new = np.zeros(n)

        # 处理正常链接
        for source, targets in out_links.items():
            source_idx = node_to_idx[source]
            if len(targets) > 0:
                for target in targets:
                    target_idx = node_to_idx[target]
                    pr_new[target_idx] += pr[source_idx] / len(targets)

        # 处理悬挂节点
        if dangling_nodes:
            dangling_sum = sum(pr[node_to_idx[node]] for node in dangling_nodes)
            pr_new += dangling_sum / n

        # 应用阻尼因子
        pr_new = damping_factor * pr_new + (1 - damping_factor) / n

        # 计算变化量
        diff = np.linalg.norm(pr_new - pr, 1)

        pr = pr_new

        if diff < tolerance:
            print(f"PageRank converged after {iteration+1} iterations")
            break

    # 映射回节点ID
    pagerank_scores = {}
    for node in nodes:
        idx = node_to_idx[node]
        pagerank_scores[node] = pr[idx]

    return pagerank_scores

def power_iteration(M, max_iter=1000, tolerance=1e-8):
    """使用幂迭代法计算PageRank值"""
    n = M.shape[0]

    # 初始化PageRank向量
    pr = np.ones(n) / n

    for i in range(max_iter):
        pr_new = M @ pr

        # 计算变化量
        diff = np.linalg.norm(pr_new - pr, 1)

        pr = pr_new

        if diff < tolerance:
            print(f"Power iteration converged after {i+1} iterations")
            break
    else:
        print(f"Power iteration did not converge after {max_iter} iterations")

    # 确保PageRank值总和为1
    pr = pr / np.sum(pr)
    return pr

def compute_pagerank(edges, nodes, damping_factor=0.85):
    """计算PageRank值"""
    print(f"Computing PageRank with damping factor {damping_factor}...")
    return compute_pagerank_iterative(edges, nodes, damping_factor)

def save_results(pagerank_scores, output_filepath):
    """保存PageRank结果到CSV文件"""
    # 按PageRank值排序
    sorted_scores = sorted(pagerank_scores.items(), key=lambda x: x[1], reverse=True)

    # 保存到CSV
    df = pd.DataFrame(sorted_scores, columns=['NodeID', 'PageRank'])
    df.to_csv(output_filepath, index=False)

    return sorted_scores

def visualize_top_nodes(sorted_scores, top_n=20):
    """可视化PageRank值最高的节点"""
    top_nodes = sorted_scores[:top_n]
    nodes = [str(node[0]) for node in top_nodes]
    scores = [node[1] for node in top_nodes]

    plt.figure(figsize=(12, 6))
    plt.bar(range(len(nodes)), scores)
    plt.xlabel('Node ID')
    plt.ylabel('PageRank Score')
    plt.title(f'Top {top_n} Nodes by PageRank Score')
    plt.xticks(range(len(nodes)), nodes, rotation=45)
    plt.tight_layout()
    plt.savefig('pagerank_top_nodes.png', dpi=300, bbox_inches='tight')
    plt.show()

def analyze_damping_factor_effect(edges, nodes, damping_factors=[0.7, 0.85, 0.9]):
    """分析不同阻尼因子对PageRank结果的影响"""
    results = {}

    for beta in damping_factors:
        print(f"\nComputing PageRank with damping factor {beta}...")
        pagerank_scores = compute_pagerank(edges, nodes, beta)
        results[beta] = pagerank_scores

    # 比较不同阻尼因子下Top 10节点的变化
    print("\nTop 10 nodes for different damping factors:")
    print("-" * 80)

    for beta, scores in results.items():
        sorted_scores = sorted(scores.items(), key=lambda x: x[1], reverse=True)
        top_10 = [node for node, _ in sorted_scores[:10]]
        print(f"Beta {beta}: {top_10}")

    return results

def main():
    # 加载数据
    print("Loading PageRank dataset...")
    edges, nodes = load_pagerank_data("PageRank_Dataset .csv")

    print(f"Loaded {len(edges)} edges and {len(nodes)} nodes")

    # 计算PageRank（使用默认阻尼因子0.85）
    pagerank_scores = compute_pagerank(edges, nodes)

    # 保存结果
    sorted_scores = save_results(pagerank_scores, "pagerank_results.csv")

    # 输出统计信息
    print(f"\nTop 20 nodes by PageRank score:")
    print("-" * 50)
    for i, (node, score) in enumerate(sorted_scores[:20], 1):
        print(f"{i:2d}. Node {node:4d}: {score:.6f}")

    # 可视化结果
    visualize_top_nodes(sorted_scores)

    # 分析不同阻尼因子的影响（可选）
    print("\n" + "="*60)
    print("ANALYZING EFFECT OF DIFFERENT DAMPING FACTORS")
    print("="*60)

    damping_results = analyze_damping_factor_effect(edges, nodes)

    print(f"\nPageRank computation completed!")
    print(f"Results saved to: pagerank_results.csv")
    print(f"Visualization saved to: pagerank_top_nodes.png")

if __name__ == "__main__":
    main()