"""Testes do gerador de tabelas. Dados SINTETICOS, so para checar formato.

Rodar: python3 -m unittest discover -s tests -p 'test_*.py'
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "scripts"))
import tables  # noqa: E402


def row(instance, algo, alpha, best, mean="1.00", dev="0.00", secs="0.1000"):
    return {"instance": instance, "algo": algo, "alpha": alpha, "iterations": "",
            "block": "", "runs": "10", "max_lit": "20", "best": best, "mean": mean,
            "mean_seconds": secs, "dev_best_pct": dev, "dev_mean_pct": dev,
            "best_seed": "1", "flag": ""}


class TablesTest(unittest.TestCase):
    def test_column_order_and_missing_cell(self):
        rows = [row("G_1", "reactive", "", "19"), row("G_1", "random", "0.5", "18"),
                row("G_1", "random", "0.2", "17"), row("G_1", "greedy", "", "16"),
                row("H", "greedy", "", "9")]
        tex = tables.build_table(rows, "best", "c", "l", True)
        header = next(line for line in tex.splitlines() if line.startswith("Inst"))
        self.assertEqual(header,
                         "Inst\\^ancia & Literatura (Max) & Guloso & Rand. $\\alpha=0,2$ "
                         "& Rand. $\\alpha=0,5$ & Reativo \\\\")
        self.assertIn("G\\_1 & 20 & 16 & 17 & 18 & \\textbf{19} \\\\", tex)
        self.assertIn("H & 20 & \\textbf{9} & -- & -- & -- \\\\", tex)

    def test_deviation_table_has_no_literature_column(self):
        tex = tables.build_table([row("G", "greedy", "", "16", dev="20.00")],
                                 "dev_best_pct", "c", "l", False)
        self.assertIn("G & \\textbf{20,00} \\\\", tex)
        self.assertNotIn("Literatura", tex)

    def test_decimal_comma_is_only_for_display(self):
        sample = row("G", "random", "0.2", "16", mean="15.50", secs="0.1250")
        tex = tables.build_table([sample], "mean", "c", "l", True)
        self.assertIn("Rand. $\\alpha=0,2$", tex)
        self.assertIn("\\textbf{15,50}", tex)
        self.assertEqual(sample["alpha"], "0.2")
        self.assertEqual(sample["mean"], "15.50")

    def test_build_all_emits_five_tables(self):
        self.assertEqual(tables.build_all([row("G", "greedy", "", "16")]).count("\\begin{table}[H]"), 5)


if __name__ == "__main__":
    unittest.main()
