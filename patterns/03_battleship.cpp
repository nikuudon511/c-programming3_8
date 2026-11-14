// 簡易戦艦: 範囲外、再射撃、残りの船マスの更新。
// 実ラボ: course_source/open_projects_solutions/battleship/player.cpp
// この例の4x4・戻り値は模擬04の仕様。元ラボの10x10とは区別する。
#include <array>
#include <cassert>
#include <iostream>

enum class Cell { Water, Ship, Miss, Hit };
enum class ShotResult { OutOfBounds, AlreadyTried, Missed, HitShip };

class Game {
public:
    using Board = std::array<std::array<Cell, 4>, 4>;
    explicit Game(Board board) : board_(board) {
        // 初期の船マスを数える。rowをconst参照で読むので行をコピーしない。
        for (const auto& row : board_)
            for (Cell cell : row)
                if (cell == Cell::Ship) ++remaining_;
    }

    ShotResult fire(int row, int col) {
        // board_[row][col]を読む前に、0..3の範囲を検査する。
        if (row < 0 || row >= 4 || col < 0 || col >= 4)
            return ShotResult::OutOfBounds;

        Cell& cell = board_[row][col];  // 元のマスを更新するため参照。
        // 再射撃を先に除く。ここより下でだけ状態を変える。
        if (cell == Cell::Miss || cell == Cell::Hit)
            return ShotResult::AlreadyTried;

        if (cell == Cell::Water) {
            cell = Cell::Miss;
            return ShotResult::Missed;  // 水ならremaining_は変えない。
        }

        // 残る初回の状態はShip。船マスだけ残数を減らす。
        cell = Cell::Hit;
        --remaining_;
        return ShotResult::HitShip;
    }

    int remaining() const { return remaining_; }

private:
    Board board_;
    int remaining_ = 0;
};

int main() {
    Game game({{{Cell::Ship, Cell::Water, Cell::Water, Cell::Water},
                {Cell::Water, Cell::Ship, Cell::Water, Cell::Water},
                {Cell::Water, Cell::Water, Cell::Water, Cell::Water},
                {Cell::Water, Cell::Water, Cell::Water, Cell::Water}}});
    assert(game.remaining() == 2);
    assert(game.fire(0, 4) == ShotResult::OutOfBounds);
    assert(game.remaining() == 2);
    assert(game.fire(0, 1) == ShotResult::Missed);
    assert(game.fire(0, 1) == ShotResult::AlreadyTried);
    assert(game.fire(0, 0) == ShotResult::HitShip);
    assert(game.fire(0, 0) == ShotResult::AlreadyTried);
    assert(game.remaining() == 1);  // 再射撃では二重減算しない。
    std::cout << "03_battleship OK\n";
}
