#ifndef CHATGPT_SIMPLE_H
#define CHATGPT_SIMPLE_H

#include "Ai.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include <typeinfo>

class ChatGPT_simple : public Ai {
public:
    ChatGPT_simple() : emptyChar(' ') {}

    // Override GetClassName to return our class name
    virtual std::string GetClassName() const override {
        return "ChatGPT_simple";
    }

    // Our makeMove: win if possible, else block, else center, else first free
    virtual int makeMove(char* field, char me, int dimension, int targetLength) override {
        char opponent = (me == 'x' ? 'o' : 'x');
        int size = dimension * dimension;

        // 1) Try to win
        for (int i = 0; i < size; ++i) {
            if (field[i] == emptyChar) {
                field[i] = me;
                if (isWinning(field, dimension, targetLength, me)) {
                    field[i] = emptyChar;
                    return i;
                }
                field[i] = emptyChar;
            }
        }

        // 2) Try to block opponent
        for (int i = 0; i < size; ++i) {
            if (field[i] == emptyChar) {
                field[i] = opponent;
                if (isWinning(field, dimension, targetLength, opponent)) {
                    field[i] = emptyChar;
                    return i;
                }
                field[i] = emptyChar;
            }
        }

        // 3) Take center if free
        int center = (size % 2 == 1) ? (size / 2) : -1;
        if (center >= 0 && field[center] == emptyChar) {
            return center;
        }

        // 4) Fallback: first empty
        for (int i = 0; i < size; ++i) {
            if (field[i] == emptyChar) {
                return i;
            }
        }

        // Should never happen unless board is full
        return -1;
    }

private:
    char emptyChar;

    // Check whether "player" has targetLength in a row anywhere
    bool isWinning(char* field, int dim, int target, char player) {
        // directions: right, down, diag-down-right, diag-down-left
        const int dx[4] = {1, 0, 1, -1};
        const int dy[4] = {0, 1, 1, 1};

        auto at = [&](int x, int y) -> char {
            return field[y * dim + x];
        };

        for (int y = 0; y < dim; ++y) {
            for (int x = 0; x < dim; ++x) {
                if (at(x,y) != player) continue;
                for (int d = 0; d < 4; ++d) {
                    int count = 1;
                    int nx = x + dx[d], ny = y + (d==3? -dy[d] : dy[d]);
                    while (nx >= 0 && nx < dim && ny >= 0 && ny < dim && at(nx,ny) == player) {
                        ++count;
                        if (count >= target) return true;
                        nx += dx[d];
                        ny += (d==3? -dy[d] : dy[d]);
                    }
                }
            }
        }
        return false;
    }
};

#endif // CHATGPT_SIMPLE_H
