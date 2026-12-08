#!/usr/bin/env python3
"""Agrega results/raw.csv em results/summary.csv (P4).

Uma configuracao = (instancia, algoritmo, alpha, iterations, block).
Para cada uma, exige exatamente RUNS linhas com sementes distintas, todas
aprovadas pelo verificador, e Max da instancia no manifest (casado por NOME,
nunca por posicao). Calcula, sobre os melhores valores por execucao:

    best        = max dos RUNS valores best_leaves
    mean        = media dos RUNS valores best_leaves (NAO a media interna das
                  30/300 construcoes, que e mean_inner_leaves)
    mean_sec    = media dos RUNS tempos em segundos
    dev_best    = 100 * (Max - best) / Max
    dev_mean    = 100 * (Max - mean) / Max

Desvio positivo = pior que a literatura; negativo e marcado como AUDITAR.
Configuracoes com problema NAO entram no summary; sao listadas para rerun e o
script termina com codigo 1.

Uso:
    python3 scripts/aggregate.py --raw results/raw.csv \
        --manifest data/manifest.csv --out results/summary.csv [--runs 10]
"""
import argparse
import csv
import os
import sys
from collections import defaultdict

REQUIRED_RAW = ("instance", "algo", "alpha", "seed", "best_leaves", "seconds", "verified")
CONFIG_FIELDS = ("algo", "alpha", "iterations", "block")
VERIFIED_TRUE = {"1", "true", "yes", "sim", "aprovado"}
SUMMARY_FIELDS = (
    "instance", "algo", "alpha", "iterations", "block", "runs", "max_lit",
    "best", "mean", "mean_seconds", "dev_best_pct", "dev_mean_pct",
    "best_seed", "flag",
)


def instance_key(raw_name):
    """'data/selected/V0030_d10.txt' -> 'V0030_d10' (nome literal, sem pasta/extensao)."""
    return os.path.splitext(os.path.basename(raw_name.strip()))[0]


def load_manifest(path):
    with open(path, newline="", encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    max_by_name = {}
    for row in rows:
        name = row["instance"].strip()
        if name in max_by_name:
            raise ValueError(f"manifest: instancia repetida {name!r}")
        max_by_name[name] = int(row["max_leaves"])
    return max_by_name


def load_raw(path):
    with open(path, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        missing = [c for c in REQUIRED_RAW if c not in (reader.fieldnames or [])]
        if missing:
            raise ValueError(f"raw.csv sem colunas obrigatorias: {missing}")
        return list(reader)


def group_rows(rows):
    groups = defaultdict(list)
    for line_no, row in enumerate(rows, start=2):  # linha 1 = cabecalho
        key = (instance_key(row["instance"]),) + tuple(
            (row.get(c) or "").strip() for c in CONFIG_FIELDS)
        groups[key].append((line_no, row))
    return groups


def group_problems(key, entries, max_by_name, runs):
    problems = []
    if key[0] not in max_by_name:
        problems.append(f"instancia {key[0]!r} sem Max no manifest")
    not_verified = [n for n, r in entries
                    if r["verified"].strip().lower() not in VERIFIED_TRUE]
    if not_verified:
        problems.append(f"linhas nao verificadas: {not_verified}")
    seeds = [r["seed"].strip() for _, r in entries]
    if len(entries) != runs:
        problems.append(f"{len(entries)} execucoes; esperado {runs}")
    if len(set(seeds)) != len(seeds):
        problems.append("sementes repetidas")
    return problems


def deviation(max_lit, z):
    return 100.0 * (max_lit - z) / max_lit


def summarize(key, entries, max_lit):
    values = [int(r["best_leaves"]) for _, r in entries]
    secs = [float(r["seconds"]) for _, r in entries]
    best = max(values)
    best_seed = next(r["seed"].strip() for _, r in entries if int(r["best_leaves"]) == best)
    mean = sum(values) / len(values)
    dev_best = deviation(max_lit, best)
    return {
        "instance": key[0], "algo": key[1], "alpha": key[2],
        "iterations": key[3], "block": key[4], "runs": len(values),
        "max_lit": max_lit, "best": best, "mean": f"{mean:.2f}",
        "mean_seconds": f"{sum(secs) / len(secs):.4f}",
        "dev_best_pct": f"{dev_best:.2f}",
        "dev_mean_pct": f"{deviation(max_lit, mean):.2f}",
        "best_seed": best_seed,
        "flag": "AUDITAR" if dev_best < 0 else "",
    }


def aggregate(raw_rows, max_by_name, runs):
    summary, problems = [], []
    for key, entries in sorted(group_rows(raw_rows).items()):
        found = group_problems(key, entries, max_by_name, runs)
        if found:
            problems.append((key, found))
        else:
            summary.append(summarize(key, entries, max_by_name[key[0]]))
    return summary, problems


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--raw", default="results/raw.csv")
    p.add_argument("--manifest", default="data/manifest.csv")
    p.add_argument("--out", default="results/summary.csv")
    p.add_argument("--runs", type=int, default=10)
    args = p.parse_args(argv)

    try:
        summary, problems = aggregate(load_raw(args.raw), load_manifest(args.manifest), args.runs)
    except (OSError, ValueError, KeyError) as exc:
        print(f"ERRO: {exc}", file=sys.stderr)
        return 2

    with open(args.out, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=SUMMARY_FIELDS)
        writer.writeheader()
        writer.writerows(summary)
    print(f"{len(summary)} configuracoes gravadas em {args.out}")
    for row in summary:
        if row["flag"]:
            print(f"AUDITAR desvio negativo: {row['instance']} {row['algo']} "
                  f"alpha={row['alpha']} seed={row['best_seed']}")
    for key, found in problems:
        print(f"REJEITADA {key}: {'; '.join(found)}", file=sys.stderr)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
