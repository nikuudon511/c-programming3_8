#!/usr/bin/env python3
"""Find reusable patterns from a game, task, and words, entirely offline."""
from __future__ import annotations

import argparse

from build_finder import COMMON_RANKS, ROOT, BASE, read_rows, scenarios, similar_games


def search(patterns: list[dict[str, str]], games: list[dict[str, str]], game_id: str,
           task: str, terms: list[str], related_only: bool) -> list[tuple[int, dict[str, str], str]]:
    selected = next((game for game in games if game["id"] == game_id), None)
    game_ranks = set(selected["patterns"].split()) if selected else set()
    found = []
    for row in patterns:
        haystack = " ".join((row["title"], row["when"], row["keywords"], row["tasks"])).casefold()
        if not all(term.casefold() in haystack for term in terms):
            continue
        specific_hit = bool(game_id) and row["rank"] in game_ranks
        common_hit = bool(game_id) and row["rank"] in COMMON_RANKS and not specific_hit
        game_hit = not game_id or specific_hit or common_hit
        task_hit = not task or task in row["tasks"].split()
        if related_only and not (game_hit and task_hit):
            continue
        score = (4 if specific_hit else 2 if common_hit else 0) + (6 if task and task_hit else 0)
        reason = "・".join(label for hit, label in ((specific_hit, "題材"), (common_hit, "共通"), (task and task_hit, "処理")) if hit)
        found.append((score, row, reason or "参考"))
    return sorted(found, key=lambda item: (-item[0], int(item[1]["rank"])))


def main() -> None:
    patterns, games = read_rows(), scenarios()
    tasks = sorted({task for row in patterns for task in row["tasks"].split()})
    parser = argparse.ArgumentParser(description="オフラインの汎用パターン検索")
    parser.add_argument("words", nargs="*", help="タイトル・使う場面・キーワード（全語に一致）")
    parser.add_argument("--game", choices=[game["id"] for game in games], default="")
    parser.add_argument("--task", choices=tasks, default="")
    parser.add_argument("--all", action="store_true", help="題材・処理と無関係な項目も表示")
    parser.add_argument("--list", action="store_true", help="題材と処理の選択肢を表示")
    parser.add_argument("--limit", type=int, default=12)
    args = parser.parse_args()
    if args.limit < 1:
        parser.error("--limit must be positive")
    if args.list:
        print("題材:")
        for game in games:
            print(f"  {game['id']:<13} {game['name']}（{game['basis']}）")
        print("処理: " + " / ".join(tasks))
        return
    if args.game:
        selected = next(game for game in games if game["id"] == args.game)
        print(f"{selected['name']} — {selected['basis']}。{selected['note']}")
        print("パターンの重なり率が高い題材: " + similar_games(selected, games))
        print("対応資料: " + (BASE / selected["source"]).resolve().relative_to(ROOT).as_posix())
    found = search(patterns, games, args.game, args.task, args.words, not args.all)
    for score, row, reason in found[:args.limit]:
        print(f"R{row['rank']}  {row['title']}  [{reason}]")
        print(f"  {row['when']}  |  general/entries/{row['file']}#r{row['rank']}")
    print(f"{len(found)}件（表示 {min(args.limit, len(found))}件）。順位は学習上の目安で、出題確率ではありません。")
    if not found:
        print("語句を減らすか --all を付けてください。")


if __name__ == "__main__":
    main()
