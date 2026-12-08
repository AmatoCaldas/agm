# Auditoria das referências e dos desvios negativos

Data: 08/12/2026. Base de código: `p1-integracao` no commit `82ed8a4`.

## Valores da literatura

Fonte primária: suplemento do artigo de Hosseinmardi, Farvaresh e Kamalabadi,
`https://doi.org/10.1080/0305215X.2022.2067151`, publicado pela editora em
`https://doi.org/10.6084/m9.figshare.20072181.v1` (arquivo
`geno_a_2067151_sm4380.pdf`, MD5 `d360c93c8b24c0c9b680508fa0679a0d`).
As páginas 17 e 18 foram conferidas diretamente, inclusive a posição das
colunas nas tabelas.

| Instância | Tabela e linha | Coluna de referência | Max |
| --- | --- | --- | ---: |
| `V0030_d10.txt` | S1, pág. 17, `|V|=30`, `d=0.1` | `MGA / Max` | 15 |
| `V0300_d05.txt` | S2, pág. 18, `|V|=300`, `d=0.05` | `MGA / Max` | 262 |

Na linha de 300 vértices, `EVFF / LB` é 263. Esse número pertence a outro
método e não substitui a referência `MGA / Max=262` exigida na comparação.
O suplemento não apresenta ótimo provado para a instância grande.

## Conferência dos resultados acima da referência

Entrada: versão 1 do dataset Mendeley,
`https://data.mendeley.com/datasets/w98s4tvfn8/1`.
O arquivo `V0300_d05.txt` tem SHA-256
`9cb5b6cdc973621bc2e974018db865c8ac59a90954bffd76c2c993766d64cb83`,
300 vértices e 2243 arestas. Os arquivos de entrada completos não são
versionados neste repositório.

A bateria de `results/raw.csv` contém 10 sementes distintas por configuração,
100 linhas aprovadas pelo verificador. `results/summary.csv` foi gerado com:

```sh
python scripts/aggregate.py --raw results/raw.csv --manifest data/manifest.csv --out results/summary.csv --runs 10
```

O agregador marca `AUDITAR` quando o melhor resultado excede o `Max` da
literatura. As duas configurações marcadas foram examinadas:

| Algoritmo | Semente | Melhor número de folhas | Desvio de melhor (%) | Testemunha |
| --- | ---: | ---: | ---: | --- |
| Guloso | 101 | 265 | -1,15 | `results/witness_V0300_d05_greedy_seed101.txt` |
| Reativo (`0.2,0.5,0.8`; 300 construções; bloco 30) | 102 | 263 | -0,38 | `results/witness_V0300_d05_reactive_seed102.txt` |

Cada testemunha lista 299 arestas com rótulos de vértice 1-indexados, uma
aresta por linha. Ambas foram reproduzidas a partir das sementes indicadas
e aprovadas pelo verificador do programa. Uma checagem separada confirmou
que todas as arestas pertencem à entrada oficial, não há duplicatas nem
ciclos, os 300 vértices estão em uma única componente e a contagem de
vértices de grau 1 é, respectivamente, 265 e 263. Os SHA-256 das
testemunhas são:

- Guloso: `6f121d7b6591a42d3564fcca33b6827bdf91be11c432f2d74f33d91cf6fd0bed`.
- Reativo: `79d14ea08fd04c42f74b7d78d7073f3a5844fe713cbb5a375dee3390809ecaa2`.

Assim, os desvios negativos são resultados válidos para este arquivo de
entrada; `AUDITAR` permanece no resumo como alerta do agregador e esta nota
registra sua conferência. Os valores não demonstram otimalidade. No relatório
final, apresentar os resultados como melhorias sobre o `Max` publicado do
MGA, com a instância, a semente e a verificação das árvores.
