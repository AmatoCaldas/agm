# Revisão de P1 pelo P3 — 06/12/2026

Código revisado: p1-base, SHA
653369d7cb20bf30c5ced4b2a686cda8197b6b51.
Arquivos: src/graph.hpp, src/graph.cpp e src/main.cpp.
Revisão somente leitura do código de P1; nenhuma correção nesses arquivos.

## Instâncias oficiais e proveniência

As duas instâncias foram baixadas em 06/12/2026 da API pública da
versão 1 de https://data.mendeley.com/datasets/w98s4tvfn8/1.
Estão fora do checkout, em ../tmp/p3_dataset/; não foram versionadas.
SHA-256 conferido com o metadado da fonte:

| Arquivo | SHA-256 | Cabeçalho | Linhas de aresta | Saída de P1 |
| --- | --- | --- | ---: | --- |
| V0030_d10.txt | 04eb13c4804ce8ab5e8bb3c08ffc27d41f64d0bdd315ba875d6dcc3725b81aa9 | V: 30; E: 44 | 44 | n=30, m=44, componentes=1 |
| V0300_d05.txt | 9cb5b6cdc973621bc2e974018db865c8ac59a90954bffd76c2c993766d64cb83 | V: 300; E: 2243 | 2243 | n=300, m=2243, componentes=1 |

Os valores Max=15 e Max=262 constam em data/README.md de P1, mas sua
conferência independente com as tabelas S1/S2 é responsabilidade de P4;
esta revisão não os valida.

## Comandos efetivamente rodados

No checkout Windows, com C:\msys64\ucrt64\bin no PATH:

    g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic src\graph.cpp src\main.cpp -o tests\p1_cli.exe
    .\tests\p1_cli.exe --input ..\tmp\p3_dataset\V0030_d10.txt --seed 101
    .\tests\p1_cli.exe --input ..\tmp\p3_dataset\V0300_d05.txt --seed 101

Compilação sem avisos. As saídas coincidiram com a contagem independente
dos cabeçalhos e linhas de aresta. As primeiras cinco arestas impressas
também coincidiram com os arquivos.

Testes negativos: alpha=nan, alpha=1.1, alpha=0.2abc, iterations=0,
block=0, seed=-1 e algo desconhecido saíram com código 1 e erro.
Quatro arquivos temporários com duplicata, vértice fora do intervalo,
grafo desconexo e E divergente também saíram com código 1 e erro
específico. Esses arquivos temporários não são instâncias oficiais.

## Achados para P1

1. src/main.cpp aceita --algo reactive --iterations 30, inclusive o
   padrão iterations=30. A especificação exige pelo menos 300 chamadas
   a construct por execução reativa. Na versão revisada, main ainda
   não chama algoritmo algum; a integração deve ajustar o padrão ou
   exigir explicitamente iterations>=300 para reactive. O wrapper P3
   já rejeita menos de 300, evitando execução silenciosa incompleta.
2. A CLI só recebe --alpha escalar. O reativo oficial precisa receber
   conjunto de três alphas como parâmetro. Sugestão de interface:
   --alphas 0.2,0.5,0.8, com validação e documentação em EXECUCAO.txt.
3. --csv é aceito, mas não grava linha; o programa ainda imprime apenas
   as primeiras arestas de entrada. Na integração, chamar o método
   solicitado, verificar e imprimir a melhor árvore, e registrar CSV
   quando --csv for fornecido.
4. A semente é criada uma vez em main, impressa e usada para construir
   um único mt19937_64. O gerador ainda não é passado a construct ou
   aos wrappers porque os algoritmos não foram integrados.

Não há evidência de erro de índice, duplicata ou contagem n/m nas duas
amostras reais e nos quatro casos negativos usados. O campo Edge_Id
é lido, mas seu padrão não é validado; isto não afetou as amostras
oficiais testadas. A reprodução de árvores com a mesma seed só pode
ser revisada depois da integração de P1, P2, P3 e P4.

## Mensagem [REVISÃO P1] pronta para repasse

[REVISÃO P1] SHA 653369d: leitor testado com V0030_d10 (30/44) e
V0300_d05 (300/2243), hashes oficiais conferidos; 7 entradas CLI
inválidas e 4 grafos inválidos rejeitados. Pendente na integração:
reactive exige 300 construções, conjunto de alphas como parâmetro,
chamada dos métodos, verificação, árvore de saída e CSV.
