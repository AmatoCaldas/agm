# Instâncias de Benchmark — Tema A (Árvore Geradora com Máximo de Folhas)

## Fonte e Versão
- **Dataset:** *Maximum Leaf Spanning Tree Problem Benchmarks* (A. M. Hosseinmardi e H. Farvaresh)
- **Repositório / DOI:** `http://dx.doi.org/10.17632/w98s4tvfn8.1` (`https://data.mendeley.com/datasets/w98s4tvfn8/1`)
- **Versão:** v1 (publicada em 31/03/2021)
- **Licença:** CC BY 4.0
- **Data do download local:** 05/12/2026
- **Artigo e valores de referência (`Max`):** A. M. Hosseinmardi, H. Farvaresh e I. N. Kamalabadi, *A new formulation and algorithm for the maximum leaf spanning tree problem with an application in forest fire detection*, DOI `https://doi.org/10.1080/0305215X.2022.2067151` (Tabelas Suplementares S1 e S2). Suplemento publicado pela editora: `https://doi.org/10.6084/m9.figshare.20072181.v1` (arquivo `geno_a_2067151_sm4380.pdf`).

## Estrutura do Dataset e Armazenamento
O pacote completo (`w98s4tvfn8-1.zip`, ~44,4 MB compactado; ~128,2 MB extraído) **não é versionado neste repositório** devido ao tamanho. As quatro instâncias selecionadas estão em `data/selected/` para permitir compilação e execução imediatas após o clone. Os arquivos conservam os nomes, conteúdos e licenciamento CC BY 4.0 da versão 1 do Mendeley Data.

Pastas presentes no dataset v1:
- `Metadata.txt` — 1 arquivo (~0,2 KB), descrevendo o formato das instâncias.
- `Existing_Instances/` — 41 arquivos (~1,4 MB).
- `New_Large_Scale_Instances/` — 54 arquivos (~126,8 MB).
- `Arasbaran_Real_Case/` — 1 arquivo (`Arasbaran_Real_Case.txt`, ~35,5 KB).

## Formato Observado
Com base em `Metadata.txt` e na inspeção direta de arquivos reais de famílias distintas:
- **Tipo de grafo:** não direcionado e não ponderado.
- **Linha 1:** `V: <n>` — número de vértices (`n`).
- **Linha 2:** `E: <m>` — número de arestas (`m`).
- **Linha 3:** cabeçalho textual `Edge_Id Vi Vj`.
- **Linhas `4` até `4 + E - 1`:** uma aresta por linha no formato `<Edge_Id> <Vi> <Vj>`, onde `Edge_Id` segue o padrão `e1`, `e2`, ..., `eE`.
- **Separador:** múltiplos espaços em branco (alinhamento em colunas).
- **Pesos:** ausentes (apenas 3 colunas por linha de aresta).
- **Indexação dos vértices:** **1-indexada** (`1..n`). Na leitura (`load_graph`), os vértices são mapeados internamente para `0..n-1`, preservando a correspondência com os rótulos originais (`índice + 1`).

## Amostras Reais Inspecionadas

### 1. `Existing_Instances/V0030_d10.txt`
- **Dimensões verificadas:** `V = 30`, `E = 44` (total de 47 linhas; 44 linhas de aresta, `e1` a `e44`; densidade $44 / \binom{30}{2} \approx 0{,}10$).
- **Vértices:** intervalo `1..30` (30 vértices distintos), 0 laços, 0 arestas duplicadas, 1 componente conexa.
- **Referência da literatura (`Max`):** `15` (Tabela S1 do material suplementar, pág. 17, `|V| = 30`, `d = 0.1`, coluna `MGA -> Max`).
- **Primeiras linhas:**
```text
V: 30
E: 44
Edge_Id Vi Vj
e1      1  2
e2      2  3
e3      2  24
```

### 2. `New_Large_Scale_Instances/V0300_d05.txt`
- **Dimensões verificadas:** `V = 300`, `E = 2243` (total de 2246 linhas; 2243 linhas de aresta, `e1` a `e2243`; densidade $2243 / \binom{300}{2} \approx 0{,}05$).
- **Vértices:** intervalo `1..300` (300 vértices distintos), 0 laços, 0 arestas duplicadas, 1 componente conexa.
- **Referência da literatura (`Max`):** `262` (Tabela S2 do material suplementar, pág. 18, `|V| = 300`, `d = 0.05`, coluna `MGA -> Max`; conferido diretamente no suplemento em 08/12/2026). A coluna `EVFF -> LB` da mesma linha contém `263` e não é o `Max` do MGA.
- **Primeiras linhas:**
```text
V: 300
E: 2243
Edge_Id Vi  Vj
e1      12  137
e2      12  40
e3      40  200
```

*(Observação: a instância `Arasbaran_Real_Case/Arasbaran_Real_Case.txt` também foi inspecionada nas linhas iniciais e segue o mesmo formato, com `V: 999` e `E: 2143`.)*

## Seleção de Instâncias
A lista ampliada de instâncias está em `data/selecionadas.txt`, e a correspondência literal com os valores `Max` das tabelas S1/S2 está em `data/manifest.csv`. A ampliação posterior à primeira bateria está documentada em `data/SELECAO.md`.

| Arquivo em `data/selected/` | V | E | Max do MGA | Tabela | SHA-256 do arquivo oficial |
| --- | ---: | ---: | ---: | --- | --- |
| `Existing_Instances/V0030_d10.txt` | 30 | 44 | 15 | S1, p. 17, `d=0.1` | `04eb13c4804ce8ab5e8bb3c08ffc27d41f64d0bdd315ba875d6dcc3725b81aa9` |
| `Existing_Instances/V0070_d20.txt` | 70 | 483 | 62 | S1, p. 17, `d=0.2` | `8d818f42e89074d6a588d35a0099bda62b5bec94924bf2d0185e460dde051b1d` |
| `New_Large_Scale_Instances/V0300_d05.txt` | 300 | 2243 | 262 | S2, p. 18, `d=0.05` | `9cb5b6cdc973621bc2e974018db865c8ac59a90954bffd76c2c993766d64cb83` |
| `New_Large_Scale_Instances/V0400_d10.txt` | 400 | 7980 | 377 | S2, p. 18, `d=0.1` | `a17983811137432fcc04c6752473197faf5a36672f973b54a9c8335f77b89717` |
