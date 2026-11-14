# ゲームが変わっても使う「関数の形」

より細かい使い分けは[優先順位付きの汎用パターン辞書](../general/INDEX.md)。このページは全体像を短く確認する入口。

試験中に「題材＋TODOの処理」から探すなら[オフライン絞り込み画面](../general/FINDER.html)。ターミナルでは `python3 tools/lookup.py --list` で候補を確認できる。

覚える単位はゲーム名より、**入力をどう処理して何を返すか**。実装前にヘッダーとテストから、次のどれに近いかを選ぶ。コードは形を示す例であり、値の意味と型は問題ごとに確認する。

| 関数の形 | 戻り値の例 | 先に確認すること | ラボ・練習での例 |
|---|---|---|---|
| 条件に合うものを集める | `vector<T>` | 対象、順番、空の場合 | [迷路の隣接点](../labs/02_maze.md)、[三目並べの合法手](../patterns/01_tictactoe.cpp) |
| 条件に合う数を数える | `int` | 何を1件とするか、数え直す範囲 | [地雷の8近傍](../practice/06_minesweeper_basic/README.md)、[勝ち筋](../patterns/01_tictactoe.cpp) |
| 条件を満たすか判定 | `bool` | 反例が1つで決まるか、空の場合 | [迷路の通行可否](../labs/02_maze.md)、[終了判定](../labs/03_board_games.md) |
| 最初・最良のものを選ぶ | `T` / 参照 / iterator | 候補が0件ならどうするか | [数独の次セル](../labs/01_sudoku.md)、[AIの手](../labs/03_board_games.md) |
| 入力を検証して状態を変える | `bool` / enum | 失敗時に何も変えないか | [戦艦の射撃](../patterns/03_battleship.cpp)、[棒取り](../patterns/02_sticks_undo.cpp) |
| 状態を戻す | `bool` / `void` | 何を変えたか、戻す順番 | [棒取りのundo](../patterns/02_sticks_undo.cpp)、[数独の取消し](../labs/01_sudoku.md) |
| 複数の対象から結論を集約 | struct / `vector<T>` | 重複、矛盾、最後に返す値 | [地雷推論](../practice/07_minesweeper_ai/README.md) |

## 1. 集めて返す

```cpp
std::vector<int> result;              // 戻り値の実体を作る
for (int i = 0; i < limit; ++i) {      // 順番もここで決まる
    if (allowed(i)) result.push_back(i);
}
return result;                          // 0件なら空vector
```

`std::vector<int> f()` の `vector<int>` は**戻り値の型**。関数内に `result` が自動で生まれるわけではない。結果を少しずつ蓄積するなら自分で作る。数を返すなら `int count = 0`、複数の結果なら `Deduction result;` も同じ発想。逆に `return {}` だけで仕様を満たす関数なら変数は不要。

**転用:** 合法手、隣接座標、安全と判明したマス、特定条件のセル。`push_back(i)` なのか `push_back({row,col})` なのかは戻り値の要素型を見る。

## 2. 数える・判定する

```cpp
int count = 0;
for (const auto& item : items) {
    if (matches(item)) ++count;
}
return count;
```

「全体で何個か」ならカウンタは全体のループ前。「各行で何個か」なら**行ループの内側、要素ループの前**で `count = 0`。数える対象が変わるたびに0へ戻す。

```cpp
for (const auto& group : groups) {
    int count = 0;                     // グループごとに数え直す
    for (const auto& item : group) {
        if (matches(item)) ++count;
    }
    if (count == needed) return true;  // そのグループを見終えてから判定
}
return false;
```

「1件でもあるか」なら一致を見つけた時点で `return true`。「全部か」なら反例を見つけた時点で `return false`。空の集合の結果は仕様・テストを確認する。

## 3. 検証してから状態を変える

```cpp
if (!inBounds(row, col)) return Result::OutOfBounds;
if (alreadyDone(row, col)) return Result::AlreadyDone;

// ここから先だけが成功した操作。関連する状態をまとめて更新する。
board[row][col] = newState;
--remaining;
return Result::Success;
```

順番は **範囲 → 現在の状態 → 更新 → 結果**。盤面アクセスより前に範囲判定を置く。失敗時に状態を変えない契約なら、すべての失敗分岐を更新前に置く。`remaining` を減らす条件が別なら、その条件の中でだけ減らす。

## 4. 複数の場所から結論を集める

```cpp
Deduction result;                      // 全マスの結論をここに集める
for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < cols; ++col) {
        if (!isClue(row, col)) continue;
        // このマスの周囲を調べ、結論が出たら result に追加
    }
}
return result;
```

外側の `result` は**関数全体の答え**。一つの数字マスだけで使う `flagCount` や `unopened` は、そのマスを処理する内側で毎回作る。こうすると「全体に残す情報」と「今回だけの計算」を区別できる。重複を避ける必要があるなら、追加直前に既存要素を探す（[addUniqueの形](../dictionary/entries/01_vector.md#v11)）。

## 5. 更新したら、戻す内容を列挙する

```text
変更したもの: 盤面、残数、手番、履歴
戻すもの:   盤面、残数、手番、履歴
```

仮の操作や `undo` は「逆の関数名を呼べばよい」と決めつけず、変更した状態の**全項目**を対応付ける。特に再帰では、次の候補に進む前に元の状態へ戻す。成功時に状態を残すかは、その関数の契約による。

## 初見のTODOへの当てはめ方

1. 戻り値の型から「集める／数える／判定／選択／更新」のどれかを仮決めする。
2. 引数と `private` メンバーで、読む状態と変える状態を分ける。`const` メソッドなら通常は読み取りだけ。
3. テストとREADMEで、空・範囲外・重複・順序・失敗時の状態を確認する。
4. 一番小さい例を手で追い、必要な変数とその有効範囲を決める。
5. 上の形を使って書き、ゲーム固有の条件だけを差し替える。

ゲーム別サンプルは、この共通形が実際にどう使われるかを見る[応用例](../patterns/INDEX.md)。構文を忘れたら[辞書](../dictionary/INDEX.md)で該当操作だけ引く。
