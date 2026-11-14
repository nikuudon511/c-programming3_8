# 迷路：座標と隣接点を正確に扱う

**コードを横に置いて詳しく読む:** [迷路の図解ページ](visual/maze.html)。境界判定とA*への接続を元コードの隣で確認できる。

## 仕様の骨格

セル単位の課題では、`Position` は `Point` から継承し、`neighboors()` が今の位置から到達できる位置を返す。移動距離は1。[solve_cell.cpp](../course_source/maze/src/solve_cell.cpp) `:7–37`。経路探索本体は提供された `ecn::Astar` が呼ばれる `:53`。課題文には線・廊下単位への発展もあるため、まず問題の対象を確認する。

## 読む順番

1. [point.h](../course_source/maze/include/point.h) `:17,35–46`：`x,y`、座標の同値、目標までのマンハッタン距離 `h()`。
2. [maze.h](../course_source/maze/include/maze.h) `:40–49`：`isFree(x,y)` は先に範囲を調べ、範囲外なら `false` を返す。画像アクセスは `at(y,x)`。
3. [solve_cell.cpp](../course_source/maze/src/solve_cell.cpp) `:23–37`：戻り値は `std::vector<Position>`。到達可能な隣接点を集める TODO。
4. [a_star.h](../course_source/maze/include/a_star.h) `:125–165`：返した隣接点を探索側がどのように使うか。

## 問われやすい判断

| 判断 | 具体例 |
|---|---|
| 座標を取り違えない | `x` は横、`y` は縦。画像は行が先なので `at(y,x)` |
| 範囲外を安全に扱う | `isFree` の内部が先に境界を判定するので、隣接候補を直接渡せる |
| 戻り値の型を守る | `Position` を追加する。`Point` だけのvectorにはしない |
| 重複と探索済みを区別 | 隣接候補生成と探索済み管理は役割が違う。A*側が訪問状態を扱う |

`isFree` が安全なのは `if` 文が例外を吸収するためではなく、**関数本体が範囲外を検査してから画像にアクセスするため**。別の `free()` 関数なら、その実装を確認する。

## 短い実装形

```cpp
std::vector<Position> generated;
for (const auto& [dx, dy] : directions) {
    int nx = x + dx, ny = y + dy;
    if (maze.isFree(nx, ny)) generated.emplace_back(nx, ny);
}
return generated;
```

`directions` は例示用で、課題の許す方向に合わせて用意する。A* を読むときは、`std::optional` が「見つからない」ことも表す点も押さえる。[a_star.h](../course_source/maze/include/a_star.h) `:62–66`。

辞書: [4近傍 G04](../dictionary/entries/03_grid.md#g04)、[座標の読み替え G07](../dictionary/entries/03_grid.md#g07)、[emplace_back V05](../dictionary/entries/01_vector.md#v05)。
