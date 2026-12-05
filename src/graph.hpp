#pragma once
#include <vector>
#include <utility>
#include <string>
#include <random>


struct Graph {
    int n=0;
    std::vector<std::vector<int>> adj;
    bool has_edge(int u, int v) const;
};

struct Solution{
    std::vector<std::pair<int,int>> edges;
    int leaves = -1;
};

Graph load_graph(const std::string& path);

Solution construct(const Graph& g, double alpha, std::mt19937_64& rng);

bool verify(const Graph& g, const Solution& s, std::string& error);
