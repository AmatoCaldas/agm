#include "algorithms.hpp"
#include "graph.hpp"
#include "verify.hpp"
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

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

static std::vector<double> parse_alphas_arg(const std::string &raw, const std::string &flag)
{
    if (raw.empty() || raw.back() == ',')
    {
        throw std::runtime_error("Valor invalido para " + flag + ": " + raw);
    }
    std::vector<double> result;
    std::stringstream ss(raw);
    std::string item;
    while (std::getline(ss, item, ','))
    {
        if (item.empty())
        {
            throw std::runtime_error("Valor invalido para " + flag + ": " + raw);
        }
        std::size_t pos = 0;
        double value = std::stod(item, &pos);
        ensure_full_match(pos, item, flag);
        if (!std::isfinite(value) || value < 0.0 || value > 1.0)
        {
            throw std::runtime_error(flag + " invalido (esperado valores em [0, 1])");
        }
        for (double existing : result)
        {
            if (existing == value)
            {
                throw std::runtime_error(flag + " contem valores repetidos");
            }
        }
        result.push_back(value);
    }
    if (result.empty())
    {
        throw std::runtime_error(flag + " nao pode ser vazio");
    }
    return result;
}

static std::string format_alphas(const std::vector<double> &alphas, char sep)
{
    std::ostringstream oss;
    for (std::size_t i = 0; i < alphas.size(); ++i)
    {
        if (i > 0)
            oss << sep;
        oss << alphas[i];
    }
    return oss.str();
}

