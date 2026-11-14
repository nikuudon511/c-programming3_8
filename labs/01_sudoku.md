# 数独：候補を減らし、失敗したら戻す

**コードを横に置いて詳しく読む:** [数独の図解ページ](visual/sudoku.html)。禁止回数、20近傍、再帰の戻り方を図と実装例で説明。

## 仕様の骨格

9×9 の各セルは `digit_`（0なら未確定）、`candidates_`（置ける数字）、`pruned_count_`（その数字が何回禁止されたか）、20個の `neighboors_` を持つ。行・列・3×3ブロックで同じ数字を使えない。根拠: [cell.h](../course_source/sudoku/include/sudoku/cell.h) `:13–29`、[cell.cpp](../course_source/sudoku/src/cell.cpp) `:22–39`。

`Grid` は81セルを `std::array` に保持する。[grid.h](../course_source/sudoku/include/sudoku/grid.h) `:8–24`。盤面の添字は `9*row+col`。[grid.cpp](../course_source/sudoku/src/grid.cpp) `:9–19`。

## 読む順番と問われやすい箇所

| 場所 | 読み取ること | 実装時の確認 |
|---|---|---|
| `cell.h:24–29`, `cell.cpp:45–53` | `prune` / `restore` の契約 | 同じ数字を複数の近傍が禁止しても、1回の解除で早く復活させない |
| `cell.h:76–81`, `cell.cpp:56–64` | `set` / `cancel` が対 | 代入した数字と近傍への変更を戻す順序 |
| `grid.cpp:21–22` | 初期配置から候補を減らす TODO | 与えられた数字の近傍を更新 |
| `grid.cpp:54–60` | 次に調べるセルの比較 | `bestNextCell(a,b)` が真なら `a` がより良い、という意味 |
| `grid.cpp:64–90` | 再帰探索 | 完了判定 → セル選択 → 候補を試す → 失敗時に戻す |

ここでいう「問われやすい」は TODO の位置からの練習上の推測。

## 重要な読み違い

- `candidates()` は `auto` で**コピーを返す**。[cell.h](../course_source/sudoku/include/sudoku/cell.h) `:47`。候補を走査中に元の候補が変わっても、走査する一覧はその時点のコピー。
- `Cell` のコピーコンストラクタは削除されている。[cell.h](../course_source/sudoku/include/sudoku/cell.h) `:35–36`。近傍ポインタを含むため。`auto cell = ...` でコピーしようとせず、変更する対象は `auto&`。
- `std::min_element` はイテレータを返す。[grid.cpp](../course_source/sudoku/src/grid.cpp) `:72` の `*` でセル本体を取り出し、`auto&` で参照している。
- `pruned_count_[digit]` は「何回禁止されたか」。候補vectorの有無だけで復元を判断すると、複数の制約が重なる場合に破綻する。
- `std::all_of` は全セル確認に使われる。[grid.cpp](../course_source/sudoku/src/grid.cpp) `:40,68`。`Cell::isAssigned` は `digit_ != 0` を調べる。

## テストで考える例

1. 未確定セルの初期候補は1～9か。
2. 同じ数字を二つの近傍が置いたとき、片方を取り消しても候補が復活しないか。
3. 候補がなくなった枝から戻ったあと、次の枝が正しい状態から始まるか。
4. 完成盤面で再帰が止まるか。

辞書: [候補から1個消す V13](../dictionary/entries/01_vector.md#v13)、[連番 V29](../dictionary/entries/01_vector.md#v29)、[全件判定 A03](../dictionary/entries/02_algorithm.md#a03)、[最小選択 A07](../dictionary/entries/02_algorithm.md#a07)。
