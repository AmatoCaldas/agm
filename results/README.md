# Bateria de experimentos

Execução ampliada em 08/12/2026, após o registro da seleção no commit
`a942108`. Foram usadas as quatro entradas versionadas em `data/selected/`.
O arquivo `raw.csv` contém 200 execuções: 4 instâncias, 5 configurações e
10 sementes distintas (101–110) por configuração. Todas as linhas têm
`verified=1`. O arquivo `summary.csv` agrega as 20 configurações.

Ambiente da bateria publicada: Windows 11 Pro, Intel Core i7-12700H,
MSYS2 UCRT64 GCC 16.1.0, C++17. A medição `seconds` usa relógio monotônico
e abrange somente o algoritmo; leitura do arquivo, verificação e escrita
do CSV ocorrem fora do intervalo medido. Tempos não devem ser comparados
diretamente com medições feitas em outro computador.

Parâmetros: guloso com uma construção; randomizado com
`alpha=0.2`, `0.5` e `0.8`, 30 construções; reativo com conjunto
`{0.2,0.5,0.8}`, 300 construções e blocos de 30. Cada execução usa um
gerador `mt19937_64` inicializado uma vez com a semente registrada.

Para refazer a bateria em Linux, compile conforme `EXECUCAO.txt` e rode:

```sh
bash scripts/run_batch.sh data/selecionadas.txt data/selected results/raw.csv ./mlst
python3 scripts/aggregate.py --raw results/raw.csv --manifest data/manifest.csv --out results/summary.csv --runs 10
python3 scripts/tables.py --summary results/summary.csv --out report/tabelas.tex
```

O primeiro comando sobrescreve `results/raw.csv`; os tempos e, conforme
a implementação da biblioteca padrão usada pelo compilador, os sorteios
podem diferir entre ambientes. O fluxo de compilação e os critérios de
verificação são repetidos no workflow Linux do repositório.

As linhas `AUDITAR` em `summary.csv` correspondem a resultados acima do
`Max` publicado. A referência, as árvores e a checagem independente
estão em `report/AUDITORIA_REFERENCIAS_E_RESULTADOS.md` e nos arquivos
`results/witness_*.txt`.
