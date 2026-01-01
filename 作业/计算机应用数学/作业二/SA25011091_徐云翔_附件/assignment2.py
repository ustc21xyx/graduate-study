import os
import random
from pathlib import Path

import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from sklearn import datasets
import networkx as nx
from gensim.models import Word2Vec

OUTPUT_DIR = Path("outputs")
OUTPUT_DIR.mkdir(exist_ok=True)

RANDOM_SEED = 42
rng = np.random.default_rng(RANDOM_SEED)
random.seed(RANDOM_SEED)


def pca_2d(X):
    Xc = X - X.mean(axis=0, keepdims=True)
    U, S, Vt = np.linalg.svd(Xc, full_matrices=False)
    return U[:, :2] * S[:2]


def gmm_em(X, n_components=3, max_iter=200, tol=1e-4, reg=1e-6):
    n, d = X.shape
    means = X[rng.choice(n, size=n_components, replace=False)]
    covs = np.array([np.cov(X.T) + reg * np.eye(d) for _ in range(n_components)])
    weights = np.full(n_components, 1.0 / n_components)

    prev_ll = None
    for _ in range(max_iter):
        log_resp = np.zeros((n, n_components))
        for k in range(n_components):
            diff = X - means[k]
            cov = covs[k]
            sign, logdet = np.linalg.slogdet(cov)
            if sign <= 0:
                cov = cov + reg * np.eye(d)
                sign, logdet = np.linalg.slogdet(cov)
            sol = np.linalg.solve(cov, diff.T).T
            quad = np.sum(diff * sol, axis=1)
            log_prob = -0.5 * (d * np.log(2 * np.pi) + logdet + quad)
            log_resp[:, k] = np.log(weights[k] + 1e-12) + log_prob
        max_log = log_resp.max(axis=1, keepdims=True)
        log_resp -= max_log
        resp = np.exp(log_resp)
        log_prob_norm = max_log + np.log(resp.sum(axis=1, keepdims=True))
        resp /= resp.sum(axis=1, keepdims=True)

        Nk = resp.sum(axis=0)
        weights = Nk / n
        means = (resp.T @ X) / Nk[:, None]
        covs = np.zeros((n_components, d, d))
        for k in range(n_components):
            diff = X - means[k]
            covs[k] = (resp[:, k][:, None] * diff).T @ diff / Nk[k]
            covs[k] += reg * np.eye(d)

        ll = log_prob_norm.sum()
        if prev_ll is not None and abs(ll - prev_ll) < tol:
            break
        prev_ll = ll

    labels = resp.argmax(axis=1)
    return means, covs, weights, labels


def task1_gmm_iris():
    iris = datasets.load_iris()
    X = iris.data
    means, covs, weights, labels = gmm_em(X, n_components=3)

    params_path = OUTPUT_DIR / "gmm_iris_params.csv"
    rows = []
    for k in range(3):
        row = {
            "component": k,
            "weight": weights[k],
        }
        for i, name in enumerate(iris.feature_names):
            row[f"mean_{name}"] = means[k, i]
        for i, name in enumerate(iris.feature_names):
            row[f"var_{name}"] = covs[k, i, i]
        rows.append(row)
    pd.DataFrame(rows).to_csv(params_path, index=False)

    X2 = pca_2d(X)
    plt.figure(figsize=(6, 5))
    for k in range(3):
        mask = labels == k
        plt.scatter(X2[mask, 0], X2[mask, 1], s=20, label=f"Component {k}")
    plt.title("GMM on Iris (PCA 2D)")
    plt.xlabel("PC1")
    plt.ylabel("PC2")
    plt.legend()
    fig_path = OUTPUT_DIR / "gmm_iris_pca.png"
    plt.tight_layout()
    plt.savefig(fig_path, dpi=160)
    plt.close()

    return params_path, fig_path


def node2vec_walk(G, start, walk_length, p=1.0, q=1.0):
    walk = [start]
    while len(walk) < walk_length:
        cur = walk[-1]
        neighbors = list(G.neighbors(cur))
        if not neighbors:
            break
        if len(walk) == 1:
            walk.append(random.choice(neighbors))
            continue
        prev = walk[-2]
        weights = []
        for dst in neighbors:
            if dst == prev:
                weights.append(1.0 / p)
            elif G.has_edge(dst, prev):
                weights.append(1.0)
            else:
                weights.append(1.0 / q)
        weights = np.array(weights, dtype=float)
        weights = weights / weights.sum()
        walk.append(rng.choice(neighbors, p=weights))
    return walk


def generate_walks(G, num_walks=10, walk_length=40, p=1.0, q=1.0):
    nodes = list(G.nodes())
    walks = []
    for _ in range(num_walks):
        random.shuffle(nodes)
        for node in nodes:
            walk = node2vec_walk(G, node, walk_length, p=p, q=q)
            walks.append([str(n) for n in walk])
    return walks


