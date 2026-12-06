# Texto do P3 para o relatório — versão de trabalho de 06/12/2026

Texto para P2 inserir nas seções 3.2, 3.3 e 4.2 do modelo. Conferir a
redação contra o código integrado antes de enviar o relatório. Não
incluir este cabeçalho nem instruções de edição no relatório final.

## 3.2 Algoritmo guloso randomizado

O método utiliza a mesma construção de árvore geradora descrita na
Seção 3.1. Em cada escolha da construção, a lista de candidatos LC
está ordenada pelo critério guloso. Forma-se uma lista restrita com os
primeiros k = max{1, ceil(alpha × |LC|)} elementos e sorteia-se um
deles de modo uniforme. Com alpha=0, k=1 e a escolha coincide com a
gulosa; valores maiores permitem explorar candidatos mais distantes
do primeiro. O procedimento completo de construção devolve uma
árvore e o número de folhas calculado pelos graus nessa árvore.

Uma execução do algoritmo repete N construções com o mesmo alpha
e com um único gerador pseudoaleatório, sem trocar a seed entre
construções. Compara as quantidades de folhas, preserva a primeira
árvore que atingiu o maior valor e devolve também a média das folhas
das N árvores construídas. Essa média é uma estatística interna da
execução e não se confunde com a média dos melhores valores de dez
execuções independentes, usada nos resultados experimentais.

Pseudocódigo:

    melhor ← nenhuma solução
    soma ← 0
    repetir N vezes:
        T ← construir(G, alpha, rng)
        soma ← soma + folhas(T)
        se melhor não existe ou folhas(T) > folhas(melhor):
            melhor ← T
    devolver melhor, soma/N

O sorteio pode escapar de uma decisão local ruim do guloso, mas não
garante uma árvore ótima. A qualidade depende da ordem e do critério
da LC definidos no construtor, do alpha, da instância e da quantidade
de construções.

## 3.3 Algoritmo guloso randomizado reativo

O reativo usa um conjunto A de valores de alpha. Começa com
probabilidades iguais. Faz uma construção de aquecimento para cada
alpha, incluída no total N, para que todos tenham uma média observada
antes da primeira atualização. Nas construções seguintes, sorteia
alpha conforme as probabilidades vigentes e chama o mesmo construtor
da Seção 3.1. A melhor árvore fica preservada; empates mantêm a
primeira encontrada.

Após cada bloco completo de B construções, exceto se a execução já
terminou, calcula-se M_i, média cumulativa das folhas produzidas com
alpha_i, e F, maior número de folhas encontrado na execução. Como
este é um problema de maximização, usam-se os pesos
q_i = (M_i/F)^delta e as probabilidades p_i = q_i/Σ_j q_j. Um alpha
com média maior recebe maior chance no bloco seguinte. Se F=0,
caso possível para o grafo de um vértice, mantém-se a distribuição
uniforme para evitar divisão por zero. Os pesos são recalculados
com todos os resultados observados até o fim do bloco.

Pseudocódigo:

    melhor ← nenhuma solução
    p_i ← 1/|A| para cada alpha_i
    soma_i, contagem_i ← 0 para cada alpha_i
    soma_total ← 0
    para t de 1 a N:
        se t ≤ |A|: i ← t                 // aquecimento
        senão: i ← sorteio segundo p
        T ← construir(G, alpha_i, rng)
        atualizar soma_i, contagem_i e soma_total com folhas(T)
        se melhor não existe ou folhas(T) > folhas(melhor):
            melhor ← T; melhor_alpha ← alpha_i
        se t é múltiplo de B e t < N:
            M_i ← soma_i/contagem_i para cada i
            F ← folhas(melhor)
            se F=0: p_i ← 1/|A|
            senão: q_i ← (M_i/F)^delta; p_i ← q_i/Σ_j q_j
    devolver melhor, soma_total/N, melhor_alpha

O ajuste favorece valores de alpha que produziram mais folhas em
média até o momento. Ele não prova que um alpha seja sempre melhor,
nem garante solução ótima. O melhor_alpha retornado identifica a
primeira construção que atingiu o melhor valor da execução; não é
necessariamente o alpha de maior média.

## 4.2 Parâmetros propostos

O conjunto proposto A={0,2; 0,5; 0,8} contempla escolhas próximas
do guloso, intermediárias e mais amplas na LRC. Foi fixado
delta=1, sem amplificação adicional da diferença entre médias.
Para cada execução randomizada, N=30 construções; para cada reativa,
N=300 e B=30. Esses valores atendem aos mínimos da especificação
e deverão ser usados de forma consistente nas execuções comparadas.
A seed é criada uma vez por execução no programa principal ou
informada pelo usuário, impressa e passada ao gerador único.

Os valores acima são decisões metodológicas do grupo. A verificação
independente das árvores e os resultados das dez execuções por
configuração serão apresentados somente após os experimentos reais.
