#!/usr/bin/env python3
"""Gera as tabelas LaTeX do relatorio a partir de results/summary.csv (P4).

Tabelas (uma linha por instancia, uma coluna por metodo/alpha, mais Literatura):
  1a  melhor solucao das 10 execucoes (folhas)
  1b  media das melhores solucoes das 10 execucoes (folhas)
  2   desvio percentual do melhor:  100*(Max - melhor)/Max
  3   desvio percentual da media:   100*(Max - media)/Max
  4   tempo medio das 10 execucoes (segundos)
Desvio positivo = pior que a literatura. Celula ausente sai como "--".
Nao calcula nada novo: so formata o que o aggregate.py ja auditou.

Uso:
    python3 scripts/tables.py --summary results/summary.csv --out report/tabelas.tex
"""
import argparse
import csv
import sys

ALGO_ORDER = {"greedy": 0, "random": 1, "reactive": 2}
ALGO_LABEL = {"greedy": "Guloso", "random": "Rand.", "reactive": "Reativo"}

TABLES = (
    ("best", "Melhor solu\\c{c}\\~ao das 10 execu\\c{c}\\~oes (n\\'umero de folhas)", "tab:melhor", True),
    ("mean", "M\\'edia das melhores solu\\c{c}\\~oes das 10 execu\\c{c}\\~oes (n\\'umero de folhas)", "tab:media", True),
    ("dev_best_pct", "Desvio percentual da melhor solu\\c{c}\\~ao em rela\\c{c}\\~ao a Max (\\%)", "tab:desvio-melhor", False),
    ("dev_mean_pct", "Desvio percentual da m\\'edia em rela\\c{c}\\~ao a Max (\\%)", "tab:desvio-media", False),
    ("mean_seconds", "Tempo m\\'edio das 10 execu\\c{c}\\~oes (segundos)", "tab:tempo", False),
)


def column_key(row):
    alpha = row["alpha"].strip()
    try:
        alpha_num = float(alpha)
    except ValueError:
        alpha_num = -1.0
    return (ALGO_ORDER.get(row["algo"], 9), row["algo"], alpha_num, alpha,
            row["iterations"].strip(), row["block"].strip())


def column_label(key):
    _, algo, _, alpha, _, _ = key
    label = ALGO_LABEL.get(algo, algo.replace("_", "\\_"))
    if algo == "random" and alpha:
        return f"{label} $\\alpha={format_decimal(alpha)}$"
    return label


def format_decimal(value):
    """Usa virgula apenas na apresentacao; o CSV permanece numerico."""
    return value.replace(".", ",")


def tex_escape(text):
    return text.replace("_", "\\_")


def build_table(rows, field, caption, label, with_literature):
    columns = sorted({column_key(r) for r in rows})
    instances = sorted({r["instance"] for r in rows})
    cell = {(r["instance"], column_key(r)): r[field] for r in rows}
    max_lit = {r["instance"]: r["max_lit"] for r in rows}
    best_value = {}
    for inst in instances:
        values = [float(r[field]) for r in rows if r["instance"] == inst]
        best_value[inst] = (max(values) if field in ("best", "mean")
                            else min(values))

    header = ["Inst\\^ancia"] + (["Literatura (Max)"] if with_literature else [])
    header += [column_label(c) for c in columns]
    spec = "l" + "r" * (len(header) - 1)
    lines = [
        "\\begin{table}[H]", "\\centering", "\\footnotesize",
        "\\setlength{\\tabcolsep}{3pt}",
        f"\\caption{{{caption}}}", f"\\label{{{label}}}",
        f"\\begin{{tabular}}{{{spec}}}", "\\hline",
        " & ".join(header) + " \\\\", "\\hline",
    ]
    for inst in instances:
        values = [tex_escape(inst)] + ([max_lit[inst]] if with_literature else [])
        for col in columns:
            value = cell.get((inst, col), "--")
            if value != "--" and float(value) == best_value[inst]:
                value = f"\\textbf{{{format_decimal(value)}}}"
            elif value != "--":
                value = format_decimal(value)
            values.append(value)
        lines.append(" & ".join(values) + " \\\\")
    lines += ["\\hline", "\\end{tabular}", "\\end{table}", ""]
    return "\n".join(lines)


def build_all(rows):
    return "\n".join(build_table(rows, *spec) for spec in TABLES)


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--summary", default="results/summary.csv")
    p.add_argument("--out", default="report/tabelas.tex")
    args = p.parse_args(argv)
    try:
        with open(args.summary, newline="", encoding="utf-8") as f:
            rows = list(csv.DictReader(f))
    except OSError as exc:
        print(f"ERRO: {exc}", file=sys.stderr)
        return 2
    if not rows:
        print("ERRO: summary vazio; rode scripts/aggregate.py antes", file=sys.stderr)
        return 1
    flagged = [r for r in rows if r.get("flag")]
    for r in flagged:
        print(f"ATENCAO: {r['instance']} {r['algo']} alpha={r['alpha']} marcado "
              f"{r['flag']}; confirme a arvore antes de usar a tabela", file=sys.stderr)
    with open(args.out, "w", encoding="utf-8") as f:
        f.write(build_all(rows))
    print(f"{len(TABLES)} tabelas gravadas em {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
