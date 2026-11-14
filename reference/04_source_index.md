# 元教材を目的別に探す

全て `../course_source/` 以下。ファイル名を手元のエディタで開く。コードは教材の写しで、試験問題の変更許可範囲とは別。

| やりたいこと | 参照先 | 見る点 |
|---|---|---|
| 既存クラスの契約を読む | `sudoku/include/sudoku/cell.h`, `grid.h` | フィールド、公開メソッド、TODO |
| 候補の追加・削除、隣接セル | `sudoku/src/cell.cpp` | `init` と未実装4関数の周囲 |
| 再帰・バックトラック | `sudoku/src/grid.cpp` | `solveNextCell` の終了条件と候補ループ |
| 点・座標・境界判定 | `maze/include/point.h`, `maze/include/maze.h` | `x,y`、`isFree` |
| 隣接点生成 | `maze/src/solve_cell.cpp` | `Position::neighboors` のTODO |
| A* の呼び出し契約 | `maze/include/a_star.h` | `neighboors`, `h`, `distToPrevious` の使われ方 |
| 手を進めて取り消す | `open_projects_solutions/sticks/sticks_config.h` | `MakeMove`, `CancelMove` |
| 空き手を列挙する | `open_projects_solutions/alpha_beta/tictactoe_config.h`, `four_in_a_row_config.h` | `AvailableMoves` |
| 勝敗判定 | 同上 | `Winner`、行・列・斜めの探索 |
| 簡単な入出力 | `open_projects_solutions/basics/rps.cpp`, `find_the_number.cpp` | `std::cin`, `std::cout` |
| vector・アルゴリズム | `lecture_examples/algorithm.cpp`, `lecture_examples/forloop.cpp` | 反復と標準アルゴリズム |
| クラス・参照・ポインタ | `lecture_examples/class.cpp`, `lecture_examples/pointers.cpp` | 宣言と定義、`&`, `*`, `->` |

元教材の `sudoku` と `maze` には外部ライブラリが必要な部分がある。閲覧用としてはそのまま使える。模擬問題01は標準ライブラリだけで動く。
