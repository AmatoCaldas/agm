# Critério de seleção de instâncias (P4)

Escrito **antes** da bateria final e antes de olhar a qualidade obtida pelos
métodos. A lista congelada vai em `data/selecionadas.txt`; cada nome precisa ter
linha em `data/manifest.csv`.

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
