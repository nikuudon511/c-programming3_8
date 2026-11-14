# 過去ラボの読み方と索引

各ページは **仕様・状態・読む順番・穴埋めで問われやすい箇所・構文** をまとめた。同梱ソースは `../course_source/`。行番号はこのコピーに対応する。

TODOから実装を導く読み方は [TODO解読ガイド](../reference/05_todo_inference.md)。数独・迷路・ゲームの実例と、課題文まで戻るべき場合を扱う。

ブラウザで読む場合は、元コードと説明を横並びにした [数独の図解](visual/sudoku.html)、[迷路の図解](visual/maze.html)、[盤面ゲームとAIの図解](visual/games.html) が便利。狭い画面では上下に並ぶ。図と実装例もオフラインで開ける。

コード本文を日本語コメント付きで読む場合は [注釈版の索引](../annotated_source/INDEX.md)。原本のコード行は変えていない。

| ラボ | 最初に読む | 主な考え方 |
|---|---|---|
| [数独](01_sudoku.md) | `cell.h` → `cell.cpp` → `grid.cpp` | 候補の削除・復元、再帰探索 |
| [迷路](02_maze.md) | `point.h` → `maze.h` → `solve_cell.cpp` | 座標、境界判定、隣接点 |
| [三目並べ・四目並べ・AI](03_board_games.md) | 各 `*_config.h` → `alpha_beta.h` | 合法手、勝敗、仮手と取消し |
| [棒取り・戦艦](04_sticks_battleship.md) | `sticks_config.h` / `player.h` | 状態更新、履歴、二重操作 |
| [移動ロボット](05_mobile_robot.md) | `robot.h` → `sensor.h` → `robot.cpp` | クラス契約、座標変換、履歴 |
| [難しい構文を読む](06_cpp_reading.md) | 必要な項目を選ぶ | 参照、ラムダ、イテレータ、ポインタ |

## 出題傾向の扱い

元教材の `README.md` は Sudoku と Maze を assessment 用と明記している。四目並べが前回出題されたという情報はユーザーの経験による。**今年の出題内容を示す根拠はない**。以下の「問われやすい」は、教材中の TODO と短い関数の形から作った練習上の推測。

このソースには未実装の TODO が残っている。TODO 本体を完成例として写さず、ヘッダーと課題文で契約を確認する。ゲーム解答例もそのまま試験の仕様とは限らない。

横並びページは `visual/build.py` が同梱ソースからコード部分を取り込んで生成する。元コードを差し替えた場合は `python3 labs/visual/build.py` で更新できる。
