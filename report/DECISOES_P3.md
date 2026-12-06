# Decisões do P3 — 06/12/2026

Base local: branch p3-random-reactive, criado a partir de p1-base no commit
653369d7cb20bf30c5ced4b2a686cda8197b6b51.

## Contrato

- Uma construção é uma chamada a construct(g, alpha, rng) que devolve uma
  Solution. P2 implementa a LRC e a árvore; P3 apenas repete as construções e
  escolhe o parâmetro alpha.
- src/algorithms.hpp declara run_random e run_reactive. Ambas devolvem
  RunResult: melhor Solution, média das folhas de todas as construções da
  execução e alpha da primeira construção que atingiu o melhor valor.
- O mesmo mt19937_64 é recebido por referência. Nenhuma rotina P3 gera seed.
- Em empate de folhas, manter a primeira solução encontrada.

## Configuração proposta para os experimentos

- A = {0,2; 0,5; 0,8}; delta = 1.
- Randomizado: 30 construções por execução.
- Reativo: 300 construções por execução; bloco de 30.
- Esses números são decisões do grupo dentro dos limites oficiais. A
  especificação exige três valores de alpha, no mínimo 30/300 construções
  e blocos de 30 a 50 no reativo.
- As três construções de aquecimento, uma por alpha em ordem A, contam
  dentro das 300. Probabilidades começam uniformes. Atualização após
  construções 30, 60, ..., 270 para influenciar o bloco seguinte.
- Média M_i é cumulativa para cada alpha; F é a maior quantidade de folhas
  encontrada. Para maximização, q_i = (M_i/F)^delta e p_i = q_i/soma(q).
  Se F = 0 (grafo de um vértice), manter p uniforme.
- Rejeitar alpha não finito ou fora de [0,1], alpha repetido no conjunto,
  conjunto vazio, conjunto com mais elementos que o bloco, menos de 30/300
  construções e bloco fora de [30,50].

## Conta de conferência

Com |LC| = 5 e alpha = 0,2/0,5/0,8, k = 1/3/4.
Com |LC| = 7, k = 2/4/6.
Para M = (6,9,12), F = 12 e delta = 1:
q = (1/2,3/4,1), soma(q) = 9/4,
p = (2/9,1/3,4/9), soma(p) = 1.
São dados ilustrativos, não resultados de instâncias do projeto.

## Dependências e integração

- Em p1-base, a assinatura de construct consta em src/graph.hpp, mas P2
  ainda não publicou sua implementação. Testes de laço podem usar stub de
  teste com a mesma assinatura; validação real depende de P2 e P4.
- A CLI atual de P1 aceita apenas --alpha escalar e ainda não chama os
  algoritmos. Para o reativo, P1 precisa adicionar um parâmetro para o
  conjunto, por exemplo --alphas 0.2,0.5,0.8. P1 também fará impressão da
  melhor árvore, verificação e CSV.
- Branch p3-random-reactive publicada no repositório do grupo em
  06/12/2026 pelo login fadel-elias. Nenhuma mensagem foi enviada ao grupo.

## Repasse preparado para P1

[ENTREGA P3-04] Interface: src/algorithms.hpp com RunResult,
run_random(g, alpha, iterations, rng) e
run_reactive(g, alphas, iterations, block, rng).
A={0,2;0,5;0,8}, delta=1, N=30/300, B=30; aquecimento de 3
construções incluído nas 300. k para LC 5: 1/3/4; LC 7: 2/4/6;
exemplo p=(2/9,1/3,4/9). P1: usar um rng por execução e receber
por referência; adicionar entrada do conjunto de alphas na CLI.

## Evidência da implementação isolada

- src/algorithms.cpp chama construct exatamente N vezes em cada método.
  O reativo aquece os três alphas nas chamadas 1 a 3 e atualiza p depois
  das chamadas 30, 60, ..., 270 quando N=300 e B=30.
- Teste com stub de P2: compilou no GCC Windows UCRT com
  -std=c++17 -O2 -Wall -Wextra -Wpedantic, sem avisos; passou contagem
  30/300, aquecimento, primeiro empate, média, conta p=(2/9,1/3,4/9),
  repetição da seed, F=0 e entradas inválidas. O stub não demonstra que
  árvores reais são viáveis; isto dependerá de P2 e P4.
- Teste do P3 também compilado e executado em Linux no contêiner gcc:13
  com -std=c++17 -O2 -Wall -Wextra -Wpedantic, sem avisos; resultado OK.
  Os três arquivos src/*.cpp atuais passaram em -fsyntax-only no
  mesmo contêiner. O link final de src/*.cpp continua pendente:
  falta a definição de construct de P2.
- Integração de árvores reais com P2/P4: pendente nesta atualização.
- Contrato publicado para revisão; ainda não combinado com P1.
