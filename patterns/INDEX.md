# コメント付き・ゲーム別サンプルコード集

辞書は**構文や関数名を探す場所**。ここは**ゲームの挙動から、状態・分岐・使う関数を一続きで読む場所**。各 `.cpp` は自作の短い独立した例で、元ラボのソースを改変したものではない。コメントと末尾の確認例を一緒に読む。

## やりたい挙動から選ぶ

| やりたいこと | サンプル | 実ラボでの対応 |
|---|---|---|
| 空きマスを列挙し、勝者を判定 | [三目並べ](01_tictactoe.cpp) | [TicTacToe](../course_source/open_projects_solutions/alpha_beta/tictactoe_config.h) の `AvailableMoves` / `Winner` |
| 列を選んで下から置き、4方向の勝敗を判定 | [四目並べ](08_four_in_a_row.cpp) | [FourInARow](../course_source/open_projects_solutions/alpha_beta/four_in_a_row_config.h) の合法手・重力・勝敗 |
| 合法手、手番、履歴、undo | [棒取り](02_sticks_undo.cpp) | [Sticks](../course_source/open_projects_solutions/sticks/sticks_config.h) の `MakeMove` / `CancelMove` |
| 範囲外、再射撃、残り数 | [簡易戦艦](03_battleship.cpp) | [Battleship](../course_source/open_projects_solutions/battleship/player.cpp) の `Shoot` |
| `x,y` から上下左右の隣接点 | [迷路](04_maze_neighbors.cpp) | [Maze](../course_source/maze/src/solve_cell.cpp) の `neighboors` |
| 8近傍の地雷数、開封状態 | [マインスイーパー](05_minesweeper.cpp) | 自作の[練習06](../practice/06_minesweeper_basic/README.md) |
| 候補の重複禁止と復元、最小候補の選択 | [数独のセル](06_sudoku_candidates.cpp) | [Sudoku](../course_source/sudoku/include/sudoku/cell.h) の `prune` / `restore`、[grid.cpp](../course_source/sudoku/src/grid.cpp) の `min_element` |
| AIが仮手を試して必ず戻す | [棒取りAI](07_ai_try_undo.cpp) | [alpha_beta](../course_source/open_projects_solutions/alpha_beta/alpha_beta.h) の `MakeMove` / `CancelMove` |

## 最初の読み方

1. [機能から実装へ進むワークフロー](WORKFLOW.md) で「入力・状態・分岐・出力」を紙に書く。
2. 該当サンプルの関数だけ読む。コメントの「なぜこの順か」に注目。
3. `main()` の `assert` で、端・空・二重操作を確認する。
4. 実ラボのヘッダーへ戻り、型と添字の違いを探す。**サンプルをそのまま貼る前に、その問題の仕様へ合わせる。**

## 実行

`exam_usb` フォルダで、例えば:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic patterns/04_maze_neighbors.cpp -o /tmp/maze_example
/tmp/maze_example
```

どのサンプルも単独でコンパイルできる。末尾の `assert` が通れば `OK` を表示する。試験PCで `/tmp` が使えない場合は、ビルド先を許可された作業フォルダに変える。

まとめて確認する場合は `python3 patterns/check_examples.py`。一時フォルダでコンパイルして実行し、資料の原本には書き込まない。

## 対応する辞書

[vector](../dictionary/entries/01_vector.md)、[アルゴリズム](../dictionary/entries/02_algorithm.md)、[盤面](../dictionary/entries/03_grid.md)、[ゲームの共通形](../dictionary/entries/07_game_patterns.md)。
