#include "construct.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

struct Candidate {
    int vertex;
    int score;
};

}

Solution construct(const Graph& g, double alpha, std::mt19937_64& rng) {
    if (g.n <= 0) {
        throw std::invalid_argument("Invalid graph: n must be positive.");
    }
    if (std::isnan(alpha) || alpha < 0.0 || alpha > 1.0) {
        throw std::invalid_argument("Invalid alpha: must be in [0, 1].");
    }

    Solution sol;
    sol.edges.clear();
    sol.leaves = 0;

    if (g.n == 1) {
        return sol;
    }

    int root = 0;
    int best_deg = static_cast<int>(g.adj[0].size());
    for (int v = 1; v < g.n; ++v) {
        int deg = static_cast<int>(g.adj[v].size());
        if (deg > best_deg) {
            best_deg = deg;
            root = v;
        }
    }

    std::vector<bool> in_tree(g.n, false);
    std::vector<int> tree_deg(g.n, 0);

    in_tree[root] = true;
    int visited_count = 1;
    sol.edges.reserve(static_cast<std::size_t>(g.n - 1));

    std::vector<std::vector<int>> sorted_adj(g.n);
    for (int u = 0; u < g.n; ++u) {
        sorted_adj[u] = g.adj[u];
        std::sort(sorted_adj[u].begin(), sorted_adj[u].end());
    }

    while (visited_count < g.n) {
        std::vector<Candidate> lc;

        for (int v = 0; v < g.n; ++v) {
            if (!in_tree[v]) continue;

            int new_neighbors = 0;
            for (int u : sorted_adj[v]) {
                if (!in_tree[u]) {
                    ++new_neighbors;
                }
            }

            if (new_neighbors > 0) {
                int score = new_neighbors - (tree_deg[v] == 1 ? 1 : 0);
                lc.push_back({v, score});
            }
        }

        if (lc.empty()) {
            throw std::runtime_error("Disconnected input graph: cannot form spanning tree.");
        }

        std::sort(lc.begin(), lc.end(), [](const Candidate& a, const Candidate& b) {
            if (a.score != b.score) return a.score > b.score;
            return a.vertex < b.vertex;
        });

        int k = 1;
        if (alpha > 0.0) {
            k = std::max(1, static_cast<int>(std::ceil(alpha * static_cast<double>(lc.size()))));
            if (k > static_cast<int>(lc.size())) {
                k = static_cast<int>(lc.size());
            }
        }

        int chosen_idx = 0;
        if (k > 1) {
            std::uniform_int_distribution<int> dist(0, k - 1);
            chosen_idx = dist(rng);
        }

        int chosen_v = lc[chosen_idx].vertex;

        for (int u : sorted_adj[chosen_v]) {
            if (!in_tree[u]) {
                in_tree[u] = true;
                ++visited_count;
                sol.edges.emplace_back(chosen_v, u);
                ++tree_deg[chosen_v];
                ++tree_deg[u];
            }
        }
    }

    int leaf_count = 0;
    for (int v = 0; v < g.n; ++v) {
        if (tree_deg[v] == 1) {
            ++leaf_count;
        }
    }
    sol.leaves = leaf_count;

    return sol;
}