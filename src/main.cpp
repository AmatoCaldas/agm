#include "graph.hpp"
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>

static std::string next_arg(int &i, int argc, char *argv[])
{
    if (i + 1 >= argc)
    {
        throw std::runtime_error(std::string("Falta valor para ") + argv[i]);
    }
    return argv[++i];
}

static void ensure_full_match(std::size_t pos, const std::string &raw, const std::string &flag)
{
    if (pos != raw.size())
    {
        throw std::runtime_error("Valor invalido para " + flag + ": " + raw);
    }
}

static int parse_int_arg(const std::string &raw, const std::string &flag)
{
    std::size_t pos = 0;
    int value = std::stoi(raw, &pos);
    ensure_full_match(pos, raw, flag);
    return value;
}

int main(int argc, char *argv[])
{
    std::string input_path;
    std::string algo = "greedy";
    double alpha = 0.0;
    int iterations = 30;
    int block = 30;
    std::optional<uint64_t> input_seed;
    std::string csv_path;

    try
    {
        for (int i = 1; i < argc; i++)
        {
            std::string arg = argv[i];
            if (arg == "--input")
                input_path = next_arg(i, argc, argv);
            else if (arg == "--algo")
                algo = next_arg(i, argc, argv);
            else if (arg == "--alpha")
            {
                std::string val = next_arg(i, argc, argv);
                std::size_t pos = 0;
                alpha = std::stod(val, &pos);
                ensure_full_match(pos, val, arg);
            }
            else if (arg == "--iterations")
                iterations = parse_int_arg(next_arg(i, argc, argv), arg);
            else if (arg == "--block")
                block = parse_int_arg(next_arg(i, argc, argv), arg);
            else if (arg == "--seed")
            {
                std::string val = next_arg(i, argc, argv);
                if (val.find('-') != std::string::npos)
                    throw std::runtime_error("--seed invalido (esperado inteiro nao negativo)");
                std::size_t pos = 0;
                input_seed = std::stoull(val, &pos);
                ensure_full_match(pos, val, arg);
            }
            else if (arg == "--csv")
                csv_path = next_arg(i, argc, argv);
            else
                throw std::runtime_error("Parametro desconhecido: " + arg);
        }
        if (input_path.empty())
            throw std::runtime_error("--input eh obrigatorio");
        if (algo != "greedy" && algo != "random" && algo != "reactive")
            throw std::runtime_error("--algo invalido");
        if (!(alpha >= 0.0 && alpha <= 1.0))
            throw std::runtime_error("--alpha invalido (esperado [0, 1])");
        if (iterations <= 0 || block <= 0)
            throw std::runtime_error("--iterations ou --block invalido");

        uint64_t seed = input_seed.value_or(static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
        [[maybe_unused]] std::mt19937_64 rng(seed);
        std::cout << "seed=" << seed << '\n';
        Graph g = load_graph(input_path);
        std::size_t deg_sum = 0;
        for (int u = 0; u < g.n; u++)
            deg_sum += g.adj[u].size();
        int m = static_cast<int>(deg_sum / 2);
        std::cout << "instancia=" << input_path << " n=" << g.n << " m=" << m << " componentes=1 algo=" << algo << " alpha=" << alpha << " iterations=" << iterations << " block=" << block << '\n';
        std::cout << "Primeiras arestas lidas:\n";
        int shown = 0;
        for (int u = 0; u < g.n && shown < 5; u++)
        {
            for (int v : g.adj[u])
            {
                if (u < v)
                {
                    std::cout << (u + 1) << " " << (v + 1) << '\n';
                    shown++;
                }
                if (shown >= 5)
                    break;
            }
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
