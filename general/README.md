# 汎用パターン辞書の管理

[順位索引](INDEX.md)は `catalog.tsv` から生成する。各項目の本文は `entries/` の3ファイル。順位は出題確率ではなく、同梱ラボをまたぐ転用範囲と短い穴埋めでの使いやすさを基準にした学習上の目安。

項目を修正したら `catalog.tsv` と本文の `## Rxx`、太字の見出しを一致させる。`python3 tools/build_general_index.py`、続けて `python3 tools/build_portal.py` を実行する。最後に `python3 tools/check_usb.py` でリンクと生成内容を確認する。ポータルの検索項目は `general/catalog.tsv` から自動で追加されるため、手動登録は不要。

`tasks` 列は[検索画面](FINDER.html)の処理フィルタ。題材との対応は `scenarios.tsv` の `patterns` 列に順位番号を空白区切りで並べる。題材を増やす場合は、根拠の種類、類似点、対応資料も書く。変更後は `python3 tools/build_finder.py` も実行する。Qt CreatorやKateでMarkdown本文、DolphinからHTML、ターミナルから `python3 tools/lookup.py` を使える。

題材同士の「重なり率」は、対応するパターン番号の共通数を両者の全種類数で割った値。手作業で付けた対応表の類似度であり、出題確率やゲームのコード全体の類似度ではない。`scenarios.tsv` の `basis` 列に、教材の明記・前回の本人情報・練習上の仮説を区別して残す。

本文に置くのは「使う場面・小さいコード・間違えやすい点・異なる題材への転用」。特定のゲーム規則を共通の法則として書かず、値・添字・失敗時の扱いは問題文とヘッダーで決める。
