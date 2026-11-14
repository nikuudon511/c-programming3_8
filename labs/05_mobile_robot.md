# 移動ロボット：ヘッダーから実装の責任を読む

このラボは盤面ゲームではないが、**ヘッダーに書かれた契約を複数ファイルから組み立てる練習**になる。

## ファイルの役割

| ファイル | 読むこと |
|---|---|
| [robot.h](../course_source/mobile_robot/include/robot.h) | 公開メソッド、姿勢 `pose_`、履歴、センサ一覧 |
| [sensor.h](../course_source/mobile_robot/include/sensor.h) | 抽象基底クラス、`update()`、ロボットの動きを補正する役割 |
| [geom.h](../course_source/mobile_robot/include/geom.h) | `Pose` と `Twist`、座標変換 |
| [robot.cpp](../course_source/mobile_robot/src/robot.cpp) | 完成済み `moveXYT` と、未完成の車輪・速度・センサ処理 |

`Robot::moveXYT` は速度×時間刻みで位置・角度を更新し、履歴へ追加する。[robot.cpp](../course_source/mobile_robot/src/robot.cpp) `:27–37`。ここから「動かす関数なら履歴も更新する」ことを読み取れる。`moveVW` `:54–58`、`rotateWheels` `:41–50`、`moveWithSensor` `:74–84` は TODO が残る。これらは完成例ではない。

## 覚えると役立つ構文

- `std::vector<double>&` は呼び出し元のvectorを関数内で更新できる参照引数。[robot.h](../course_source/mobile_robot/include/robot.h) `:48`。
- `const Pose&` はコピーせず読み取る引数。[robot.cpp](../course_source/mobile_robot/src/robot.cpp) `:64`。
- `virtual ... = 0` は派生クラスが実装する必要のある純粋仮想関数。[sensor.h](../course_source/mobile_robot/include/sensor.h) の `update()`。
- `Sensor*` の一覧はセンサを指すポインタで、所有関係や寿命をヘッダーだけで断定しない。

## ヘッダー読解の練習

新しいメソッドを実装する前に「入力の単位」「どの状態を変えるか」「履歴に何を残すか」「センサが動きをどう制限するか」を4行で書く。座標変換が入る場合は、世界座標とロボット座標を混ぜない。

辞書: [参照引数 C04](../dictionary/entries/06_cpp_core.md#c04)、[constメソッド C03](../dictionary/entries/06_cpp_core.md#c03)。
