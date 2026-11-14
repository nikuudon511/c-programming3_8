// マインスイーパー: 8近傍の地雷数と、1マスを開く状態更新。
// 対応: practice/06_minesweeper_basic。ここでは自動連鎖開封はしない。
#include <array>
#include <cassert>
#include <iostream>

enum class RevealResult { OutOfBounds, AlreadyOpen, Safe, Exploded };

class Game {
public:
    using Map = std::array<std::array<char, 4>, 4>;
    explicit Game(Map mines) : mines_(mines) {}

    int adjacentMines(int row, int col) const {
        if (!inside(row, col)) return 0;  // 入力自体が盤面外。
        int count = 0;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;  // 中心は除外。
                const int nr = row + dr, nc = col + dc;
                if (inside(nr, nc) && mines_[nr][nc] == '*') ++count;
            }
        }
        return count;
    }

    RevealResult reveal(int row, int col) {
        // 無変更で返す条件を、盤面アクセスと状態更新より前に置く。
        if (!inside(row, col)) return RevealResult::OutOfBounds;
        if (revealed_[row][col]) return RevealResult::AlreadyOpen;

        revealed_[row][col] = true;
        if (mines_[row][col] == '*') {
            lost_ = true;
            return RevealResult::Exploded;
        }
        return RevealResult::Safe;
    }

    bool lost() const { return lost_; }
    bool opened(int row, int col) const { return revealed_.at(row).at(col); }

private:
    static bool inside(int row, int col) {
        return row >= 0 && row < 4 && col >= 0 && col < 4;
    }

    Map mines_;  // 地雷の真の配置。
    std::array<std::array<bool, 4>, 4> revealed_{}; // プレイヤーが開いたか。
    bool lost_ = false;
};

int main() {
    Game game({{{'.','*','.','.'},
                {'.','.','*','.'},
                {'.','.','.','.'},
                {'*','.','.','.'}}});
    assert(game.adjacentMines(0,0) == 1);
    assert(game.adjacentMines(1,1) == 2);
    assert(game.adjacentMines(-1,0) == 0);
    assert(game.reveal(0,0) == RevealResult::Safe);
    assert(game.opened(0,0));
    assert(game.reveal(0,0) == RevealResult::AlreadyOpen);
    assert(game.reveal(0,1) == RevealResult::Exploded);
    assert(game.lost());
    std::cout << "05_minesweeper OK\n";
}
