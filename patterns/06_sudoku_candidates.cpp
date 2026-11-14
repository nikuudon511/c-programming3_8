// 数独の核: 候補の禁止回数、復元、候補数が少ないセルの選択。
// 実ラボ: course_source/sudoku/include/sudoku/cell.h と sudoku/src/grid.cpp
// 9x9全盤面ではなく、3つのセルだけで状態の変化を見せる。
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>

class Cell {
public:
    Cell() = default;
    Cell(const Cell&) = delete;  // 近傍ポインタを保持するのでコピーしない。

    void addNeighbor(Cell* other) { neighbors_.push_back(other); }
    int digit() const { return digit_; }      // 0は未確定。
    std::size_t candidateCount() const { return candidates_.size(); }
    bool hasCandidate(int guess) const {
        return std::find(candidates_.begin(), candidates_.end(), guess)
            != candidates_.end();
    }

    void prune(int guess) {
        if (digit_ != 0) return;  // 確定済みセルの候補は操作しない。
        auto it = std::find(candidates_.begin(), candidates_.end(), guess);
        if (it != candidates_.end()) {
            candidates_.erase(it);       // 最初の禁止で候補から消す。
            ++pruned_count_[guess];      // 禁止の理由が1個できた。
        } else if (pruned_count_[guess] > 0) {
            ++pruned_count_[guess];      // 既に禁止中でも理由が増える。
        }
    }

    void restore(int guess) {
        if (digit_ != 0 || pruned_count_[guess] == 0) return;
        --pruned_count_[guess];
        if (pruned_count_[guess] == 0)
            candidates_.push_back(guess); // 最後の禁止が消えた時だけ復活。
    }

    void set(int guess) {
        // 前提: 未確定で、guessは今の候補から選ばれた。
        digit_ = guess;
        for (Cell* nb : neighbors_) nb->prune(guess);
    }

    void cancel() {
        if (digit_ == 0) return;
        const int guess = digit_; // digit_を0にする前に値を保存。
        for (Cell* nb : neighbors_) nb->restore(guess);
        digit_ = 0;
    }

private:
    int digit_ = 0;
    std::vector<int> candidates_{1,2,3,4,5,6,7,8,9};
    std::array<int, 10> pruned_count_{}; // 添字0は使わない。
    std::vector<Cell*> neighbors_;       // この例では所有しないポインタ。
};

int main() {
    std::array<Cell, 3> cells;  // 0=A、1=B、2=X。
    cells[0].addNeighbor(&cells[2]); // Aが3を置くとXの3を禁止。
    cells[1].addNeighbor(&cells[2]); // BもXの3を禁止できる。

    cells[0].set(3);
    cells[1].set(3);
    assert(!cells[2].hasCandidate(3));
    cells[0].cancel();
    assert(!cells[2].hasCandidate(3)); // Bがまだ禁止している。
    cells[1].cancel();
    assert(cells[2].hasCandidate(3));  // 禁止理由が0になり復活。

    cells[2].prune(1);
    cells[2].prune(2);                 // Xの候補数を7へ。
    // 比較関数がtrueなら左が優先。確定済みセルは後にする。
    auto better = [](const Cell& a, const Cell& b) {
        if (a.digit() != 0) return false;
        if (b.digit() != 0) return true;
        return a.candidateCount() < b.candidateCount();
    };
    auto& next = *std::min_element(cells.begin(), cells.end(), better);
    assert(&next == &cells[2]); // Xが最少候補なので元のXを参照。
    std::cout << "06_sudoku_candidates OK\n";
}
