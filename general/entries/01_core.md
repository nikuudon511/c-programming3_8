# 汎用パターン辞書｜最優先 01–08

コード中の `allowed` や `inspectAround` などは説明用の関数名。実際のヘッダーにある関数と型へ置き換える。

[順位一覧](../INDEX.md) · [次の8項目](02_implementation.md)

## R01

**ヘッダーから関数の契約を抜く**

**使う場面:** TODOを見ても何を実装するか分からない。

```cpp
std::vector<Coord> Solver::neighbors(Coord center) const;
// 戻り値: Coord の集合 / 入力: center / const: Solver の状態を変更しない
```

`private` のメンバー、呼び出し元、テストで「何を読めるか」「空なら何を返すか」「順序」を補う。戻り値の型は答えの**形式**で、答えの変数自体は関数内で作る。[ヘッダー読解](../../reference/01_header_reading.md)・[迷路の実例](../../labs/02_maze.md)。

## R02

**失敗条件を先に返す**

**使う場面:** 不正入力・二度目の操作では状態を変えない。

```cpp
if (!inBounds(row, col)) return false;
if (alreadyUsed(row, col)) return false;
apply(row, col);
return true;
```

配列を読む前に境界を検査する。失敗分岐の後にだけ更新を置けば、不正操作が状態を壊しにくい。[戦艦の練習](../../practice/04_battleship/README.md)・[棒取りの練習](../../practice/02_sticks/README.md)。

## R03

**結果を作って集めて返す**

**使う場面:** 条件に合う値を複数返す。戻り値が `vector<T>` や結果用struct。

```cpp
std::vector<int> result;
for (int i = 0; i < limit; ++i) {
    if (allowed(i)) result.push_back(i);
}
return result;
```

結果は**関数全体のループより前**に作る。0件なら空の結果を返せる。`push_back` する値の型と順番はヘッダー・仕様に合わせる。[迷路の近傍](../../labs/02_maze.md)・[vector辞書](../../dictionary/entries/01_vector.md#v25)。

## R04

**カウンタの初期化位置を決める**

**使う場面:** 総数、各行、各勝ち筋、各数字マスの周囲を数える。

```cpp
for (const auto& group : groups) {
    int count = 0;                 // groupが変わるたびに0
    for (const auto& item : group)
        if (matches(item)) ++count;
    if (count == required) return true;
}
return false;
```

「何ごとに数え直すか」を日本語で決めて、そのループの**直後**に初期化する。内側の要素ループ内で `count = 0` にすると毎回消える。[三目並べ](../../patterns/01_tictactoe.cpp)・[地雷推論](../../practice/07_minesweeper_ai/README.md)。

## R05

**配列・盤面を走査する**

**使う場面:** 全要素・全マスを確認する。

```cpp
for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < cols; ++col) {
        inspect(board[row][col]);
    }
}
```

`row` と `col` の境界を別々に決める。`board[row][col]` が有効である保証を先に確認する。`x,y` の順とは限らない。[盤面辞書](../../dictionary/entries/03_grid.md#g02)・[迷路](../../labs/02_maze.md)。

## R06

**真偽を早期に判定する**

**使う場面:** 「一つでもある」「すべてそうだ」を返す。

```cpp
for (const auto& item : items) {
    if (matches(item)) return true; // 一つでも
}
return false;
```

「すべて」なら反例で `return false`、最後に `return true`。`return` は内側ループだけでなく**関数全体**を終了する。空の入力に対する結果は仕様で確認する。[辞書 any_of/all_of](../../dictionary/entries/02_algorithm.md#a03)・[終了判定](../../labs/03_board_games.md)。

## R07

**状態更新を1回だけ行う**

**使う場面:** 成功すると盤面・残数・手番など複数の状態が変わる。

```cpp
if (!valid(move)) return false;
board[move] = currentPlayer;
history.push_back(move);
currentPlayer = 3 - currentPlayer; // プレイヤーが1と2のとき
return true;
```

先に変更対象を一覧にし、成功分岐でのみ更新する。途中で `return` すると一部だけ変更された状態にならないか確認する。[三目並べのラボ](../../labs/03_board_games.md)・[棒取り](../../patterns/02_sticks_undo.cpp)。

## R08

**全体結果と局所変数を分ける**

**使う場面:** 複数の数字マスなどから、結論を一つの結果へ集める。

```cpp
Deduction result;                  // 関数全体の答え
for (Coord clue : clues) {
    int flags = 0;                 // このclueだけの数
    std::vector<Coord> unopened;   // このclueだけの候補
    inspectAround(clue, flags, unopened);
    appendConclusions(result, flags, unopened);
}
return result;
```

`result` はループをまたいで残す。`flags` と `unopened` は次の数字マスで初期化し直す。関数名は形を示す仮名で、実際にはヘッダーのAPIに合わせる。[地雷推論の練習](../../practice/07_minesweeper_ai/README.md)・[共通形の説明](../../reference/08_general_patterns.md)。
