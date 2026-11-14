# 三目並べ・四目並べ・AI：ゲームの共通契約

**コードを横に置いて詳しく読む:** [盤面ゲームの図解ページ](visual/games.html)。合法手、勝敗、仮手と取消しを追える。

## まずヘッダーで探す5つ

| 関数 | 意味 | ソース例 |
|---|---|
| `AvailableMoves` | 今の状態で使える手を列挙 | [三目並べ](../course_source/open_projects_solutions/alpha_beta/tictactoe_config.h) `:89–98`、[四目並べ](../course_source/open_projects_solutions/alpha_beta/four_in_a_row_config.h) `:113–121` |
| `MakeMove` | 手を盤面・履歴に反映 | 三目 `:100–104`、四目 `:124–135` |
| `CancelMove` | 直前の仮手を戻す | 三目 `:106–110`、四目 `:137–148` |
| `Winner` | 勝者または0 | 三目 `:44–64`、四目 `:38–93` |
| `Over` | 勝敗とは別の終了条件 | 三目 `:30–35`、四目 `:27–30` |

この5つを [alpha_beta.h](../course_source/open_projects_solutions/alpha_beta/alpha_beta.h) `:17–33,37–65` が呼ぶ。AIの再帰内は `MakeMove(move)` → 再帰評価 → `CancelMove(move)` の組。取消しを忘れると次の候補の評価が別の盤面から始まる。

## ゲーム別の注意

**三目並べ:** 手は1～9。内部の表示用配列は0始まりなので `grid[move-1]`。[tictactoe_config.h](../course_source/open_projects_solutions/alpha_beta/tictactoe_config.h) `:20,74`。`Winner` は各プレイヤーが置いた位置を集め、勝ち筋の全マスが含まれるか判定する `:44–63`。

**四目並べ:** 盤面は6行7列で、空きは0。[four_in_a_row_config.h](../course_source/open_projects_solutions/alpha_beta/four_in_a_row_config.h) `:16`。手は列1～7、列の上端 `grid[0][i]` が空なら合法 `:113–121`。置くときは下から上へ空きを探す `:124–135`。勝敗は横・縦・斜め2方向の連続4マスを調べる `:38–93`。

## 穴埋めの練習上の予想

合法手、範囲外の拒否、1手の状態更新、undo、勝敗の短い関数は、教材の構造から短い穴埋めにしやすい。実際の出題を保証するものではない。先に `0` の意味、手の番号、行列のサイズ、手番の更新時点を表に書く。

**カウントのスコープ:** 勝ち筋を1本ずつ調べるならカウンタを勝ち筋ごとに0へ戻し、3マスまたは4マスを見終わってから勝敗を判定する。内側ループの各マスで0にすると連続数は増えない。

辞書: [合法手 P01](../dictionary/entries/07_game_patterns.md#p01)、[取消し P03](../dictionary/entries/07_game_patterns.md#p03)、[勝敗 G08](../dictionary/entries/03_grid.md#g08)、[連続マス G09](../dictionary/entries/03_grid.md#g09)。
