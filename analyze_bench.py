"""Turns the CSV produced by bench.cpp into Markdown tables for the README."""

import argparse
import csv
import statistics
from collections import defaultdict


def load(path):
    rows = []
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            rows.append({
                "pos": int(row["pos_id"]),
                "ply": int(row["ply"]),
                "algo": row["algo"],
                "depth": int(row["depth"]),
                "nodes": int(row["nodes"]),
                "ms": float(row["time_ms"]),
            })
    if not rows:
        raise SystemExit(f"{path}: no data")
    return rows


def group(rows, algo):
    """depth -> list of rows for one algorithm."""
    by_depth = defaultdict(list)
    for r in rows:
        if r["algo"] == algo:
            by_depth[r["depth"]].append(r)
    return by_depth


def fmt_int(n):
    return f"{n:,}".replace(",", " ")


def fmt_ms(ms):
    return f"{ms:.3f}" if ms < 1 else f"{ms:,.1f}".replace(",", " ")


def node_savings_table(ab, mm):
    """Nodes visited by both algorithms on the same positions, summed over positions."""
    lines = [
        "| Depth | Minimax nodes | Alpha-beta nodes | Nodes saved | Minimax b_eff | Alpha-beta b_eff |",
        "|---:|---:|---:|---:|---:|---:|",
    ]
    prev_mm = prev_ab = None
    for d in sorted(mm):
        n_mm = sum(r["nodes"] for r in mm[d])
        n_ab = sum(r["nodes"] for r in ab.get(d, []))
        saved = 1 - n_ab / n_mm
        b_mm = f"{n_mm / prev_mm:.1f}" if prev_mm else "–"
        b_ab = f"{n_ab / prev_ab:.1f}" if prev_ab else "–"
        lines.append(f"| {d} | {fmt_int(n_mm)} | {fmt_int(n_ab)} | {saved:.1%} | {b_mm} | {b_ab} |")
        prev_mm, prev_ab = n_mm, n_ab
    return "\n".join(lines)


def speed_table(ab):
    """Alpha-beta throughput and time per move at every depth."""
    lines = [
        "| Depth | Nodes (all positions) | Nodes/s | Median time per move [ms] | Max time per move [ms] |",
        "|---:|---:|---:|---:|---:|",
    ]
    for d in sorted(ab):
        nodes = sum(r["nodes"] for r in ab[d])
        seconds = sum(r["ms"] for r in ab[d]) / 1000
        nps = nodes / seconds if seconds > 0 else float("nan")
        times = [r["ms"] for r in ab[d]]
        lines.append(
            f"| {d} | {fmt_int(nodes)} | {nps / 1e6:.1f} M | "
            f"{fmt_ms(statistics.median(times))} | {fmt_ms(max(times))} |"
        )
    return "\n".join(lines)


def phase_table(ab):
    """Time per move at the deepest alpha-beta depth, split by game phase (ply)."""
    depth = max(ab)
    by_ply = defaultdict(list)
    for r in ab[depth]:
        by_ply[r["ply"]].append(r)

    lines = [
        f"| Ply | Positions | Median nodes | Median time per move [ms] | Max time per move [ms] |",
        "|---:|---:|---:|---:|---:|",
    ]
    for ply in sorted(by_ply):
        rs = by_ply[ply]
        lines.append(
            f"| {ply} | {len(rs)} | {fmt_int(round(statistics.median(r['nodes'] for r in rs)))} | "
            f"{fmt_ms(statistics.median(r['ms'] for r in rs))} | {fmt_ms(max(r['ms'] for r in rs))} |"
        )
    return depth, "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("csv", nargs="?", default="results.csv")
    args = parser.parse_args()

    rows = load(args.csv)
    ab, mm = group(rows, "alphabeta"), group(rows, "minimax")
    positions = len({r["pos"] for r in rows})

    print(f"Positions: {positions}\n")
    if mm:
        print("### Alpha-beta vs minimax\n")
        print(node_savings_table(ab, mm))
        print("\nb_eff = nodes at depth d / nodes at depth d-1 (effective branching factor).\n")
    print("### Alpha-beta speed\n")
    print(speed_table(ab))
    depth, table = phase_table(ab)
    print(f"\n### Time per move at depth {depth} by game phase\n")
    print(table)


if __name__ == "__main__":
    main()