def task2_node2vec():
    edges = pd.read_csv("Node2vec_Dataset.csv")
    G = nx.from_pandas_edgelist(edges, "node_1", "node_2")

    walks = generate_walks(G, num_walks=8, walk_length=40, p=1.0, q=1.0)
    model = Word2Vec(
        sentences=walks,
        vector_size=64,
        window=8,
        min_count=1,
        sg=1,
        workers=1,
        seed=RANDOM_SEED,
        epochs=5,
    )

    nodes = sorted(G.nodes())
    embeddings = np.vstack([model.wv[str(n)] for n in nodes])
    emb_df = pd.DataFrame(embeddings, columns=[f"dim_{i}" for i in range(embeddings.shape[1])])
    emb_df.insert(0, "node", nodes)
    emb_path = OUTPUT_DIR / "node2vec_embeddings.csv"
    emb_df.to_csv(emb_path, index=False)

    # Betweenness centrality (approximate for speed)
    bc = nx.betweenness_centrality(G, k=200, seed=RANDOM_SEED)

    # Pick 10 random node pairs
    pairs = []
    nodes_list = nodes
    while len(pairs) < 10:
        a, b = rng.choice(nodes_list, size=2, replace=False)
        pairs.append((a, b))

    def cosine(a, b):
        denom = (np.linalg.norm(a) * np.linalg.norm(b))
        if denom == 0:
            return 0.0
        return float(np.dot(a, b) / denom)

    max_bc = max(bc.values()) if bc else 1.0
    rows = []
    for a, b in pairs:
        emb_sim = cosine(model.wv[str(a)], model.wv[str(b)])
        # Similarity based on normalized absolute difference of BC
        bc_sim = 1.0 - abs(bc[a] - bc[b]) / max_bc if max_bc else 0.0
        rows.append({
            "node_a": a,
            "node_b": b,
            "embedding_cosine": emb_sim,
            "betweenness_similarity": bc_sim,
        })

    sim_path = OUTPUT_DIR / "node_pairs_similarity.csv"
    pd.DataFrame(rows).to_csv(sim_path, index=False)

    return emb_path, sim_path


def make_blobs_numpy(n_samples=1200, centers=4, cluster_std=0.6):
    centers_arr = rng.normal(size=(centers, 2)) * 5.0
    samples_per = n_samples // centers
    X = []
    for c in centers_arr:
        X.append(rng.normal(loc=c, scale=cluster_std, size=(samples_per, 2)))
    X = np.vstack(X)
    return X


def dbscan_numpy(X, eps, min_samples):
    n = X.shape[0]
    labels = np.full(n, -1, dtype=int)
    visited = np.zeros(n, dtype=bool)
    cluster_id = 0

    def region_query(i):
        dists = np.linalg.norm(X - X[i], axis=1)
        return np.where(dists <= eps)[0]

    for i in range(n):
        if visited[i]:
            continue
        visited[i] = True
        neighbors = region_query(i)
        if len(neighbors) < min_samples:
            labels[i] = -1
            continue
        labels[i] = cluster_id
        seeds = list(neighbors)
        while seeds:
            j = seeds.pop()
            if not visited[j]:
                visited[j] = True
                neighbors_j = region_query(j)
                if len(neighbors_j) >= min_samples:
                    for nb in neighbors_j:
                        if nb not in seeds:
                            seeds.append(nb)
            if labels[j] == -1:
                labels[j] = cluster_id
        cluster_id += 1

    return labels


def task3_dbscan_blobs():
    X = make_blobs_numpy(n_samples=1200, centers=4, cluster_std=0.6)

    # Plot original
    plt.figure(figsize=(6, 5))
    plt.scatter(X[:, 0], X[:, 1], s=12)
    plt.title("Raw Blobs Data")
    plt.tight_layout()
    raw_path = OUTPUT_DIR / "blobs_raw.png"
    plt.savefig(raw_path, dpi=160)
    plt.close()

    params = [(0.3, 5), (0.5, 5), (0.7, 8)]
    cluster_paths = []
    for eps, min_samples in params:
        labels = dbscan_numpy(X, eps=eps, min_samples=min_samples)
        plt.figure(figsize=(6, 5))
        unique_labels = sorted(set(labels))
        for lab in unique_labels:
            mask = labels == lab
            if lab == -1:
                plt.scatter(X[mask, 0], X[mask, 1], s=12, c="k", label="noise")
            else:
                plt.scatter(X[mask, 0], X[mask, 1], s=12, label=f"cluster {lab}")
        plt.title(f"DBSCAN eps={eps}, min_samples={min_samples}")
        plt.legend(loc="best", fontsize=8)
        plt.tight_layout()
        out_path = OUTPUT_DIR / f"dbscan_eps{eps}_min{min_samples}.png"
        plt.savefig(out_path, dpi=160)
        plt.close()
        cluster_paths.append(out_path)

    return raw_path, cluster_paths


def main():
    params_path, gmm_fig = task1_gmm_iris()
    emb_path, sim_path = task2_node2vec()
    raw_path, cluster_paths = task3_dbscan_blobs()

    print("Generated:")
    print(params_path)
    print(gmm_fig)
    print(emb_path)
    print(sim_path)
    print(raw_path)
    for p in cluster_paths:
        print(p)


if __name__ == "__main__":
    main()
