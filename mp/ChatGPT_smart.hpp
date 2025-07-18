#ifndef CHATGPT_SMART_H
#define CHATGPT_SMART_H

#include "Ai.hpp"
#include <string>
#include <vector>
#include <chrono>
#include <limits>
#include <algorithm>

class ChatGPT_smart : public Ai {
public:
    ChatGPT_smart() : timeLimitMs(8), emptyChar(' ') {}

    virtual std::string GetClassName() const override {
        return "ChatGPT_smart";
    }

    virtual int makeMove(char* field, char me, int dimension, int targetLength) override {
        mePlayer = me;
        opponent = (me == 'x' ? 'o' : 'x');
        dim = dimension;
        target = targetLength;
        board.assign(field, field + dim * dim);
        startTime = Clock::now();
        bestMove = -1;

        int maxDepth = selectDepth();
        for (int depth = 1; depth <= maxDepth; ++depth) {
            currentRootDepth = depth;
            minimax(depth,
                    std::numeric_limits<int>::min(),
                    std::numeric_limits<int>::max(),
                    true);
            if (timeUp()) break;
        }

        // If no move found by search, fallback to first available
        for (int i = 0; i < dim * dim; ++i) {
            if (board[i] == emptyChar) return i;
        }
        return -1;
    }

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point startTime;
    int timeLimitMs;
    char mePlayer, opponent;
    char emptyChar;
    int dim, target;
    std::vector<char> board;
    int bestMove;
    int currentRootDepth;

    bool timeUp() const {
        auto now = Clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count() >= timeLimitMs;
    }

    int selectDepth() const {
        if (dim <= 4) return 6;
        if (dim <= 6) return 4;
        if (dim <= 8) return 3;
        return 2;
    }

    int evaluate() const {
        int score = 0;
        // Evaluate rows and columns
        for (int y = 0; y < dim; ++y) {
            for (int x = 0; x <= dim - target; ++x) {
                int meCount = 0, oppCount = 0;
                for (int k = 0; k < target; ++k) {
                    char c = board[y * dim + x + k];
                    if (c == mePlayer) meCount++;
                    else if (c == opponent) oppCount++;
                }
                if (meCount > 0 && oppCount == 0) score += meCount * meCount;
                else if (oppCount > 0 && meCount == 0) score -= oppCount * oppCount;
            }
        }
        for (int x = 0; x < dim; ++x) {
            for (int y = 0; y <= dim - target; ++y) {
                int meCount = 0, oppCount = 0;
                for (int k = 0; k < target; ++k) {
                    char c = board[(y + k) * dim + x];
                    if (c == mePlayer) meCount++;
                    else if (c == opponent) oppCount++;
                }
                if (meCount > 0 && oppCount == 0) score += meCount * meCount;
                else if (oppCount > 0 && meCount == 0) score -= oppCount * oppCount;
            }
        }
        // Evaluate diagonals
        for (int y = 0; y <= dim - target; ++y) {
            for (int x = 0; x <= dim - target; ++x) {
                int meCount = 0, oppCount = 0;
                for (int k = 0; k < target; ++k) {
                    char c = board[(y + k) * dim + (x + k)];
                    if (c == mePlayer) meCount++;
                    else if (c == opponent) oppCount++;
                }
                if (meCount > 0 && oppCount == 0) score += meCount * meCount;
                else if (oppCount > 0 && meCount == 0) score -= oppCount * oppCount;
            }
            for (int x = target - 1; x < dim; ++x) {
                int meCount = 0, oppCount = 0;
                for (int k = 0; k < target; ++k) {
                    char c = board[(y + k) * dim + (x - k)];
                    if (c == mePlayer) meCount++;
                    else if (c == opponent) oppCount++;
                }
                if (meCount > 0 && oppCount == 0) score += meCount * meCount;
                else if (oppCount > 0 && meCount == 0) score -= oppCount * oppCount;
            }
        }
        return score;
    }

    bool isTerminal() const {
        return hasWon(mePlayer) || hasWon(opponent) ||
               std::none_of(board.begin(), board.end(), [&](char c){ return c == emptyChar; });
    }

    bool hasWon(char player) const {
        static const int dx[4] = {1, 0, 1, -1};
        static const int dy[4] = {0, 1, 1, 1};

        for (int y = 0; y < dim; ++y) {
            for (int x = 0; x < dim; ++x) {
                if (board[y * dim + x] != player) continue;
                for (int d = 0; d < 4; ++d) {
                    int count = 1;
                    int nx = x + dx[d];
                    int ny = y + (d == 3 ? -dy[d] : dy[d]);
                    while (nx >= 0 && nx < dim && ny >= 0 && ny < dim &&
                           board[ny * dim + nx] == player) {
                        if (++count >= target) return true;
                        nx += dx[d];
                        ny += (d == 3 ? -dy[d] : dy[d]);
                    }
                }
            }
        }
        return false;
    }

    std::vector<int> generateMoves() const {
        std::vector<int> moves;
        for (int i = 0; i < dim * dim; ++i) {
            if (board[i] == emptyChar) moves.push_back(i);
        }
        return moves;
    }

    int minimax(int depth, int alpha, int beta, bool maximizing) {
        if (timeUp()) return 0;
        if (depth == 0 || isTerminal()) {
            if (hasWon(mePlayer)) return std::numeric_limits<int>::max() / 2;
            if (hasWon(opponent)) return std::numeric_limits<int>::min() / 2;
            return evaluate();
        }

        auto moves = generateMoves();
        if (maximizing) {
            int value = std::numeric_limits<int>::min();
            for (int m : moves) {
                board[m] = mePlayer;
                int score = minimax(depth - 1, alpha, beta, false);
                board[m] = emptyChar;
                if (timeUp()) break;
                if (score > value) {
                    value = score;
                    if (depth == currentRootDepth) bestMove = m;
                }
                alpha = std::max(alpha, value);
                if (alpha >= beta) break;
            }
            return value;
        } else {
            int value = std::numeric_limits<int>::max();
            for (int m : moves) {
                board[m] = opponent;
                int score = minimax(depth - 1, alpha, beta, true);
                board[m] = emptyChar;
                if (timeUp()) break;
                value = std::min(value, score);
                beta = std::min(beta, value);
                if (beta <= alpha) break;
            }
            return value;
        }
    }
};

#endif // CHATGPT_SMART_H
