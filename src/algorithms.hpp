#pragma once

#include "graph.hpp"

#include <random>
#include <vector>

// Resultado de uma execução completa, formada por várias construções.
struct RunResult {
    Solution best;
    double mean_inner_leaves = 0.0;
    double best_alpha = 0.0;
};

// Faz pelo menos 30 construções com o mesmo alpha e preserva a melhor árvore.
RunResult run_random(const Graph& g, double alpha, int iterations,
                     std::mt19937_64& rng);

// Faz pelo menos 300 construções; atualiza a escolha de alpha por blocos.
RunResult run_reactive(const Graph& g, const std::vector<double>& alphas,
                       int iterations, int block, std::mt19937_64& rng);
