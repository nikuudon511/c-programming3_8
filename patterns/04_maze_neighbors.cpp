// 迷路: x,yの上下左右を調べ、通れる点だけ返す。
// 実ラボ: course_source/maze/src/solve_cell.cpp と maze/include/maze.h
// ここは文字列盤面。実ラボの画像でもx,yと境界の考え方は同じ。
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

struct Point {
    int x;
    int y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Maze {
public:
    explicit Maze(std::vector<std::string> rows) : rows_(rows) {}

    bool isFree(int x, int y) const {
        // && は左から順に評価。境界外ならrows_[y][x]を読まない。
        return y >= 0 && y < static_cast<int>(rows_.size()) &&
               x >= 0 && x < static_cast<int>(rows_[y].size()) &&
               rows_[y][x] == '.';
    }

    std::vector<Point> neighbors(Point from) const {
        std::vector<Point> result;
        // 対応するdx[i],dy[i]が1方向。右、左、下、上の順。
        const int dx[4] = {1, -1, 0, 0};
        const int dy[4] = {0, 0, 1, -1};
        for (int i = 0; i < 4; ++i) {
            const int nx = from.x + dx[i];  // 今回だけ使う座標。
            const int ny = from.y + dy[i];
            if (isFree(nx, ny)) result.push_back({nx, ny});
        }
        return result;
    }

private:
    std::vector<std::string> rows_;  // '.'は通路、'#'は壁。
};

int main() {
    Maze maze({"...", ".#.", "..."});
    assert(!maze.isFree(-1, 0));  // 範囲外でも安全。
    assert(!maze.isFree(1, 1));   // 壁。
    auto fromCorner = maze.neighbors({0, 0});
    assert((fromCorner == std::vector<Point>{{1,0}, {0,1}}));
    assert(maze.neighbors({1,1}).size() == 4); // 壁上からでも周囲は列挙。
    std::cout << "04_maze_neighbors OK\n";
}
