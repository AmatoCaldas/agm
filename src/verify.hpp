#pragma once
// Verificador independente de solucoes (P4).
//
// Contrato: a assinatura de verify() esta em graph.hpp (definida por P1) e e
// mantida aqui sem alteracao. Este modulo NAO chama construct() nem qualquer
// funcao dos algoritmos, e tambem nao depende de Graph::has_edge(): consulta
// apenas g.n e g.adj, para que um bug no grafo/algoritmo nao "aprove" a si mesmo.
//
// Convencao: vertices internos 0..n-1 (o arquivo usa 1..n; ver data/README.md).
// As mensagens de erro mostram os rotulos do ARQUIVO (indice + 1).
//
// verify() devolve true se a solucao e uma arvore geradora de g e o numero de
// folhas declarado (s.leaves) e igual ao recalculado. Caso contrario devolve
// false e preenche `error` com um codigo entre colchetes + explicacao.
// Ordem das checagens (a primeira que falhar define o motivo):
//   [GRAFO_INVALIDO]   n < 1 ou adj com tamanho diferente de n
//   [FOLHAS_NAO_INFORMADAS] s.leaves < 0 (valor padrao -1 nao foi preenchido)
//   [INDICE_INVALIDO]  extremo fora de 0..n-1
//   [LACO]             aresta (v,v)
//   [ARESTA_AUSENTE]   par que nao existe no grafo original
//   [ARESTA_REPETIDA]  mesmo par duas vezes, em qualquer orientacao
//   [CICLO]            aresta une vertices ja conectados (DSU)
//   [VERTICE_AUSENTE]  vertice sem nenhuma aresta na arvore (n >= 2)
//   [DESCONEXA]        mais de uma componente
//   [NUM_ARESTAS]      quantidade diferente de n-1 (guarda; as anteriores ja a implicam)
//   [FOLHAS_ERRADAS]   folhas declaradas != folhas recalculadas pelo grau na arvore
// Caso n=1: a unica arvore geradora tem 0 arestas; o vertice tem grau 0, logo
// 0 folhas (folha = grau 1 na arvore).
// Em caso de sucesso, `error` recebe "" .
#include "graph.hpp"

bool verify(const Graph& g, const Solution& s, std::string& error);
