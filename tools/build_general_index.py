#!/usr/bin/env python3
"""Generate and validate the ranked, game-independent pattern index."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "general"


def read_rows() -> list[dict[str, str]]:
    with (BASE / "catalog.tsv").open(encoding="utf-8", newline="") as source:
        rows = list(csv.DictReader(source, delimiter="\t"))
    if not rows or len(rows) > 99 or [row["rank"] for row in rows] != [f"{i:02d}" for i in range(1, len(rows) + 1)]:
        raise ValueError("順位は01から欠番・重複なく並べてください")
    for row in rows:
        if not row.get("tasks") or not row["tasks"].split():
            raise ValueError(f"処理タグがありません: R{row['rank']}")
        path = BASE / "entries" / row["file"]
        if not path.is_file() or f'## R{row["rank"]}\n\n**{row["title"]}**' not in path.read_text(encoding="utf-8"):
            raise ValueError(f"辞書本文の見出しが見つかりません: R{row['rank']}")
    return rows


def render(rows: list[dict[str, str]]) -> str:
    lines = ["# 汎用パターン辞書｜優先順位", "",
             "ゲーム固有の答えを覚える前に、初見の関数を**共通の処理**へ分解するための辞書。順位は過去問の出題確率ではなく、同梱ラボをまたぐ転用範囲と短い穴埋めでの使いやすさから付けた**学習上の目安**。実際の問題文・ヘッダー・テストが優先。", "",
             "**試験中:** まず関数の戻り値・引数・`const`・状態を読む → 下の「使う場面」に近い項目へ → コードの形を問題の型と境界に合わせる。構文だけ探すなら[既存のC++辞書](../dictionary/INDEX.md)。", "",
             "**試験中の絞り込み:** [題材・処理・語句で検索する画面](FINDER.html)。ブラウザがない場合は `python3 tools/lookup.py --list` で選択肢を表示し、例として `python3 tools/lookup.py --game maze --task 近傍`。", "",
             "[7つの大きな関数の形](../reference/08_general_patterns.md) · [機能から実装への手順](../patterns/WORKFLOW.md) · [検索付きポータル](../00_PORTAL.html)", ""]
    previous = ""
    for row in rows:
        if row["tier"] != previous:
            previous = row["tier"]
            lines += [f"## {previous}", "", "| 順位 | 使う場面 | パターン |", "|---:|---|---|"]
        lines.append(f'| {int(row["rank"])} | {row["when"]} | [R{row["rank"]} {row["title"]}](entries/{row["file"]}#r{row["rank"]}) |')
        next_row = rows[int(row["rank"])] if int(row["rank"]) < len(rows) else None
        if next_row is None or next_row["tier"] != previous:
            lines.append("")
    lines += ["## 学び方", "", "1. 上位8項目を見て、各処理を自分の言葉で説明する。", "2. 同じ形を別の題材で1回ずつ書く。例: 迷路の隣接点を集める → 棒取りの合法手を集める。", "3. 自分が止まった項目だけを辞書で引く。後半の項目は必要になったときに読む。", ""]
    return "\n".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    body = render(read_rows())
    target = BASE / "INDEX.md"
    if args.check:
        if not target.is_file() or target.read_text(encoding="utf-8") != body:
            raise SystemExit("汎用パターン索引を再生成してください: python3 tools/build_general_index.py")
    else:
        target.write_text(body, encoding="utf-8")
    print(f"汎用パターン辞書 OK: {len(read_rows())}項目")


if __name__ == "__main__":
    main()
