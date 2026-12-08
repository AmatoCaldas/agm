// Testes do verificador (P4). Compila SO com src/verify.cpp: nao depende de
// graph.cpp (P1) nem de construct.cpp (P2). Os grafos sao montados a mao,
// com rotulos 1..n como no arquivo de instancia, convertidos para 0..n-1.
//
// Compilar e rodar (Linux/macOS):
//   g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_verify.cpp src/verify.cpp -o test_verify.out
//   ./test_verify.out
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "verify.hpp"

namespace {

using Edges = std::vector<std::pair<int, int>>;  // rotulos 1..n

Graph make_graph(int n, const Edges& edges) {
    Graph g;
    g.n = n;
    g.adj.assign(n, {});
    for (const auto& [u, v] : edges) {
        g.adj[u - 1].push_back(v - 1);
        g.adj[v - 1].push_back(u - 1);
    }
    return g;
}

Solution make_solution(const Edges& edges, int leaves) {
    Solution s;
    for (const auto& [u, v] : edges) s.edges.emplace_back(u - 1, v - 1);
    s.leaves = leaves;
    return s;
}

int failures = 0;
int total = 0;

// expected_code vazio => espera aprovacao; senao espera rejeicao com esse codigo.
void check(const std::string& name, const Graph& g, const Solution& s,
           const std::string& expected_code) {
    ++total;
    std::string error;
    const bool ok = verify(g, s, error);
    const bool want_ok = expected_code.empty();
    const bool code_matches =
        want_ok || error.rfind("[" + expected_code + "]", 0) == 0;
    const bool pass = (ok == want_ok) && code_matches;
    if (!pass) ++failures;
    std::cout << (pass ? "PASS " : "FAIL ") << name << " -> "
              << (ok ? "aprovado" : error) << '\n';
}

// ---- Grafos pequenos com otimo argumentado a mao -------------------------
//
// G1 caminho P4: 1-2-3-4. E uma arvore, logo a unica arvore geradora e ele
//    mesmo: otimo = 2 folhas (1 e 4).
// G2 estrela K1,4: centro 1, folhas 2..5. Tambem e arvore: otimo = 4 folhas.
//    Para n >= 3 nenhuma arvore tem mais que n-1 folhas (algum vertice precisa
//    ser interno), entao 4 = n-1 e o maximo possivel.
// G3 ciclo com corda: ciclo 1-2-3-4-1 mais a corda 1-3. O vertice 1 e
//    vizinho de todos (2,3,4), entao a estrela centrada em 1 e geradora com
//    3 = n-1 folhas: otimo = 3, pelo mesmo limite de G2.
const Edges G1 = {{1, 2}, {2, 3}, {3, 4}};
const Edges G2 = {{1, 2}, {1, 3}, {1, 4}, {1, 5}};
const Edges G3 = {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 3}};

void valid_cases() {
    check("G1 caminho, otimo 2", make_graph(4, G1), make_solution(G1, 2), "");
    check("G2 estrela, otimo 4", make_graph(5, G2), make_solution(G2, 4), "");
    const Graph g3 = make_graph(4, G3);
    check("G3 estrela em 1, otimo 3", g3,
          make_solution({{1, 2}, {1, 3}, {1, 4}}, 3), "");
    // Valida mas nao otima: o verificador checa viabilidade, nao otimalidade.
    check("G3 caminho 2-1-4-3, 2 folhas", g3,
          make_solution({{1, 2}, {1, 4}, {4, 3}}, 2), "");
    check("G3 orientacao invertida (2,1)", g3,
          make_solution({{2, 1}, {3, 1}, {4, 1}}, 3), "");
    check("n=1 sem arestas, 0 folhas", make_graph(1, {}), make_solution({}, 0), "");
}

void invalid_cases() {
    const Graph g3 = make_graph(4, G3);
    check("aresta ausente (2,4)", g3,
          make_solution({{1, 2}, {1, 3}, {2, 4}}, 2), "ARESTA_AUSENTE");
    check("ciclo 1-2-3", g3,
          make_solution({{1, 2}, {2, 3}, {1, 3}, {3, 4}}, 1), "CICLO");
    check("vertice 4 ausente", g3,
          make_solution({{1, 2}, {2, 3}}, 2), "VERTICE_AUSENTE");
    check("floresta {1-2},{3-4}", g3,
          make_solution({{1, 2}, {3, 4}}, 4), "DESCONEXA");
    check("folhas declaradas erradas", g3,
          make_solution({{1, 2}, {1, 3}, {1, 4}}, 2), "FOLHAS_ERRADAS");
    check("aresta repetida (1,2)/(2,1)", g3,
          make_solution({{1, 2}, {2, 1}, {1, 3}}, 2), "ARESTA_REPETIDA");
    check("laco (1,1)", g3, make_solution({{1, 1}, {1, 2}, {1, 3}}, 2), "LACO");
    check("indice fora (1,5) com n=4", g3,
          make_solution({{1, 2}, {1, 3}, {1, 5}}, 3), "INDICE_INVALIDO");
    check("folhas nao informadas (-1)", g3,
          make_solution({{1, 2}, {1, 3}, {1, 4}}, -1), "FOLHAS_NAO_INFORMADAS");
    check("n=1 declarando 1 folha", make_graph(1, {}), make_solution({}, 1),
          "FOLHAS_ERRADAS");
    Graph empty;
    check("grafo com n=0", empty, make_solution({}, 0), "GRAFO_INVALIDO");
}

}  // namespace

int main() {
    valid_cases();
    invalid_cases();
    std::cout << (total - failures) << "/" << total << " casos OK\n";
    return failures == 0 ? 0 : 1;
}
