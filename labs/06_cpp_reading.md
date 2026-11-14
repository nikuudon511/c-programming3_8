# ラボで出る、少し難しいC++の読み方

| 構文 | ラボ実例 | 読み方・注意 |
|---|---|---|
| `const auto& row` | [数独 grid.cpp](../course_source/sudoku/src/grid.cpp) `:10` | 各行をコピーせず読む。変更できない |
| `auto& next_cell{*std::min_element(...)}` | [数独 grid.cpp](../course_source/sudoku/src/grid.cpp) `:72` | `min_element` の戻り値は位置。`*` で要素を取り、`&` で元のセルを参照 |
| `if (auto elem{std::find(...)}; elem != end)` | [数独 cell.h](../course_source/sudoku/include/sudoku/cell.h) `:67–70` | C++17 の if 初期化。見つかったときだけ `erase` |
| `[&cell](const auto& nb) { ... }` | [数独 cell.h](../course_source/sudoku/include/sudoku/cell.h) `:102–103` | `cell` を参照キャプチャして各近傍と比較 |
| `std::iota(begin,end,1)` | [数独 cell.cpp](../course_source/sudoku/src/cell.cpp) `:15–16` | 先に9要素確保し、1～9で埋める |
| `grid.data() + 9*row + col` | [数独 cell.cpp](../course_source/sudoku/src/cell.cpp) `:19–20` | 一次元配列中のセルへのポインタ。範囲を外すと危険 |
| `std::optional<T>` | [迷路 a_star.h](../course_source/maze/include/a_star.h) `:62–66` | 見つからない状態を表せる。値を読む前に有無を確認 |
| `Position(...) : Point(...)` | [迷路 solve_cell.cpp](../course_source/maze/src/solve_cell.cpp) `:12` | 派生クラスのコンストラクタが基底クラスを初期化 |
| `for (auto move : game.AvailableMoves())` | [AI alpha_beta.h](../course_source/open_projects_solutions/alpha_beta/alpha_beta.h) `:49` | 戻り値の候補を順に試す。ループ内の `move` は値コピー |
| `val = -alpha_beta(...)` | [AI alpha_beta.h](../course_source/open_projects_solutions/alpha_beta/alpha_beta.h) `:52` | 相手番の評価を符号反転して自分側の得点に直す |

## 状態を追うときの3つの区別

1. **値コピー / 参照:** `auto x = value` はコピー、`auto& x = value` は元を指す。戻り値がコピーなら、受け側に `&` を付けても元の内部状態にはならない。
2. **空か / 0か:** `vector.empty()` は要素ゼロ、盤面の `0` は空マスを意味することが多い。問題の型と説明で確認。
3. **宣言 / 実装:** ヘッダーの `void cancel();` は「存在する」という契約。中身の動作はソースと課題文で確認。

関連: [辞書のヘッダー一覧](../dictionary/HEADERS.md)、[ヘッダー読解](../reference/01_header_reading.md)。
