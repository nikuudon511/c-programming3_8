// 棒取り: 合法手、状態更新、履歴によるundo。
// 実ラボ: course_source/open_projects_solutions/sticks/sticks_config.h
// この例は「不正手では何も変えない」契約を明示している。
#include <cassert>
#include <iostream>
#include <vector>

class Sticks {
public:
    explicit Sticks(int count) : sticks_(count) {}

    std::vector<int> availableMoves() const {
        std::vector<int> result;
        // 1..3のうち残数以下だけ。残り0なら何も追加しない。
        for (int move = 1; move <= 3 && move <= sticks_; ++move)
            result.push_back(move);
        return result;
    }

    bool play(int move) {
        // ガードは状態変更より前。失敗なら履歴・手番もそのまま。
        if (move < 1 || move > 3 || move > sticks_) return false;
        sticks_ -= move;
        history_.push_back(move);  // undoに必要な情報を記録。
        player_ = 3 - player_;     // 1と2だけなら3-currentで交代。
        return true;
    }

    bool undo() {
        if (history_.empty()) return false;
        const int last = history_.back();
        sticks_ += last;           // playで変えた状態を逆向きに戻す。
        player_ = 3 - player_;
        history_.pop_back();       // back()で読んでから消す。
        return true;
    }

    int sticks() const { return sticks_; }
    int player() const { return player_; }

private:
    int sticks_;
    int player_ = 1;              // 次に行動するプレイヤー。
    std::vector<int> history_;    // 成功した手だけを記録。
};

int main() {
    Sticks game(2);
    assert((game.availableMoves() == std::vector<int>{1,2}));
    assert(!game.play(3));
    assert(game.sticks() == 2 && game.player() == 1);
    assert(game.play(1));
    assert(game.sticks() == 1 && game.player() == 2);
    assert(game.undo());
    assert(game.sticks() == 2 && game.player() == 1);
    assert(!game.undo());  // 履歴が空のundoも無変更。
    std::cout << "02_sticks_undo OK\n";
}
