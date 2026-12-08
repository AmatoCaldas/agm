#include "verify.hpp"

#include <algorithm>
#include <numeric>
#include <set>
#include <sstream>

namespace {

// Union-Find com compressao de caminho e uniao por tamanho.
class DSU {
public:
    explicit DSU(int n) : parent_(n), size_(n, 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }
    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];
            x = parent_[x];
        }
        return x;
    }
    // false se a e b ja estavam na mesma componente (a aresta fecharia ciclo).
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }
    int components() const { return components_; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int components_;
};

// Rotulo do arquivo (1-indexado) para mensagens.
int label(int v) { return v + 1; }

std::string edge_str(int u, int v) {
    std::ostringstream os;
    os << "(" << label(u) << "," << label(v) << ")";
    return os.str();
}

bool fail(std::string& error, const std::string& code, const std::string& msg) {
    error = "[" + code + "] " + msg;
    return false;
}

// Consulta direta a lista de adjacencia original; nao usa Graph::has_edge.
bool in_original_graph(const Graph& g, int u, int v) {
    const auto& nb = g.adj[u];
    return std::find(nb.begin(), nb.end(), v) != nb.end();
}

// Etapa 2: cada aresta isolada e valida e nao se repete. Preenche os graus.
bool check_edges(const Graph& g, const Solution& s, std::vector<int>& degree,
                 std::string& error) {
    std::set<std::pair<int, int>> seen;
    for (std::size_t i = 0; i < s.edges.size(); ++i) {
        const int u = s.edges[i].first;
        const int v = s.edges[i].second;
        const std::string where = "aresta #" + std::to_string(i + 1) + " ";
        if (u < 0 || u >= g.n || v < 0 || v >= g.n) {
            return fail(error, "INDICE_INVALIDO",
                        where + "tem extremo fora de 1.." + std::to_string(g.n) +
                            " (indices internos " + std::to_string(u) + "," +
                            std::to_string(v) + ")");
        }
        if (u == v) return fail(error, "LACO", where + edge_str(u, v) + " e um laco");
        if (!in_original_graph(g, u, v)) {
            return fail(error, "ARESTA_AUSENTE",
                        where + edge_str(u, v) + " nao existe no grafo original");
        }
        const auto key = std::make_pair(std::min(u, v), std::max(u, v));
        if (!seen.insert(key).second) {
            return fail(error, "ARESTA_REPETIDA", where + edge_str(u, v) + " ja apareceu");
        }
        ++degree[u];
        ++degree[v];
    }
    return true;
}

}  // namespace

bool verify(const Graph& g, const Solution& s, std::string& error) {
    error.clear();

    // Etapa 1: entrada coerente.
    if (g.n < 1 || static_cast<int>(g.adj.size()) != g.n) {
        return fail(error, "GRAFO_INVALIDO",
                    "n=" + std::to_string(g.n) + ", adj.size()=" +
                        std::to_string(g.adj.size()));
    }
    if (s.leaves < 0) {
        return fail(error, "FOLHAS_NAO_INFORMADAS",
                    "solution.leaves=" + std::to_string(s.leaves));
    }

    // Etapa 2: arestas individualmente validas.
    std::vector<int> degree(g.n, 0);
    if (!check_edges(g, s, degree, error)) return false;

    // Etapa 3: aciclica. Vem antes da cobertura/contagem porque um ciclo com
    // n-1 arestas sempre deixa algum vertice de fora e seria mal diagnosticado.
    DSU dsu(g.n);
    for (const auto& [u, v] : s.edges) {
        if (!dsu.unite(u, v)) {
            return fail(error, "CICLO", "aresta " + edge_str(u, v) + " fecha um ciclo");
        }
    }

    // Etapa 4: todo vertice aparece (n=1: arvore sem arestas, nada a checar).
    if (g.n >= 2) {
        for (int v = 0; v < g.n; ++v) {
            if (degree[v] == 0) {
                return fail(error, "VERTICE_AUSENTE",
                            "vertice " + std::to_string(label(v)) + " nao esta na arvore");
            }
        }
    }

    // Etapa 5: conexa (floresta que cobre todos, mas em pedacos).
    if (dsu.components() != 1) {
        return fail(error, "DESCONEXA",
                    std::to_string(dsu.components()) + " componentes");
    }

    // Etapa 6: exatamente n-1 arestas. Aciclica + conexa ja implica isso
    // (teorema das arvores); mantido como guarda explicita pedida no contrato.
    const int expected = g.n - 1;
    if (static_cast<int>(s.edges.size()) != expected) {
        return fail(error, "NUM_ARESTAS",
                    std::to_string(s.edges.size()) + " arestas; esperado " +
                        std::to_string(expected));
    }

    // Etapa 7: folhas recalculadas pelo grau NA ARVORE.
    const int leaves = static_cast<int>(
        std::count(degree.begin(), degree.end(), 1));
    if (leaves != s.leaves) {
        return fail(error, "FOLHAS_ERRADAS",
                    "declarado " + std::to_string(s.leaves) + ", recalculado " +
                        std::to_string(leaves));
    }
    return true;
}
