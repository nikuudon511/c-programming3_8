# 棒取り・戦艦：小さい状態と二重操作

## 棒取り

[sticks_config.h](../course_source/open_projects_solutions/sticks/sticks_config.h) `:14–18` は残り本数 `sticks` と手数 `turn_count` を持つ。合法手は1～3本、ただし残り本数を超えない `:57–63`。`MakeMove` は本数を減らして手数を増やす `:65–69`、`CancelMove` は正確に逆にする `:71–75`。残り0で終了 `:32–35`、勝者は手数の偶奇で決める `:38–44`。

| 境界例 | 期待すること |
|---|---|
| 残り0本 | 合法手なし、終了 |
| 残り1本 | 合法手は1だけ |
| 残り2本 | 合法手は1と2 |
| 1手進めて戻す | 本数と手数が完全に元通り |

試験問題が不正手の拒否を要求するなら、更新**前**に `move >= 1 && move <= 3 && move <= sticks` を確認する。元ラボの `MakeMove` は合法手が渡る前提で、検査を内部には書いていない。ここは問題ごとの契約を読む。

## 戦艦

[player.h](../course_source/open_projects_solutions/battleship/player.h) で盤面・船・発射履歴の型を確認してから、[player.cpp](../course_source/open_projects_solutions/battleship/player.cpp) `:86–134` の発射処理を追う。盤面は10×10、平坦化した位置は `10*row+col`。AI側は履歴から同じ座標を避ける `:97–103`。相手のセルを変更するので `other` が参照引数になっている `:86,107`。

読むときは次の状態を別々に追う。

1. **座標の有効性:** 0～9の行・列か。
2. **既に撃ったか:** 履歴またはセルの `was_hit`。
3. **命中か外れか:** セルの船種。
4. **船の残数:** `boats` の船種別カウンタ `:120–123`。
5. **ゲーム終了:** 全船の残数を合計 `:129–133`。

この元ラボの `Shoot` は反復射撃や入力範囲の扱いが、あなたの練習04の契約とは異なる。**練習04は README とテストを優先**。一度撃ったマスへの再射撃で残数が変わらないことを特に確認する。

辞書: [合法手 P01](../dictionary/entries/07_game_patterns.md#p01)、[状態更新 P02](../dictionary/entries/07_game_patterns.md#p02)、[取消し P03](../dictionary/entries/07_game_patterns.md#p03)、[平坦化 G06](../dictionary/entries/03_grid.md#g06)。
