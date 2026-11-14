#!/usr/bin/env python3
"""Build a local-file-only scenario and task finder for the ranked pattern dictionary."""
from __future__ import annotations

import argparse
import csv
import html
from pathlib import Path

from build_general_index import read_rows

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "general"
COMMON_RANKS = {"17", "18", "19", "23"}  # 題材を問わない構文・調査


def scenarios() -> list[dict[str, str]]:
    with (BASE / "scenarios.tsv").open(encoding="utf-8", newline="") as source:
        rows = list(csv.DictReader(source, delimiter="\t"))
    ranks = {row["rank"] for row in read_rows()}
    if len({row["id"] for row in rows}) != len(rows):
        raise ValueError("ゲームIDが重複しています")
    for row in rows:
        if not set(row["patterns"].split()) <= ranks:
            raise ValueError(f"未定義のパターン順位: {row['id']}")
        if not (BASE / row["source"]).is_file():
            raise ValueError(f"ラボへのリンクがありません: {row['source']}")
    return rows


def similar_games(selected: dict[str, str], games: list[dict[str, str]]) -> str:
    own = set(selected["patterns"].split())
    ranked = []
    for other in games:
        if other["id"] == selected["id"]:
            continue
        theirs = set(other["patterns"].split())
        shared = len(own & theirs)
        ranked.append((shared / len(own | theirs), shared, other["name"]))
    ranked.sort(key=lambda item: (-item[0], -item[1], item[2]))
    return "、".join(f"{name}（{overlap:.0%}・共通{shared}項目）" for overlap, shared, name in ranked[:3])


def render(patterns: list[dict[str, str]], games: list[dict[str, str]]) -> str:
    task_names = sorted({task for row in patterns for task in row["tasks"].split()})
    parts = ['<!doctype html>', '<html lang="ja"><head><meta charset="utf-8">',
             '<meta name="viewport" content="width=device-width,initial-scale=1">',
             '<title>オフライン索引｜汎用パターン</title>',
             '<link rel="stylesheet" href="../portal/style.css">',
             '<link rel="stylesheet" href="finder.css"></head><body>',
             '<header class="top"><div class="wrap"><p class="eyebrow">C++実技試験・完全オフライン</p>',
             '<h1>関数の形を探す</h1><p>ゲームの特徴、TODOの処理、語句で絞る。結果は関連度または学習順位で並べ替え。</p>',
             '<a class="fallback" href="INDEX.md">ブラウザなし：順位索引</a></div></header>',
             '<main class="wrap"><section class="finder filters" aria-label="条件">',
             '<div class="control"><label for="game">ゲーム・題材</label><select id="game"><option value="">指定しない</option>']
    for row in games:
        parts.append(f'<option value="{html.escape(row["id"], quote=True)}" data-basis="{html.escape(row["basis"], quote=True)}" data-note="{html.escape(row["note"], quote=True)}" data-source="{html.escape(row["source"], quote=True)}" data-similar="{html.escape(similar_games(row, games), quote=True)}">{html.escape(row["name"])}</option>')
    parts += ['</select></div><div class="control"><label for="task">TODOの処理</label>',
              '<select id="task"><option value="">指定しない</option>']
    for name in task_names:
        parts.append(f'<option value="{html.escape(name, quote=True)}">{html.escape(name)}</option>')
    parts += ['</select></div><div class="control wide"><label for="query">語句</label>',
              '<input id="query" type="search" autocomplete="off" placeholder="例: vector / 近傍 / 戻り値 / undo"></div>',
              '<div class="control"><label for="sort">並べ順</label><select id="sort">',
              '<option value="related">関連度順</option><option value="rank">学習順位順</option></select></div>',
              '<label class="toggle"><input id="only" type="checkbox" checked> 選んだ条件に関係する項目だけ</label>',
              '<p id="game-note" class="game-note" hidden></p>',
              '<p id="status" role="status">24項目を学習順位で表示。条件を選ぶと絞り込めます。</p></section>',
              '<p class="disclaimer">この関連度は教材・練習問題との<strong>構造の近さ</strong>を示す手作業の対応表。題材の「重なり率」は対応するパターン番号の共通数÷全種類数。出題確率や正解の保証ではありません。実際の問題文、ヘッダー、テストを優先してください。</p>',
              '<section class="section"><div class="sectionhead"><h2>該当する関数の形</h2><span id="count">24件</span></div>',
              '<div id="results" class="result-list">']
    for row in patterns:
        game_ids = [game["id"] for game in games if row["rank"] in game["patterns"].split()]
        terms = " ".join((row["title"], row["when"], row["keywords"], row["tasks"])).casefold()
        href = f'entries/{row["file"]}#r{row["rank"]}'
        parts.append(f'<article class="result" data-rank="{row["rank"]}" data-tasks="{html.escape(row["tasks"], quote=True)}" data-games="{html.escape(" ".join(game_ids), quote=True)}" data-common="{str(row["rank"] in COMMON_RANKS).lower()}" data-search="{html.escape(terms, quote=True)}">'
                     f'<div><span class="rank">R{row["rank"]}</span><span class="match" hidden></span></div>'
                     f'<h3><a href="{html.escape(href, quote=True)}">{html.escape(row["title"])}</a></h3>'
                     f'<p>{html.escape(row["when"])}</p><small>{html.escape("・".join(row["tasks"].split()))}</small></article>')
    parts += ['</div></section><p class="foot">Qt Creator・KateではMarkdown本文も開けます。ターミナルなら ',
              '<code>python3 tools/lookup.py --game maze --task 近傍</code>（exam_usb内で実行）。',
              '<a href="../SEARCH.md">全文検索の案内</a></p></main>',
              '<script src="finder.js"></script></body></html>']
    return "\n".join(parts) + "\n"


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    body = render(read_rows(), scenarios())
    target = BASE / "FINDER.html"
    if args.check:
        if not target.is_file() or target.read_text(encoding="utf-8") != body:
            raise SystemExit("検索画面を再生成してください: python3 tools/build_finder.py")
    else:
        target.write_text(body, encoding="utf-8")
    print("オフライン検索画面 OK")


if __name__ == "__main__":
    main()
