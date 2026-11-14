// 棒取りAI: 仮手を試す → 相手が勝てるか調べる → 必ず戻す。
// 実ラボ: course_source/open_projects_solutions/alpha_beta/alpha_beta.h
// この例は「最後を取った人が勝ち」の単純な規則。元ラボの規則と混同しない。
#include <cassert>
#include <iostream>
#include <vector>

class Game {
public:
    explicit Game(int sticks) : sticks_(sticks) {}

    std::vector<int> availableMoves() const {
        std::vector<int> result;
        for (int move = 1; move <= 3 && move <= sticks_; ++move)
            result.push_back(move);
        return result;
    }
    void makeMove(int move) { sticks_ -= move; }
    void cancelMove(int move) { sticks_ += move; }
    int sticks() const { return sticks_; }

private:
    int sticks_;
};

// 「今の手番の人が、正しく選べば勝てるか」を返す。
bool canWin(Game& game) {
    const auto moves = game.availableMoves();
    if (moves.empty()) return false; // 取る棒がない手番は負け。

    for (int move : moves) {
        game.makeMove(move);           // 仮に自分が取る。
        const bool opponentCanWin = canWin(game); // 相手の立場で評価。
        game.cancelMove(move);         // 成功・失敗の判定より前に戻す。
        if (!opponentCanWin) return true; // 相手に勝ち筋がなければ有利。
    }
    return false;
}

int chooseMove(Game& game) {
    const auto moves = game.availableMoves();
    if (moves.empty()) return 0;       // 候補0件でfront()しない。

    for (int move : moves) {
        game.makeMove(move);
        const bool opponentCanWin = canWin(game);
        game.cancelMove(move);         // 次の候補は元の状態から試す。
        if (!opponentCanWin) return move;
    }
    return moves.front();              // 必勝手がない時は合法手を返す。
}

int main() {
    Game game(5);
    assert(chooseMove(game) == 1);     // 4本を相手へ残す。
    assert(game.sticks() == 5);        // 手を選ぶだけなら状態は無変更。
    game.makeMove(chooseMove(game));   // 確定手はここで初めて適用。
    assert(game.sticks() == 4);
    std::cout << "07_ai_try_undo OK\n";
}
