# 汎用パターン辞書｜高頻度 09–16

コード中の `inside` や `better` などは説明用の関数名。実際のヘッダーにある関数と型へ置き換える。

[順位一覧](../INDEX.md) · [最優先](01_core.md) · [発展](03_extension.md)

## R09

**添字を使う前に境界を確認する**

**使う場面:** 座標や添字を外部から受け取る。

```cpp
if (row < 0 || row >= rows || col < 0 || col >= cols)
    return Result::OutOfBounds;
auto cell = board[row][col];
```

有効範囲は `0 <= row < rows`。`board[row]` を読む前に行を検査する。可変長盤面では空行や行ごとの長さも確認する。[戦艦](../../practice/04_battleship/README.md)・[盤面辞書](../../dictionary/entries/03_grid.md#g03)。

## R10

**隣接候補を生成して選別する**

**使う場面:** 4方向・8方向・斜めなど、中心の周囲を調べる。

```cpp
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};
for (int k = 0; k < 4; ++k) {
    int nr = row + dr[k], nc = col + dc[k];
    if (inside(nr, nc)) result.push_back({nr, nc});
}
```

中心自身を含むか、壁を除くか、順序は仕様を確認する。`inside` が範囲外でも安全か、ヘッダーの実装を見る。[迷路](../../labs/02_maze.md)・[地雷8近傍](../../practice/06_minesweeper_basic/README.md)。

## R11

**存在確認して重複を防ぐ**

**使う場面:** 複数の場所から同じ候補が見つかる。

```cpp
if (std::find(result.begin(), result.end(), cell) == result.end())
    result.push_back(cell);
```

`find` が `end()` なら未登録。独自の `Coord` 型なら `operator==` が必要。`<algorithm>` を使う。[地雷推論](../../practice/07_minesweeper_ai/README.md)・[vector検索](../../dictionary/entries/01_vector.md#v11)。

## R12

**候補の中から最良を選ぶ**

**使う場面:** 最小の候補数、最大の得点などを選ぶ。

```cpp
auto it = std::min_element(items.begin(), items.end(), better);
if (it != items.end()) use(*it); // 空なら選ばない例
```

`better(a,b)` は「aをbより前に置くか」。候補が空なら `*it` を読まない。確定済みを除外する条件も比較関数に必要なら明示する。[数独の最小候補](../../labs/01_sudoku.md)・[min_element辞書](../../dictionary/entries/02_algorithm.md#a07)。

## R13

**変更内容を逆順に戻す**

**使う場面:** 直前の操作を取り消す。

```cpp
if (history.empty()) return false;
int last = history.back();
history.pop_back();
remaining += last;
player = 3 - player;
return true;
```

`back()` の前に空判定。履歴の最後を読む前に `pop_back()` しない。盤面など他に変更したものがあればすべて戻す。[棒取り](../../patterns/02_sticks_undo.cpp)・[数独取消し](../../labs/01_sudoku.md)。

## R14

**空の入力を先に扱う**

**使う場面:** `front/back`、`min_element` の結果、`board[0]` を読む。

```cpp
if (items.empty()) return false;
const auto& last = items.back();
```

空の `vector` に `back()` や `[0]` は使えない。空時の戻り値は関数契約から決める。`min_element` なら返った iterator と `end()` を比較する。[vector辞書](../../dictionary/entries/01_vector.md#v07)・[アルゴリズム辞書](../../dictionary/entries/02_algorithm.md#a16)。

## R15

**状態を分類して列挙値を返す**

**使う場面:** 成功・範囲外・再操作など複数の結果を返す。

```cpp
if (!inside(row, col)) return Result::OutOfBounds;
if (alreadyTried(row, col)) return Result::AlreadyTried;
if (hasTarget(row, col)) return Result::Hit;
return Result::Miss;
```

`enum class` は `Result::Hit` のように型名を付ける。各分岐でどの状態を変えるかは別に整理し、必要な更新を `return` より前に置く。[戦艦の練習](../../practice/04_battleship/README.md)・[enum辞書](../../dictionary/entries/06_cpp_core.md#c07)。

## R16

**成功した操作だけ履歴に残す**

**使う場面:** 後で `undo` や再現をする。

```cpp
if (!valid(move)) return false;
apply(move);
history.push_back(move);
return true;
```

失敗した手を記録すると、`undo` が存在しない変更を戻そうとする。`move` だけで元状態を復元できない場合は、変更前の値も記録する。[棒取り](../../practice/02_sticks/README.md)・[vector末尾操作](../../dictionary/entries/01_vector.md#v06)。
