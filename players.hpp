#ifndef PLAYERS_H
#define PLAYERS_H

#include <vector>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <random>

class Player {
public:
    Player() = default;
    virtual ~Player() = default;
    virtual int makeMove(const std::vector<char>& board, char me, int size, int targetLength) = 0;
};


class MiniMax : public Player {
    char me, opponent;
    int size, targetLength;
    unsigned TIME_LIMIT_US;

    struct TTEntry {
        uint64_t hash_key = 0;
        int depth = -1;
        int score = 0;
        int flag = 0; // 0: exact, 1: lowerbound, 2: upperbound
    };

    std::unordered_map<uint64_t, TTEntry> transposition_table;
    std::mutex tt_mutex;
    uint64_t zobrist_keys[100][2]; // 0 for 'x', 1 for 'o'

    long long line_score[11];

    int search(std::vector<char>& board, uint64_t hash, int currentDepth, int maxDepth_total, char currentPlayer, int alpha, int beta);

    long long evaluate(const std::vector<char>& board);

    long long score_for(const std::vector<char>& board, char player);

public:
    MiniMax(double TIME_LIMIT_MS = 100) // default: 100 ms  = 100 000 μs
    {
        TIME_LIMIT_US = 1000 * TIME_LIMIT_MS;
        std::cout << "time limit: " << TIME_LIMIT_MS << " ms" << std::endl;

        std::mt19937_64 rng(std::random_device{}());
        for (int i = 0; i < 100; ++i) {
            for (int j = 0; j < 2; ++j) {
                zobrist_keys[i][j] = rng();
            }
        }
    }
    int makeMove(const std::vector<char>& board, char me, int size, int targetLength) override;
};


class Human : public Player {
public:
    Human() = default;
    int makeMove(const std::vector<char>& board, char, int size, int) override;
};


class Random : public Player {
public:
    Random() = default;
    int makeMove(const std::vector<char>& board, char, int, int) override;
};


#endif // PLAYERS_H