# C++のエラー文から確認箇所へ進む

コンパイラの全文を一度に直そうとせず、**最初のエラー**と、その行の関数宣言を照合する。表示文はコンパイラで少し変わるので、下表は目印になる語句を示す。

| エラー文に出る語句 | よくある原因 | 最初の確認 |
|---|---|---|
| `expected ';'` | 文末の `;`、前の行の括弧・波括弧 | 表示行と**その直前の行**を読む |
| `not declared in this scope` | 名前の誤字、スコープ、宣言・include不足 | ヘッダーの名前と綴りを比べる |
| `no matching function for call` | 引数の数・型・順番が違う | 宣言と呼び出しを並べる |
| `passing 'const ...' as 'this'` / `discards qualifiers` | `const` な対象から非`const`メソッドを呼ぶ | 宣言末尾の `const` を確認 |
| `invalid conversion` / `cannot convert` | `Point` と `Position`、`int` と `enum class` など型違い | 戻り値・引数の型を追う |
| `no member named ...` | メンバー名の誤字、別の型を見ている | `.` の左側の型を確認 |
| `expected primary-expression` | 式の途中に文法ミス | エラー行の括弧・カンマ・演算子 |
| `redefinition` / `multiple definition` | 同じ関数本体を2か所に書いた | 宣言だけか定義もあるか確認 |
| `undefined reference to Game::...` | 宣言はあるが定義がない、対象 `.cpp` がビルドにない | 関数名・引数・`const`・CMakeのソース一覧 |
| `undefined reference to main` | 実行ファイルに `main` がない | 正しいターゲットをビルドしたか |
| `Segmentation fault` | 添字・ポインタ・無効な参照 | 配列境界、空vector、`data()+...` |
| `Assertion ... failed` / `SIGABRT` | テストの期待値と実際の結果が違う | 失敗した `assert`、その前の状態更新 |

## 実例1: 宣言と定義の `const` が違う

```cpp
// game.h
std::vector<int> availableMoves() const;

// game.cpp の誤り
std::vector<int> Game::availableMoves() { /* ... */ }
```

末尾の `const` も関数の契約の一部。定義を `Game::availableMoves() const` と合わせる。[模擬01の宣言](../practice/01_line_three/game.h) `:15`。

## 実例2: `assert` の停止行は「原因の行」と限らない

[模擬04のテスト](../practice/04_battleship/test.cpp) `:14–20` では、最初の射撃、再射撃、残数確認が連続する。`remaining()==1` の検査で止まっても、原因はその**前の** `fire()` で残数を二重に減らした可能性がある。

```text
テストの停止行 → その直前に呼んだ関数 → 入力 → 変更前状態 → 変更後状態
```

Qt Creator のデバッガでは、検査の直前にブレークポイントを置き、`board_` と `remaining_` を見る。`assert` が失敗して `SIGABRT` が表示されても、ブレークポイントが原因とは限らない。[デバッグの基本](03_build_debug.md)も参照。

## 実例3: コンパイルは成功するのに境界で落ちる

```cpp
if (row >= 0 && row < 4 && col >= 0 && col < 4) {
    // ここで初めて board_[row][col] を読む
}
```

4×4の盤面なら有効添字は0～3。`row > 0` では0行を除外し、`row < 5` では4行を通してしまう。`std::array::at` は範囲外で例外を投げるが、`[]` は検査しない。[模擬04の型](../practice/04_battleship/game.h) `:11`。

## 3分の切り分け手順

1. **ビルド失敗:** 最初のエラーを一つ読む。`file:line:column` を開き、ヘッダーの宣言と比較。
2. **実行失敗:** 最初に落ちた `assert` の期待値を読む。関数に入る前後の状態を一つだけ表示またはデバッガで見る。
3. **境界だけ失敗:** 0、最後の有効添字、最初の無効添字、負数を並べて試す。
4. 修正したら**再ビルド**して同じ実行ファイルを走らせる。古いバイナリに注意。
