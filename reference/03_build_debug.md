# コンパイルとデバッグ

エラー文の語句から確認箇所を探す表は [エラー文の読み方](06_error_messages.md)。実装後に選ぶ境界例は [最小確認例](07_test_cases.md)。

## まず小さく再現

模擬問題01は、そのディレクトリで次を実行する。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -g game.cpp test.cpp -o test_game
./test_game
```

既存のCMake課題なら通常は次の形。元の `CMakeLists.txt` と課題文を優先する。

```bash
cmake -S . -B build
cmake --build build
```

## エラーの読む順番

1. 最初のエラーを読む。後続は連鎖の可能性がある。
2. `file:line:column` で該当行に移動する。
3. `not declared` は名前・スコープ・include、`no matching function` は引数の数と型、`undefined reference` は宣言はあるが定義・リンクがない可能性を確認。
4. 実行時に落ちる場合は添字、空のvectorへの `back()`、無効なポインタを確認。

## その場で確認する最小例

```cpp
std::cout << "row=" << row << " col=" << col << " value=" << value << '\n';
```

予想した状態と実際の状態を比較する。無闇に大量の表示を追加せず、疑わしい関数の入口と出口から始める。

`gdb ./test_game` → `run` → 停止後 `bt` で呼び出し履歴を確認できる。試験PCに `gdb` があるかは事前に確認。

## 提出前の確認

保存したファイルを使って再コンパイルする。古い実行ファイルを走らせていないか確認する。変更が許されたファイルだけを変更したか確認する。
