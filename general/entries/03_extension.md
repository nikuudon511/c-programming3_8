# 汎用パターン辞書｜発展 17–24

コード中の `complete` や `candidates` などは説明用の関数名。実際のヘッダーにある関数と型へ置き換える。

[順位一覧](../INDEX.md) · [最優先](01_core.md) · [高頻度](02_implementation.md)

## R17

**コピー・参照・const参照を選ぶ**

**使う場面:** 関数へ大きな値を渡す、元の要素を書き換える。

```cpp
void read(const std::vector<int>& values); // コピーせず読む
void change(std::vector<int>& values);     // 元を変更
for (auto& cell : cells) cell.clear();     // 元の各要素を変更
```

`auto cell` はコピー。元を変えたいなら `auto&`。値を保存して元の変化から独立させたいならコピーが適切。[数独のセル](../../labs/01_sudoku.md)・[参照辞書](../../dictionary/entries/06_cpp_core.md#c04)。

## R18

**constメソッドの読み取りを保つ**

**使う場面:** 宣言の末尾が `const`。

```cpp
int Game::countOpen() const {
    int count = 0;
    for (const auto& cell : board_) if (cell.isOpen()) ++count;
    return count;
}
```

戻り値は計算してよいが、通常はオブジェクトのメンバーを変更できない。ローカル変数 `count` は変更できる。`const` を定義側で落とすと宣言と一致しない。[ヘッダー読解](../../reference/01_header_reading.md)・[const辞書](../../dictionary/entries/06_cpp_core.md#c03)。

## R19

**標準アルゴリズムに置き換える**

**使う場面:** 全件判定や検索を短く書きたい。

```cpp
bool exists = std::find(items.begin(), items.end(), target) != items.end();
bool all = std::all_of(items.begin(), items.end(), pred);
```

`<algorithm>` が必要。`find` は同値比較、`all_of` は述語を使う。空範囲の `all_of` は `true` なので仕様を確認。意味が見えにくくなる複雑なラムダは普通のループでよい。[アルゴリズム辞書](../../dictionary/entries/02_algorithm.md)・[数独の選択](../../labs/01_sudoku.md)。

## R20

**要素を安全に削除する**

**使う場面:** `vector` から最初の一致だけを消す。

```cpp
auto it = std::find(values.begin(), values.end(), target);
if (it != values.end()) values.erase(it);
```

`erase` 後にその `it` を再利用しない。全一致を削除する場合は別の形が必要。走査中の削除なら返ってきた iterator で次を続ける。[vector辞書](../../dictionary/entries/01_vector.md#v13)・[数独の候補](../../labs/01_sudoku.md)。

## R21

**再帰の終了条件を先に置く**

**使う場面:** 次の候補を試し続ける探索。

```cpp
bool solve() {
    if (complete()) return true;
    for (auto move : candidates()) {
        if (!valid(move)) continue;
        // この手を試し、失敗したら戻す
    }
    return false;
}
```

終了条件が無いと止まらない。各再帰で問題が小さくなるか確認する。戻り値が失敗か成功かで、復元位置が変わる。[数独](../../labs/01_sudoku.md)・[AI](../../labs/03_board_games.md)。

## R22

**仮更新と復元を対にする**

**使う場面:** 複数の候補を同じ初期状態から比較する。

```cpp
for (auto move : candidates()) {
    makeMove(move);
    int score = evaluate();
    cancelMove(move);         // 次の候補の前に戻す
    if (score > bestScore) { bestScore = score; bestMove = move; }
}
```

`makeMove` が失敗し得るなら成功確認が必要。早期 `return` や例外があると復元漏れが起きやすい。履歴・手番・盤面すべてが元に戻るか確認する。[AIサンプル](../../patterns/07_ai_try_undo.cpp)・[数独](../../labs/01_sudoku.md)。

## R23

**最初の失敗した検査から逆算する**

**使う場面:** `assert`・`SIGABRT`・テスト失敗。

```cpp
assert(game.remaining() == 2);
// 失敗時: この行が「期待値」。直前の操作を順に追う。
```

停止した行は**期待した状態を検査した場所**。原因はその前の範囲判定・更新・戻し忘れの場合がある。最初の失敗だけを追い、入力・前状態・後状態・期待値を表にする。[デバッグ手順](../../reference/03_build_debug.md)・[確認例](../../reference/07_test_cases.md)。

## R24

**結果の順序を保証する**

**使う場面:** 昇順、行優先、決まった方向順を要求される。

```cpp
for (int i = 0; i < limit; ++i)
    if (allowed(i)) result.push_back(i); // 追加順が昇順
```

順序はデータを集める**走査順**で決まる場合が多い。後から `sort` すると、仕様の方向順や安定した順番を壊すことがある。`vector` は追加順を保つ。[三目並べ](../../practice/01_line_three/README.md)・[並べ替え辞書](../../dictionary/entries/01_vector.md#v21)。
