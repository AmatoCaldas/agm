# Critério de seleção de instâncias (P4)

O critério inicial do P4 foi publicado no commit `c493b47`, após a primeira
bateria de duas instâncias (`82ed8a4`). A ampliação para quatro instâncias
foi registrada no commit `a942108`, antes da nova bateria. A lista atual está
em `data/selecionadas.txt`; cada nome tem linha em `data/manifest.csv`.

## Regras

1. **Max conhecido e casado pelo nome literal.** Só entra instância cujo nome do
   arquivo (sem pasta e sem `.txt`) aparece igual na tabela S1 ou S2, com a
   coluna `MGA -> Max` registrada no manifest junto com tabela e página. Nunca
   associar Max pela posição da linha.
2. **Parser conferido.** O `n` e o `m` lidos por `load_graph` precisam bater com
   o cabeçalho `V:`/`E:` do arquivo, e o grafo precisa ser conexo.
3. **Diversidade.** De 4 a 6 instâncias, cobrindo as duas famílias
   (`Existing_Instances` e `New_Large_Scale_Instances`), pelo menos três
   valores diferentes de `n` e pelo menos duas densidades `d` diferentes.
4. **Cabe no tempo.** Por instância, a bateria faz 10 execuções de cada uma
   das 5 configurações (guloso, randomizado com 3 valores de α, reativo):
   `10 × (1 + 3×30 + 300) = 3.910` construções. Estimar com o piloto:
   `tempo ≈ 3.910 × (segundos de 1 construção)`. Instância cuja estimativa
   inviabilize a bateria até a entrega é excluída, e a exclusão é registrada aqui.
5. **Proibido** escolher ou trocar instância depois de ver em quais os métodos
   foram bem ou mal.

## Candidatas com Max já localizado

| Instância | Família | n | m | Max | Fonte |
|---|---|---|---|---|---|
| V0030_d10 | Existing_Instances | 30 | 44 | 15 | S1, p. 17 (via data/README.md) |
| V0300_d05 | New_Large_Scale_Instances | 300 | 2243 | 262 | S2, p. 18 (via data/README.md) |

Faltam pelo menos 2 candidatas para chegar ao mínimo de 4. Bloqueio: as tabelas
S1/S2 completas não estão no repositório.

## Exclusões

_(registrar aqui: instância, motivo, data)_

## Estado após a bateria (08/12/2026)

O suplemento original passou a estar disponível pelo DOI
`https://doi.org/10.6084/m9.figshare.20072181.v1`. Os valores Max das duas
instâncias da lista congelada foram confirmados diretamente: 15 na Tabela S1
e 262 na Tabela S2, ambos na coluna `MGA / Max`.

A primeira bateria, preservada no histórico do commit `82ed8a4`, continha
apenas as duas instâncias listadas acima. Portanto, naquele momento a meta
interna de 4 a 6 instâncias e de três
tamanhos diferentes não foi atingida. O enunciado do trabalho não fixa um
número mínimo de instâncias. Não foram acrescentadas instâncias depois de
conhecidos os resultados da bateria; o relatório deve declarar o escopo
efetivo daquele piloto e limitar suas conclusões comparativas a essas duas
instâncias. O CSV atual registra a bateria ampliada descrita abaixo.

## Protocolo de ampliação definido antes da nova bateria (08/12/2026)

A primeira bateria de duas instâncias já havia sido executada e examinada.
Esta ampliação é posterior a ela e não será descrita como seleção anterior
a todos os resultados. Para completar a meta interna sem escolher com base
na qualidade observada, foram selecionadas **antes da nova bateria**:

- `Existing_Instances/V0070_d20.txt`: acrescenta um tamanho intermediário e
  densidade 0,20 à família pequena; Tabela S1, pág. 17, linha `|V|=70`,
  `d=0.2`, `MGA / Max=62`.
- `New_Large_Scale_Instances/V0400_d10.txt`: acrescenta um tamanho maior e
  densidade 0,10 à família grande; Tabela S2, pág. 18, linha `|V|=400`,
  `d=0.1`, `MGA / Max=377`.

Os dois arquivos foram baixados diretamente da versão 1 do Mendeley Data e
seus SHA-256 conferidos com o metadado da fonte. O parser independente leu,
respectivamente, `(n,m)=(70,483)` e `(400,7980)`; ambos são conexos, sem
laços nem arestas repetidas. A seleção ampliada tem quatro tamanhos e três
densidades, cobrindo as duas famílias. A estimativa de tempo usa a bateria
anterior de 300 vértices (reativo de 300 construções em cerca de 0,16 s por
semente) e as dimensões dos novos grafos. Mesmo com crescimento de custo
para 400 vértices e 7980 arestas, as 10 execuções cabem na janela disponível;
o tempo real será registrado no CSV.

A nova bateria executará novamente **as quatro instâncias** no mesmo ambiente,
com as mesmas sementes 101–110, `alpha={0.2,0.5,0.8}`, 30 construções
randomizadas, 300 reativas e bloco 30. O arquivo `results/raw.csv` anterior
será substituído por uma bateria única, e `summary.csv` e as tabelas serão
regenerados a partir dela. Nenhuma instância será removida em função da
qualidade obtida.

## Bateria ampliada executada (08/12/2026)

As quatro instâncias pré-registradas para a ampliação foram executadas com
10 sementes por configuração. O CSV contém 200 linhas aprovadas pelo
verificador: 50 por instância. As 20 configurações agregadas e as cinco
tabelas derivadas estão em `results/summary.csv` e `report/tabelas.tex`.
A análise do relatório deve distinguir a seleção inicial de duas instâncias
da ampliação posterior, sem afirmar que as quatro foram escolhidas antes
de qualquer resultado.
