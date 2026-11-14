# TODOの意図を読み、短い実装へ落とす

TODOコメントは答えではなく**手掛かり**。宣言、状態、呼び出し元、課題文、テストを突き合わせると、必要な分岐と更新順をかなり絞れる。このページでは実際の同梱ソースを使って「根拠 → 判断 → 実装形」を追う。

具体的な挙動からコードへ組み立てるときは [機能から実装へのワークフロー](../patterns/WORKFLOW.md) と [コメント付きサンプル集](../patterns/INDEX.md)。

## 目的から開く

| 読みたい例 | 見つける鍵 |
|---|---|
| [数独の候補削除・復元](#case-a) | 状態を1個追加する理由、二重の禁止 |
| [数独の再帰](#case-b) | TODO前後から処理順を読む |
| [迷路の隣接点](#case-c) | 補助関数の安全性を確かめる |
| [戦艦の射撃](#case-d) | 無変更ケースと分岐順 |
| [三目並べの勝敗](#case-e) | カウンタのスコープ、短い比較 |
| [マインスイーパー](#case-f) | 二つの盤面状態を区別する |
| [移動ロボット](#case-g) | TODOだけで情報不足なら課題文へ戻る |

## まず30秒で使う判定表

| 見つけた記述 | そこから決まること | 最初に確認する例 |
|---|---|---|
| 戻り値が `bool` / `enum` / `vector` | 成功・失敗の意味／全結果の列挙 | 不正入力時に何を返すか |
| メソッド末尾の `const` | 通常そのオブジェクトを変更しない | 状態を更新するコードを書いていないか |
| `private` の状態 | 関数が守るべき整合性 | 何を一緒に増減・復元するか |
| 既存の補助関数 | 使ってよい安全策・重複防止策 | 境界判定をどこが担当するか |
| TODO直前・直後の既存コード | 追加コードを入れる位置 | 既に準備されたvectorや後続の表示との順番 |
| 呼び出し元とテスト | 想定される使用順と境界 | 同じ操作を2回したときの状態 |

**優先順位:** まず課題文・READMEなど明示された仕様、次にヘッダーの型とコメント、既存の呼び出し方、テストで観測できる結果を合わせる。テストは仕様の全例とは限らない。矛盾したら、対象課題の明示仕様を読み直す。元ラボと模擬問題の仕様も混ぜない。

## 1. TODOを「契約・状態・ケース」へ分解する

次の6行を、実装前に余白へ書く。空欄があるなら、関連するヘッダーまたは呼び出し元を追加で読む。

```text
関数:                  戻り値と引数、constの有無
読む状態:              どのメンバーを見るか
変える状態:            成功時に何を更新するか
変えないケース:        範囲外、重複、空、終了など
既存の道具:            補助関数・定数・型
最小の確認例:          入力 → 戻り値 → 変更後の状態
```

その後に「ガード条件 → 本処理 → 戻り値」の順に並べる。状態を変えないケースは、たいてい変更より前で返す。`const` メソッドは状態を読む側なので、候補列挙・検査の実装を考える。

<a id="case-a"></a>
## 実例A: 数独 `prune` と `restore` ― 一つのコメントからは分からない禁止回数

**読む場所:** [cell.h](../course_source/sudoku/include/sudoku/cell.h) `:12–29,64–81`、[数独の横並び図解](../labs/visual/sudoku.html#prune)、[課題文PDF](../course_source/sudoku/subject/sudoku.pdf)。

| 根拠 | 導ける判断 |
|---|---|
| `digit_ = 0`、`candidates_`、`pruned_count_[10]` | 数字の有無だけでなく、**禁止した理由の数**を状態として持つ |
| `prune`: 候補を消し、禁止回数を増やす | 既に候補から消えていても禁止中なら回数を増やす必要がある |
| `restore`: 複数回禁止ならすぐ復活させない | 回数が0へ戻るときだけ候補へ再追加 |
| `eraseCandidate(guess)` が `bool` を返す | 初回の削除に成功したかを条件として使える |

**紙で追う最小例:** あるセルの候補に3がある。近傍Aが3を置くと候補から3を消し、禁止回数1。近傍Bも3を置くと回数2。Aだけ取り消しても回数1なので3は戻せない。Bも取り消した時、回数0になって初めて3を戻す。

```cpp
// 課題文の条件を if に写すときの核
if (digit_ == 0 && (eraseCandidate(guess) || pruned_count_[guess] > 0))
    ++pruned_count_[guess];

if (digit_ == 0 && pruned_count_[guess] > 0 && --pruned_count_[guess] == 0)
    candidates_.push_back(guess);
```

上の2つはそれぞれ `prune` / `restore` の核。`guess` は1～9という呼び出し側の前提を確認して使う。`eraseCandidate` は実際に消せた時だけ真を返す。`restore` は回数を1減らしてから0か見る。関数全体の実装例は図解ページの折りたたみを参照。

**コツ:** 2つの関数名が対になっていたら、「1回進めて戻す」と「同じ制約が2回かかってから1回戻す」を両方試す。後者が、単なる `erase` / `push_back` では足りない理由を示す。

<a id="case-b"></a>
## 実例B: 数独 `solveNextCell` ― TODOの前後が処理順を教える

**読む場所:** [grid.cpp](../course_source/sudoku/src/grid.cpp) `:64–90`、[cell.h](../course_source/sudoku/include/sudoku/cell.h) `:47,76–81,92–95`、[横並び図解](../labs/visual/sudoku.html#search)。

| 既存コード・宣言 | 導ける順番 |
|---|---|
| 冒頭の `all_of(..., Cell::isAssigned)` | 全マス確定なら先に成功で止める |
| `auto& next_cell{*min_element(...)}` | コピーではなく元のセルを変更する |
| `for (auto guess : next_cell.candidates())` | 候補を1つずつ試す。`candidates()` はコピーを返す |
| ループ内に成功時と取消し時の `print` | 成功の仮置き・再帰・失敗時の取消しが入る位置の手掛かり |
| 最後の `return false` | 全候補を試して失敗した場合 |

実装の骨格は「`set(guess)` → `solveNextCell()` → 成功なら `true` → 失敗なら `cancel()`」になる。`set` と `cancel` は対。成功した枝は取り消さない。失敗した枝は、次の候補を試す前に必ず戻す。

**コツ:** 再帰のTODOでは「成功で戻る場所」「失敗で戻す場所」「全候補が尽きた場所」の3つの `return` / `cancel` を先に配置する。細かいカウンタや表示はその後に置く。

<a id="case-c"></a>
## 実例C: 迷路 `neighboors` ― 安全性を補助関数の中から確認する

**読む場所:** [solve_cell.cpp](../course_source/maze/src/solve_cell.cpp) `:17–37`、[maze.h](../course_source/maze/include/maze.h) `:40–49`、[a_star.h](../course_source/maze/include/a_star.h) `:149–165`、[横並び図解](../labs/visual/maze.html#point)。

TODOは「今の位置から到達できる位置を返す」。戻り値が `std::vector<Position>` なので、返すのは**複数の座標**。既に `generated` が用意され、最後に返している。`Point` が `x,y` を持ち、`Maze::isFree(x,y)` は負数・画像外を先に拒否する。そのため、上下左右の候補を `isFree` に渡し、真のものだけ追加できる。

```text
現在 (x,y) → 4方向の候補 (x±1,y), (x,y±1)
             → isFree が真の座標だけ Position として追加
             → generated を返す
```

**コツ:** 「境界チェックを呼び出し側で書くべきか」は補助関数の実装で決める。このラボの `isFree` は内部で境界を守る。別の問題の `free` も同じとは限らない。画像アクセスは `at(y,x)` なので、`x,y` と `row,col` を取り違えない。

<a id="case-d"></a>
## 実例D: 模擬04 `fire` ― ヘッダーとテストで分岐順を決める

**読む場所:** [game.h](../practice/04_battleship/game.h) `:6–21`、[README](../practice/04_battleship/README.md) `:5–11`、[test.cpp](../practice/04_battleship/test.cpp) `:10–22`。

| 根拠 | 実装判断 |
|---|---|
| `Board = array<array<Cell,4>,4>` | 有効な行・列は0～3。`row >= 0` と `row < 4` の両方が必要 |
| `enum Cell {Water, Ship, Miss, Hit}` | `Miss` と `Hit` は既に撃った状態 |
| README「不正・再射撃では変更しない」 | 盤面へ触る前に範囲外を拒否、変更前に `Miss` / `Hit` を拒否 |
| `remaining_` は未命中の船マス数 | `Ship` を初回で撃った時だけ1減らす |
| test `fire(0,0)` 2回後も残数1 | 再射撃では二重減算しない |

**分岐順:** 範囲外 → 既に撃ったマス → 初回の `Water` → 初回の `Ship`。この順なら、配列外を読まず、不正ケースで状態を変えない。`row > 0` だと行0が落ち、`row < 5` だと4が通ってしまう。実際に以前の練習で起きた境界ミスは、型の4×4とテストの `(0,4)` から見つけられる。

```text
入力 (0,1), Water → Miss / Missed / remainingは同じ
同じ (0,1)       → AlreadyTried / 状態は同じ
入力 (0,0), Ship  → Hit / HitShip / remainingを1減らす
同じ (0,0)       → AlreadyTried / remainingは同じ
```

**コツ:** 戻り値だけでなく「変更してはいけない状態」をテストから読む。境界・重複・失敗時の**無変更**も仕様の一部。

<a id="case-e"></a>
## 実例E: 模擬01 `winner` ― カウンタの寿命をループから逆算する

**読む場所:** [game.h](../practice/01_line_three/game.h) `:19–25`、[test.cpp](../practice/01_line_three/test.cpp) `:7–29`。

`lines_` は8本の勝ち筋、それぞれ3マス。`board_` の0は空き、1と2はプレイヤー。空盤面で `winner()==0` なので、`0 == 0 == 0` を勝ちと見なしてはいけない。

```cpp
for (const auto& line : lines_) {
    const int first = board_[line[0]];
    if (first != 0 && first == board_[line[1]] && first == board_[line[2]])
        return first;
}
return 0;
```

これはカウンタなしで最小限に書く形。カウント方式なら、カウンタは**勝ち筋のループ内、3マスのループ外**で初期化する。3マスの内側で毎回0にすると、数は最大1までしか増えない。

**コツ:** TODOが「3つ揃ったら」と言っていても、すぐカウンタを作らない。固定長3なら添字比較の方が短く、変数のスコープも単純。

<a id="case-f"></a>
## 実例F: 模擬06 マインスイーパー ― 状態を二層に分ける

**読む場所:** [game.h](../practice/06_minesweeper_basic/game.h) `:6–21`、[test.cpp](../practice/06_minesweeper_basic/test.cpp) `:11–25`。

`mines_` は地雷の配置、`revealed_` は開いたかどうか、`lost_` は爆発済みかを表す。`adjacentMines` は `const` なので数えるだけ。`reveal` は状態を更新する。テストは範囲外の隣接地雷数を0とし、角・中央・端で結果を確かめる。`reveal` は範囲外を先に拒否し、再開封は `AlreadyOpen` にする。

```text
adjacentMines: まず入力座標の境界 → 周囲8マスを走査 → 中心を除外 → 範囲内の地雷を数える
reveal: 範囲外 → 既に開いた → 初回に開く → 地雷なら lost_=true
```

**コツ:** 盤面が二つあるとき、「ゲームの真実」と「プレイヤーが知っている状態」を混ぜない。テストが明示しない終了後の追加ルールを勝手に足すと、期待動作とずれることがある。

<a id="case-g"></a>
## 実例G: 移動ロボット ― TODOだけでは決まらない場合

**読む場所:** [robot.cpp](../course_source/mobile_robot/src/robot.cpp) `:41–58`、[robot.h](../course_source/mobile_robot/include/robot.h) `:12–37`、[課題文](../course_source/mobile_robot/subject/ARPRO_lab2.tex) のQ3～Q7。

`moveVW` のコメントは単に「to fill up」。ヘッダーは `v, omega` を受けることを示すが、**世界座標の速度への変換式は書かれていない**。課題文Q3を読むと、`vx = v*cos(theta)`、`vy = v*sin(theta)`、角速度は `omega` と決まり、既存の `moveXYT(vx,vy,omega)` を呼ぶ設計だと分かる。

`rotateWheels` はさらに注意が必要。TODOは「`initWheel` を定義した後」と明記。元の `robot.h` には車輪半径と間隔のメンバーがない。課題文Q5～Q7は、それらの追加、初期化、未初期化時の扱いを指定している。**このTODOだけを埋めても課題全体は完成しない**。

**コツ:** TODOが曖昧なら、関数名から式や仕様を推測で作らない。課題文の該当設問、呼び出す既存関数、必要な状態がヘッダーに存在するかを確認する。TODO周辺の「先に別メソッドを追加」といったコメントは依存順を示す。

## 最後の照合：実装前と実装後

| 実装前 | 実装後 |
|---|---|
| 型・引数・`const` が一致するか | 最初のコンパイルエラーを直す |
| 0始まりか1始まりか | 最小値と最大値を試す |
| 状態を変えないケースはどれか | 変更前後の値を比べる |
| 既存の補助関数を使えるか | 同じ判定を二重実装していないか |
| `set/cancel`、`play/undo` が対か | 1回進めて戻した状態を比べる |
| 全候補失敗時の戻り値は何か | 空・全件・重複を試す |

関連: [ヘッダー読解](01_header_reading.md)、[デバッグ](03_build_debug.md)、[数独の横並び図解](../labs/visual/sudoku.html)、[辞書](../dictionary/INDEX.md)。
