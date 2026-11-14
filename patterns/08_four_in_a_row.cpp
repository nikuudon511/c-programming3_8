// 四目並べ: 列を選ぶ、下から置く、4方向に連続するか調べる。
// 実ラボ: course_source/open_projects_solutions/alpha_beta/four_in_a_row_config.h
// 手は1..7、配列の列は0..6。この変換を最初に固定する。
#include <array>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

class Game {
public:
    std::vector<int> availableMoves() const {
        std::vector<int> moves;
        for (int col = 0; col < 7; ++col) {
            if (board_[0][col] == 0) moves.push_back(col + 1);
        }
        return moves;
    }

    bool makeMove(int column, int player) {
        if (column < 1 || column > 7 || (player != 1 && player != 2))
            return false;
        const int col = column - 1;  // 手1..7を添字0..6へ。
        if (board_[0][col] != 0) return false; // 上端が埋まれば満列。

        for (int row = 5; row >= 0; --row) { // 重力: 下から探す。
            if (board_[row][col] == 0) {
                board_[row][col] = player;
                return true;
            }
        }
        return false;
    }

    bool cancelMove(int column) {
        if (column < 1 || column > 7) return false;
        const int col = column - 1;
        for (int row = 0; row < 6; ++row) { // 取消し: 上から最初の駒。
            if (board_[row][col] != 0) {
                board_[row][col] = 0;
                return true;
            }
        }
        return false;
    }

    int winner() const {
        // 横、縦、右下、左下。逆方向は重複するので調べない。
        const std::array<std::pair<int,int>, 4> directions{{
            {0,1}, {1,0}, {1,1}, {1,-1}
        }};
        for (int row = 0; row < 6; ++row) {
            for (int col = 0; col < 7; ++col) {
                const int player = board_[row][col];
                if (player == 0) continue; // 空き4マスを勝ちにしない。
                for (const auto& direction : directions) {
                    bool four = true;      // 1本の線ごとにリセット。
                    for (int step = 1; step < 4; ++step) {
                        const int nr = row + step * direction.first;
                        const int nc = col + step * direction.second;
                        if (nr < 0 || nr >= 6 || nc < 0 || nc >= 7 ||
                            board_[nr][nc] != player) {
                            four = false;
                            break;
                        }
                    }
                    if (four) return player;
                }
            }
        }
        return 0;
    }

    int at(int row, int col) const { return board_.at(row).at(col); }

private:
    std::array<std::array<int, 7>, 6> board_{}; // 0=空き、1/2=駒。
};

int main() {
    Game game;
    assert((game.availableMoves() == std::vector<int>{1,2,3,4,5,6,7}));
    assert(!game.makeMove(0, 1));
    assert(game.makeMove(1, 1));
    assert(game.at(5, 0) == 1);        // 最下段へ落ちる。
    assert(game.makeMove(1, 2));
    assert(game.at(4, 0) == 2);        // 次はその一段上。
    assert(game.cancelMove(1));
    assert(game.at(4, 0) == 0 && game.at(5, 0) == 1);

    Game horizontal;
    for (int col = 1; col <= 4; ++col) assert(horizontal.makeMove(col, 1));
    assert(horizontal.winner() == 1);
    Game vertical;
    for (int n = 0; n < 4; ++n) assert(vertical.makeMove(7, 2));
    assert(vertical.winner() == 2);
    std::cout << "08_four_in_a_row OK\n";
}
