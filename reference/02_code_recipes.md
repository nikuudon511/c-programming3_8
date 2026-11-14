# よく使う短いコード

試験では型・添字・境界を元のヘッダーに合わせる。下記は形を思い出すための例。

## vectorに条件付きで追加

```cpp
std::vector<int> result;
for (int value = 1; value <= 9; ++value) {
    if (allowed(value)) result.push_back(value);
}
return result;
```

## vectorに値があるか

```cpp
#include <algorithm>
bool found = std::find(values.begin(), values.end(), target) != values.end();
```

## vectorから値を1個削除

```cpp
auto it = std::find(values.begin(), values.end(), target);
if (it != values.end()) values.erase(it);
```

`erase` 後、その `it` を再利用しない。

## 配列・vectorの全要素を調べる

```cpp
for (const auto& item : items) {
    if (item == target) return true;
}
return false;
```

`return` は現在の関数を即座に終了する。二重ループ内でも関数全体から戻る。

## 全件が条件を満たすか

```cpp
#include <algorithm>
bool all_done = std::all_of(items.begin(), items.end(),
    [](const auto& item) { return item.done(); });
```

1件でも満たせばよい場合は `std::any_of`。空の範囲に対する `all_of` は `true`。

## 2次元配列の走査

```cpp
for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < cols; ++col) {
        use(board[row][col]);
    }
}
```

`board[row][col]` と `x,y` は同じ順とは限らない。ヘッダーと呼び出し側を確認する。

## 配列を連番で初期化

```cpp
#include <numeric>
std::vector<int> digits(9);
std::iota(digits.begin(), digits.end(), 1);  // 1,2,...,9
```

## 範囲外を避けて隣接点を作る

```cpp
const int dx[4] = {1, -1, 0, 0};
const int dy[4] = {0, 0, 1, -1};
for (int i = 0; i < 4; ++i) {
    int nx = x + dx[i], ny = y + dy[i];
    if (isFree(nx, ny)) result.emplace_back(nx, ny);
}
```

`isFree` 自体が範囲外を処理する場合に使える。そうでなければ先に境界チェックをする。

## 手を進め、失敗時に戻す（バックトラック）

```cpp
for (auto move : availableMoves()) {
    makeMove(move);
    if (solveNext()) return true;
    cancelMove(move);
}
return false;
```

成功時に状態を残すかも仕様次第。`makeMove` と `cancelMove` の順番・引数を揃える。

## 最小値を持つ要素を選ぶ

```cpp
auto it = std::min_element(items.begin(), items.end(),
    [](const auto& a, const auto& b) { return a.score() < b.score(); });
if (it != items.end()) use(*it);
```

空の範囲では `it == items.end()`。比較関数は「左が右より前か」を返す。

## スタックの最後を戻す

```cpp
if (!history.empty()) {
    auto last = history.back();
    history.pop_back();
    // last を使って盤面や手番も元に戻す
}
```

## enumやプレイヤー番号の切替

```cpp
int next_player = 3 - current_player;  // 1 と 2 の場合だけ
```

## 参照とポインタ

```cpp
for (auto& item : items) item.set(1);  // 元の要素を変更
for (auto* neighbor : neighbors) neighbor->prune(1);  // ポインタ経由
```

`auto item` はコピー。元の要素を変更したいなら `auto&`。ポインタのメンバーへは `->`。

## クラスのメソッド定義

```cpp
// game.h:  int winner() const;
// game.cpp:
int Game::winner() const {
    return 0;
}
```

戻り値、クラス名、引数、末尾の `const` を宣言と一致させる。

## 必要なヘッダー

`std::vector` → `<vector>`、`std::array` → `<array>`、`std::find`/`std::all_of` → `<algorithm>`、`std::cout` → `<iostream>`、`std::min` → `<algorithm>`、`std::optional` → `<optional>`（C++17）。
