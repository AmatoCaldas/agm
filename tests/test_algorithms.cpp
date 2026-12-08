#include "../src/algorithms.cpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

enum class StubMode { tie, reactive, zero };
StubMode mode = StubMode::tie;
int calls = 0;
std::vector<double> called_alphas;
std::vector<int> returned_leaves;

void reset(StubMode next_mode)
{
    mode = next_mode;
    calls = 0;
    called_alphas.clear();
    returned_leaves.clear();
}

bool close(double actual, double expected)
{
    return std::abs(actual - expected) < 1e-12;
}

template <class Func>
void expect_invalid(Func run)
{
    calls = 0;
    try {
        run();
        assert(false && "a chamada deveria rejeitar os parametros");
    } catch (const std::invalid_argument&) {
        assert(calls == 0);
    }
}

} // namespace

// Este stub substitui P2 apenas neste executavel de teste.
Solution construct(const Graph&, double alpha, std::mt19937_64&)
{
    const int index = calls++;
    called_alphas.push_back(alpha);
    int leaves = 0;
    if (mode == StubMode::tie)
        leaves = (index == 2 || index == 5) ? 5 : 1;
    else if (mode == StubMode::reactive)
        leaves = alpha == 0.2 ? 10 : 0;
    returned_leaves.push_back(leaves);
    if (mode == StubMode::zero)
        return Solution{{}, 0};
    return Solution{{{index % 20, (index + 1) % 20}}, leaves};
}

int main()
{
    Graph g;
    g.n = 20;
    g.adj.resize(20);

    reset(StubMode::tie);
    std::mt19937_64 random_rng(101);
    const RunResult random = run_random(g, 0.5, 30, random_rng);
    assert(calls == 30);
    assert(random.best.leaves == 5);
    assert(random.best.edges.front().first == 2); // primeiro empate
    assert(close(random.best_alpha, 0.5));
    assert(close(random.mean_inner_leaves, 38.0 / 30.0));
    for (double alpha : called_alphas)
        assert(close(alpha, 0.5));

    // Conta manual independente da amostragem: M=(6,9,12), F=12.
    const auto manual = update_probabilities({6, 9, 12}, {1, 1, 1}, 12);
    assert(close(manual[0], 2.0 / 9.0));
    assert(close(manual[1], 1.0 / 3.0));
    assert(close(manual[2], 4.0 / 9.0));
    assert(close(manual[0] + manual[1] + manual[2], 1.0));

    reset(StubMode::reactive);
    std::mt19937_64 reactive_rng(101);
    ReactiveTrace trace;
    const RunResult reactive =
        run_reactive_impl(g, {0.2, 0.5, 0.8}, 300, 30, reactive_rng, &trace);
    assert(calls == 300);
    assert(close(called_alphas[0], 0.2));
    assert(close(called_alphas[1], 0.5));
    assert(close(called_alphas[2], 0.8));
    assert(reactive.best.leaves == 10);
    assert(close(reactive.best_alpha, 0.2));
    assert(trace.chosen_alphas == called_alphas);
    assert(trace.probabilities_after_blocks.size() == 9);
    for (const auto& block_probabilities : trace.probabilities_after_blocks) {
        assert(close(block_probabilities[0], 1.0));
        assert(close(block_probabilities[1], 0.0));
        assert(close(block_probabilities[2], 0.0));
        assert(close(block_probabilities[0] + block_probabilities[1] +
                     block_probabilities[2], 1.0));
    }

    // O primeiro bloco ainda usa p uniforme; o stub nao consome o RNG.
    std::mt19937_64 expected_rng(101);
    std::discrete_distribution<std::size_t> uniform({1.0, 1.0, 1.0});
    const std::vector<double> alphas{0.2, 0.5, 0.8};
    for (int i = 3; i < 30; ++i)
        assert(close(called_alphas[i], alphas[uniform(expected_rng)]));
    // Apos 30, M dos dois ultimos alphas e zero; p=(1,0,0).
    for (int i = 30; i < 300; ++i)
        assert(close(called_alphas[i], 0.2));

    double leaves_sum = 0.0;
    for (int leaves : returned_leaves)
        leaves_sum += leaves;
    assert(close(reactive.mean_inner_leaves, leaves_sum / 300.0));
    const auto first_trace = called_alphas;
    const auto first_best = reactive.best;

    reset(StubMode::reactive);
    std::mt19937_64 repeated_rng(101);
    const RunResult repeated =
        run_reactive(g, {0.2, 0.5, 0.8}, 300, 30, repeated_rng);
    assert(called_alphas == first_trace);
    assert(repeated.best.edges == first_best.edges);
    assert(repeated.best.leaves == first_best.leaves);

    reset(StubMode::zero);
    std::mt19937_64 zero_rng(101);
    Graph single_vertex;
    single_vertex.n = 1;
    single_vertex.adj.resize(1);
    const RunResult zero =
        run_reactive(single_vertex, {0.2, 0.5, 0.8}, 300, 30, zero_rng);
    assert(calls == 300);
    assert(zero.best.leaves == 0);
    assert(close(zero.mean_inner_leaves, 0.0));

    std::mt19937_64 invalid_rng(101);
    reset(StubMode::tie);
    expect_invalid([&] { run_random(g, -0.1, 30, invalid_rng); });
    expect_invalid([&] {
        run_random(g, std::numeric_limits<double>::quiet_NaN(), 30, invalid_rng);
    });
    expect_invalid([&] { run_random(g, 0.5, 29, invalid_rng); });
    expect_invalid([&] { run_reactive(g, {}, 300, 30, invalid_rng); });
    expect_invalid([&] {
        run_reactive(g, {0.2, 0.2, 0.8}, 300, 30, invalid_rng);
    });
    expect_invalid([&] {
        run_reactive(g, {0.2, 0.5, 0.8}, 299, 30, invalid_rng);
    });
    expect_invalid([&] {
        run_reactive(g, {0.2, 0.5, 0.8}, 300, 29, invalid_rng);
    });
    std::vector<double> too_many_alphas;
    for (int i = 0; i < 31; ++i)
        too_many_alphas.push_back(static_cast<double>(i) / 100.0);
    expect_invalid([&] {
        run_reactive(g, too_many_alphas, 300, 30, invalid_rng);
    });

    std::cout << "OK: contagens, aquecimento, probabilidades, seed, media, "
                 "empate e parametros invalidos\n";
}
