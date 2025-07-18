#include <vector>
#include <algorithm>
#include <iostream>

class MyBot : public Player {
private:
    char me;
    int dimension;
    int targetLength;
    const int MAX_BRANCHES = 1000000;

    int search(std::vector<char> board, int maxDepth_total, int currentDepth, char currentPlayer, int alpha, int beta) {
        char winner = checkWinner(board);
        if (winner != ' ') {
            if (winner == me) {
                return 1;
            } else {
                return -1;
            }
        }

        std::vector<int> moves;
        int n = board.size();
        for (int i = 0; i < n; i++) {
            if (board[i] == ' ') {
                moves.push_back(i);
            }
        }
        if (moves.empty()) {
            return 0;
        }
        if (currentDepth >= maxDepth_total) {
            return 0;
        }

        char nextPlayer = (currentPlayer == 'x') ? 'o' : 'x';

        if (currentPlayer == me) {
            int best = -10;
            for (int move : moves) {
                std::vector<char> newBoard = board;
                newBoard[move] = me;
                int score = search(newBoard, maxDepth_total, currentDepth + 1, nextPlayer, alpha, beta);
                if (score > best) {
                    best = score;
                }
                if (best > alpha) {
                    alpha = best;
                }
                if (alpha >= beta) {
                    break;
                }
            }
            return best;
        } else {
            int best = 10;
            for (int move : moves) {
                std::vector<char> newBoard = board;
                newBoard[move] = currentPlayer;
                int score = search(newBoard, maxDepth_total, currentDepth + 1, nextPlayer, alpha, beta);
                if (score < best) {
                    best = score;
                }
                if (best < beta) {
                    beta = best;
                }
                if (beta <= alpha) {
                    break;
                }
            }
            return best;
        }
    }

public:
    MyBot() = default;

    int makeMove(const std::vector<char>& board, char me, int dimension, int targetLength) override {
        this->me = me;
        this->dimension = dimension;
        this->targetLength = targetLength;

        int n = 0;
        for (char c : board) {
            if (c == ' ') {
                n++;
            }
        }

        long long branches = 1;
        int maxDepth_total = 0;
        for (int d = 0; d <= n; d++) {
            if (d >= 1) {
                branches = branches * (n - d + 1);
            }
            if (branches > MAX_BRANCHES) {
                break;
            }
            maxDepth_total = d;
        }

        char opponent = (me == 'x') ? 'o' : 'x';
        int bestMove = -1;
        int bestScore = -2;

        int len = dimension * dimension;
        for (int i = 0; i < len; i++) {
            if (board[i] == ' ') {
                std::vector<char> newBoard = board;
                newBoard[i] = me;
                int score = search(newBoard, maxDepth_total, 1, opponent, -10, 10);
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i;
                    if (bestScore == 1) {
                        break;
                    }
                }
            }
        }

        return bestMove;
    }
};