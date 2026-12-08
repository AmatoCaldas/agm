"""Testes do agregador. Dados SINTETICOS, so para checar as contas; nao sao
resultados experimentais e nao devem ir para o relatorio.

Rodar: python3 -m unittest discover -s tests -p 'test_aggregate.py'
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "scripts"))
import aggregate as agg  # noqa: E402


def rows(instance, algo, alpha, values, secs=None, seeds=None, verified="1"):
    secs = secs or [1.0] * len(values)
    seeds = seeds or [str(101 + i) for i in range(len(values))]
    return [{"instance": instance, "algo": algo, "alpha": alpha, "iterations": "30",
             "block": "", "seed": s, "best_leaves": str(v), "seconds": str(t),
             "verified": verified}
            for v, t, s in zip(values, secs, seeds)]


class AggregateTest(unittest.TestCase):
    MAX = {"G": 20}

    def test_manual_example(self):
        # Conta a mao: valores 18,19,20,17,18,19,18,20,19,18
        #   best = 20; soma = 186; mean = 18.6
        #   dev_best = 100*(20-20)/20 = 0.00
        #   dev_mean = 100*(20-18.6)/20 = 7.00
        #   tempo: 0.5..1.4 => soma 9.5 => media 0.95
        values = [18, 19, 20, 17, 18, 19, 18, 20, 19, 18]
        secs = [0.5 + 0.1 * i for i in range(10)]
        summary, problems = agg.aggregate(rows("data/G.txt", "random", "0.2", values, secs),
                                          self.MAX, 10)
        self.assertEqual(problems, [])
        r = summary[0]
        self.assertEqual((r["instance"], r["best"], r["mean"]), ("G", 20, "18.60"))
        self.assertEqual((r["dev_best_pct"], r["dev_mean_pct"]), ("0.00", "7.00"))
        self.assertEqual(r["mean_seconds"], "0.9500")
        self.assertEqual(r["best_seed"], "103")  # primeira execucao que deu 20

    def test_second_manual_example(self):
        # valores todos 15 com Max=20: best=15, mean=15, desvios = 25.00
        summary, _ = agg.aggregate(rows("G", "greedy", "", [15] * 10), self.MAX, 10)
        self.assertEqual((summary[0]["dev_best_pct"], summary[0]["dev_mean_pct"]),
                         ("25.00", "25.00"))

    def test_negative_deviation_flagged(self):
        summary, _ = agg.aggregate(rows("G", "random", "0.5", [21] + [19] * 9), self.MAX, 10)
        self.assertEqual(summary[0]["dev_best_pct"], "-5.00")
        self.assertEqual(summary[0]["flag"], "AUDITAR")

    def test_rejects_wrong_run_count(self):
        summary, problems = agg.aggregate(rows("G", "random", "0.2", [18] * 9), self.MAX, 10)
        self.assertEqual(summary, [])
        self.assertIn("9 execucoes", problems[0][1][0])

    def test_rejects_repeated_seed(self):
        summary, problems = agg.aggregate(
            rows("G", "random", "0.2", [18] * 10, seeds=["7"] * 10), self.MAX, 10)
        self.assertEqual(summary, [])
        self.assertIn("sementes repetidas", problems[0][1])

    def test_rejects_unverified_and_missing_max(self):
        bad = rows("G", "random", "0.2", [18] * 10, verified="0")
        bad += rows("H", "random", "0.2", [18] * 10)
        summary, problems = agg.aggregate(bad, self.MAX, 10)
        self.assertEqual(summary, [])
        messages = " | ".join("; ".join(p) for _, p in problems)
        self.assertIn("nao verificadas", messages)
        self.assertIn("sem Max", messages)

    def test_configs_not_mixed(self):
        data = rows("G", "random", "0.2", [18] * 10) + rows("G", "random", "0.5", [19] * 10)
        summary, problems = agg.aggregate(data, self.MAX, 10)
        self.assertEqual(problems, [])
        self.assertEqual([r["alpha"] for r in summary], ["0.2", "0.5"])


if __name__ == "__main__":
    unittest.main()