static std::string current_timestamp()
{
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm tm_now{};
#ifdef _WIN32
    localtime_s(&tm_now, &now);
#else
    localtime_r(&now, &tm_now);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_now, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

static void append_csv_row(const std::string &csv_path,
                           const std::string &instance,
                           const std::string &algo,
                           const std::string &alpha_str,
                           int iterations,
                           const std::string &block_str,
                           uint64_t seed,
                           int best_leaves,
                           double mean_inner_leaves,
                           double seconds,
                           bool verified)
{
    bool write_header = false;
    {
        std::ifstream check(csv_path, std::ios::binary | std::ios::ate);
        write_header = (!check.is_open() || check.tellg() == 0);
    }

    std::ofstream out(csv_path, std::ios::app);
    if (!out.is_open())
        throw std::runtime_error("Nao foi possivel abrir o arquivo CSV: " + csv_path);

    if (write_header)
    {
        out << "timestamp,instance,algo,alpha,iterations,block,seed,best_leaves,mean_inner_leaves,seconds,verified\n";
    }

    out << current_timestamp() << ','
        << instance << ','
        << algo << ','
        << alpha_str << ','
        << iterations << ','
        << block_str << ','
        << seed << ','
        << best_leaves << ','
        << std::fixed << std::setprecision(4) << mean_inner_leaves << ','
        << std::fixed << std::setprecision(6) << seconds << ','
        << (verified ? 1 : 0) << '\n';
}

int main(int argc, char *argv[])
{
    std::string input_path;
    std::string algo = "greedy";
    double alpha = 0.0;
    bool has_alpha = false;
    std::vector<double> alphas = {0.2, 0.5, 0.8};
    int iterations = 30;
    bool has_iterations = false;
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
                has_alpha = true;
            }
            else if (arg == "--alphas")
                alphas = parse_alphas_arg(next_arg(i, argc, argv), arg);
            else if (arg == "--iterations")
            {
                iterations = parse_int_arg(next_arg(i, argc, argv), arg);
                has_iterations = true;
            }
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
        if (!has_iterations)
        {
            if (algo == "reactive")
                iterations = 300;
            else if (algo == "random")
                iterations = 30;
            else
                iterations = 1;
        }
        if (input_path.empty())
            throw std::runtime_error("--input eh obrigatorio");
        if (algo != "greedy" && algo != "random" && algo != "reactive")
            throw std::runtime_error("--algo invalido");
        if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0)
            throw std::runtime_error("--alpha invalido (esperado [0, 1])");
        if (iterations <= 0 || block <= 0)
            throw std::runtime_error("--iterations ou --block invalido");
        if (algo == "greedy" && has_alpha && alpha != 0.0)
            throw std::runtime_error("--alpha deve ser 0 para --algo greedy");
        if (algo == "random" && iterations < 30)
            throw std::runtime_error("--iterations deve ser >= 30 para --algo random");
        if (algo == "reactive")
        {
            if (iterations < 300)
                throw std::runtime_error("--iterations deve ser >= 300 para --algo reactive");
            if (block < 30 || block > 50)
                throw std::runtime_error("--block deve estar em [30, 50] para --algo reactive");
            if (alphas.empty() || alphas.size() > static_cast<std::size_t>(block))
                throw std::runtime_error("--alphas invalido para --algo reactive");
        }

        uint64_t seed = input_seed.value_or(static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
        std::mt19937_64 rng(seed);
        std::cout << "seed=" << seed << '\n';
        Graph g = load_graph(input_path);
        std::size_t deg_sum = 0;
        for (int u = 0; u < g.n; u++)
            deg_sum += g.adj[u].size();
        int m = static_cast<int>(deg_sum / 2);

        RunResult result;
        auto start_time = std::chrono::steady_clock::now();
        if (algo == "greedy")
        {
            result.best = construct(g, 0.0, rng);
            result.mean_inner_leaves = static_cast<double>(result.best.leaves);
            result.best_alpha = 0.0;
        }
        else if (algo == "random")
        {
            result = run_random(g, alpha, iterations, rng);
        }
        else
        {
            result = run_reactive(g, alphas, iterations, block, rng);
        }
        auto end_time = std::chrono::steady_clock::now();
        double seconds = std::chrono::duration<double>(end_time - start_time).count();

        std::string verify_error;
        bool verified = verify(g, result.best, verify_error);

        std::string alpha_stdout;
        std::string alpha_csv;
        std::string block_csv;
        if (algo == "reactive")
        {
            alpha_stdout = format_alphas(alphas, ',');
            alpha_csv = format_alphas(alphas, ';');
            block_csv = std::to_string(block);
        }
        else
        {
            std::ostringstream oss;
            oss << alpha;
            alpha_stdout = oss.str();
            alpha_csv = oss.str();
        }

        std::cout << "instancia=" << input_path
                  << " n=" << g.n
                  << " m=" << m
                  << " algo=" << algo;
        if (algo == "reactive")
            std::cout << " alphas=" << alpha_stdout;
        else
            std::cout << " alpha=" << alpha_stdout;
        std::cout << " iterations=" << iterations
                  << " block=" << (algo == "reactive" ? block_csv : "-")
                  << " seed=" << seed
                  << " best_leaves=" << result.best.leaves
                  << " mean_inner_leaves=" << std::fixed << std::setprecision(4) << result.mean_inner_leaves;
        if (algo == "reactive")
            std::cout << " best_alpha=" << std::defaultfloat << result.best_alpha;
        std::cout << " seconds=" << std::fixed << std::setprecision(6) << seconds
                  << " verified=" << (verified ? "aprovado" : "rejeitado");
        if (!verified && !verify_error.empty())
            std::cout << " (" << verify_error << ")";
        std::cout << '\n';

        std::cout << "Arestas da melhor arvore (" << result.best.edges.size() << "):\n";
        for (const auto &edge : result.best.edges)
        {
            std::cout << (edge.first + 1) << " " << (edge.second + 1) << '\n';
        }

        if (!csv_path.empty())
        {
            append_csv_row(csv_path,
                           input_path,
                           algo,
                           alpha_csv,
                           iterations,
                           block_csv,
                           seed,
                           result.best.leaves,
                           result.mean_inner_leaves,
                           seconds,
                           verified);
        }

        if (!verified)
        {
            std::cerr << "Erro: solucao rejeitada pelo verificador: " << verify_error << '\n';
            return 1;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
