// 三目並べ: 空きマスの列挙と勝者判定。
// 実ラボ: course_source/open_projects_solutions/alpha_beta/tictactoe_config.h
// この例ではマス番号を0..8に統一。実ラボの手は1..9なので、そのまま貼らない。
#include <array>
#include <cassert>
#include <iostream>
#include <vector>

class Game {
public:
    using Board = std::array<int, 9>;
    explicit Game(Board board) : board_(board) {}

    std::vector<int> availableMoves() const {
        std::vector<int> result;
        // 小さい添字から回すので、結果は最初から昇順。
        for (int i = 0; i < 9; ++i) {
            if (board_[i] == 0) result.push_back(i);
        }
        return result;  // 満杯なら空vector。
    }

    int winner() const {
        // 1本ずつ独立に調べる。0は空きなので勝者にはしない。
        for (const auto& line : lines_) {
            const int first = board_[line[0]];
            if (first != 0 &&
                first == board_[line[1]] &&
                first == board_[line[2]]) {
                return first;
            }
        }
        return 0;  // 引き分けも未決着も、勝者がいなければ0。
    }

private:
    Board board_{};  // 0=空き、1/2=プレイヤー。
    const std::array<std::array<int, 3>, 8> lines_{{
        {{0,1,2}}, {{3,4,5}}, {{6,7,8}},
        {{0,3,6}}, {{1,4,7}}, {{2,5,8}},
        {{0,4,8}}, {{2,4,6}}
    }};
};

int main() {
    Game empty({0,0,0, 0,0,0, 0,0,0});
    assert(empty.winner() == 0);  // 0,0,0を勝ちにしない。
    assert(empty.availableMoves().size() == 9);

    Game row({1,1,1, 2,0,2, 0,0,0});
    assert(row.winner() == 1);
    assert((row.availableMoves() == std::vector<int>{4,6,7,8}));

    Game draw({1,2,1, 1,2,2, 2,1,1});
    assert(draw.winner() == 0);
    assert(draw.availableMoves().empty());
    std::cout << "01_tictactoe OK\n";
}
