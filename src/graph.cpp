#include "graph.hpp"
#include <cstddef>
#include <fstream>
#include <queue>
#include <sstream>
#include <stdexcept>

bool Graph::has_edge(int u, int v) const
{
    if (u < 0 || u > n - 1 || v < 0 || v > n - 1)
        return false;
    for (std::size_t i = 0; i < adj[u].size(); i++)
    {
        if (adj[u][i] == v)
            return true;
    }
    return false;
}

Graph load_graph(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + path);
    std::string line;
    std::string label, extra;
    int n = 0, m = 0;
    if (!std::getline(file, line))
        throw std::runtime_error("Erro ao ler linha V do arquivo: " + path);
    std::istringstream iss1(line);
    if (!(iss1 >> label >> n) || label != "V:" || n <= 0 || (iss1 >> extra))
        throw std::runtime_error("Cabecalho V invalido no arquivo: " + path);
    if (!std::getline(file, line))
        throw std::runtime_error("Erro ao ler linha E do arquivo: " + path);
    std::istringstream iss2(line);
    if (!(iss2 >> label >> m) || label != "E:" || m < 0 || (iss2 >> extra))
        throw std::runtime_error("Cabecalho E invalido no arquivo: " + path);
    std::string c1, c2, c3;
    if (!std::getline(file, line))
        throw std::runtime_error("Erro ao ler cabecalho das colunas no arquivo: " + path);
    std::istringstream iss3(line);
    if (!(iss3 >> c1 >> c2 >> c3) || c1 != "Edge_Id" || c2 != "Vi" || c3 != "Vj" || (iss3 >> extra))
        throw std::runtime_error("Cabecalho das colunas invalido no arquivo: " + path);

    Graph g;
    g.n = n;
    g.adj.assign(n, {});
    int edges_read = 0;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string edge_id;
        int vi = 0, vj = 0;
        if (!(iss >> edge_id))
            continue;
        if (!(iss >> vi >> vj) || iss >> extra)
            throw std::runtime_error("Linha de aresta malformada no arquivo: " + path);
        if (vi < 1 || vi > n || vj < 1 || vj > n)
            throw std::runtime_error("Vertice fora do intervalo no arquivo: " + path);
        int u = vi - 1;
        int v = vj - 1;
        if (u == v)
            throw std::runtime_error("Laco detectado no arquivo: " + path);
        if (g.has_edge(u, v))
            throw std::runtime_error("Aresta duplicada detectada no arquivo: " + path);
        g.adj[u].push_back(v);
        g.adj[v].push_back(u);
        edges_read++;
    }

    if (edges_read != m)
        throw std::runtime_error("Quantidade de arestas divergente do cabecalho no arquivo: " + path);

    std::vector<bool> visited(g.n, false);
    std::queue<int> bfs_queue;
    int visited_count = 0;
    visited[0] = true;
    bfs_queue.push(0);

    while (!bfs_queue.empty())
    {
        int curr = bfs_queue.front();
        bfs_queue.pop();
        visited_count++;
        for (int nbr : g.adj[curr])
        {
            if (!visited[nbr])
            {
                visited[nbr] = true;
                bfs_queue.push(nbr);
            }
        }
    }
    if (visited_count != g.n)
        throw std::runtime_error("Grafo desconexo no arquivo: " + path);
    return g;
}
