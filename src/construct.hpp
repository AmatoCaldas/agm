#ifndef CONSTRUCT_HPP
#define CONSTRUCT_HPP

#include <random>
#include "graph.hpp"

Solution construct(const Graph& g, double alpha, std::mt19937_64& rng);

#endif