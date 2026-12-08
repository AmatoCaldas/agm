#include "algorithms.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace {

void validate_alpha(double alpha)
{
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0)
        throw std::invalid_argument("alpha deve ser finito e estar em [0, 1]");
}

void record_solution(RunResult& result, const Solution& current,
                     double alpha, std::int64_t& total_leaves)
{
    if (current.leaves < 0)
        throw std::runtime_error("construct retornou folhas invalidas");
    total_leaves += current.leaves;
    if (result.best.leaves < current.leaves) {
        result.best = current;
        result.best_alpha = alpha;
    }
}

std::vector<double> update_probabilities(
    const std::vector<std::int64_t>& sums,
    const std::vector<int>& counts, int best_leaves)
{
    const std::size_t size = sums.size();
    std::vector<double> probabilities(size, 1.0 / static_cast<double>(size));
    if (best_leaves == 0)
        return probabilities;

    double weight_sum = 0.0;
    for (std::size_t i = 0; i < size; ++i) {
        const double mean = static_cast<double>(sums[i]) / counts[i];
        probabilities[i] = mean / best_leaves; // delta = 1, maximizacao
        weight_sum += probabilities[i];
    }
    if (!std::isfinite(weight_sum) || weight_sum <= 0.0)
        throw std::runtime_error("pesos reativos invalidos");
    for (double& probability : probabilities)
        probability /= weight_sum;
    return probabilities;
}

} // namespace

RunResult run_random(const Graph& g, double alpha, int iterations,
                     std::mt19937_64& rng)
{
    validate_alpha(alpha);
    if (g.n < 1)
        throw std::invalid_argument("grafo deve ter pelo menos um vertice");
    if (iterations < 30)
        throw std::invalid_argument("randomizado exige ao menos 30 construcoes");

    RunResult result;
    std::int64_t total_leaves = 0;
    for (int i = 0; i < iterations; ++i)
        record_solution(result, construct(g, alpha, rng), alpha, total_leaves);
    result.mean_inner_leaves =
        static_cast<double>(total_leaves) / iterations;
    return result;
}

namespace {

// Observacao opcional usada somente pelo teste do P3, sem alterar a API publica.
struct ReactiveTrace {
    std::vector<double> chosen_alphas;
    std::vector<std::vector<double>> probabilities_after_blocks;
};

RunResult run_reactive_impl(const Graph& g, const std::vector<double>& alphas,
                            int iterations, int block, std::mt19937_64& rng,
                            ReactiveTrace* trace)
{
    if (g.n < 1)
        throw std::invalid_argument("grafo deve ter pelo menos um vertice");
    if (alphas.empty())
        throw std::invalid_argument("conjunto de alphas vazio");
    for (std::size_t i = 0; i < alphas.size(); ++i) {
        validate_alpha(alphas[i]);
        for (std::size_t j = 0; j < i; ++j) {
            if (alphas[i] == alphas[j])
                throw std::invalid_argument("alphas repetidos");
        }
    }
    if (iterations < 300 || static_cast<std::size_t>(iterations) < alphas.size())
        throw std::invalid_argument("reativo exige ao menos 300 construcoes");
    if (block < 30 || block > 50)
        throw std::invalid_argument("bloco reativo deve estar em [30, 50]");
    if (alphas.size() > static_cast<std::size_t>(block))
        throw std::invalid_argument("conjunto de alphas maior que o bloco");

    RunResult result;
    std::int64_t total_leaves = 0;
    std::vector<std::int64_t> sums(alphas.size(), 0);
    std::vector<int> counts(alphas.size(), 0);
    std::vector<double> probabilities(
        alphas.size(), 1.0 / static_cast<double>(alphas.size()));

    for (int i = 0; i < iterations; ++i) {
        std::size_t index;
        if (static_cast<std::size_t>(i) < alphas.size()) {
            // Uma construcao de aquecimento por alpha, incluida em iterations.
            index = static_cast<std::size_t>(i);
        } else {
            std::discrete_distribution<std::size_t> draw(
                probabilities.begin(), probabilities.end());
            index = draw(rng);
        }
        if (trace)
            trace->chosen_alphas.push_back(alphas[index]);

        const Solution current = construct(g, alphas[index], rng);
        record_solution(result, current, alphas[index], total_leaves);
        sums[index] += current.leaves;
        ++counts[index];

        const int completed = i + 1;
        if (completed % block == 0 && completed < iterations) {
            probabilities = update_probabilities(
                sums, counts, result.best.leaves);
            if (trace)
                trace->probabilities_after_blocks.push_back(probabilities);
        }
    }

    result.mean_inner_leaves =
        static_cast<double>(total_leaves) / iterations;
    return result;
}

} // namespace

RunResult run_reactive(const Graph& g, const std::vector<double>& alphas,
                       int iterations, int block, std::mt19937_64& rng)
{
    return run_reactive_impl(g, alphas, iterations, block, rng, nullptr);
}
