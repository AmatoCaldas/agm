#!/usr/bin/env bash
set -euo pipefail

LIST_FILE="${1:-data/selecionadas.txt}"
DATA_DIR="${2:-.}"
OUT_CSV="${3:-results/raw.csv}"
BIN="${4:-./mlst}"

SEEDS=(101 102 103 104 105 106 107 108 109 110)
ALPHAS=(0.2 0.5 0.8)
REACTIVE_ALPHAS="0.2,0.5,0.8"

mkdir -p "$(dirname "$OUT_CSV")"
rm -f "$OUT_CSV"

while IFS= read -r raw_line || [ -n "$raw_line" ]; do
    line="$(printf '%s' "$raw_line" | tr -d '\r' | sed 's/^[[:space:]]*//;s/[[:space:]]*$//')"
    if [ -z "$line" ] || [[ "$line" == \#* ]]; then
        continue
    fi

    if [ -f "$line" ]; then
        inst_path="$line"
    else
        inst_path="${DATA_DIR%/}/${line}"
    fi

    for seed in "${SEEDS[@]}"; do
        "$BIN" --input "$inst_path" --algo greedy --seed "$seed" --csv "$OUT_CSV" >/dev/null
    done

    for alpha in "${ALPHAS[@]}"; do
        for seed in "${SEEDS[@]}"; do
            "$BIN" --input "$inst_path" --algo random --alpha "$alpha" --iterations 30 --seed "$seed" --csv "$OUT_CSV" >/dev/null
        done
    done

    for seed in "${SEEDS[@]}"; do
        "$BIN" --input "$inst_path" --algo reactive --alphas "$REACTIVE_ALPHAS" --iterations 300 --block 30 --seed "$seed" --csv "$OUT_CSV" >/dev/null
    done
done < "$LIST_FILE"
