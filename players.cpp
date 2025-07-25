#include <iostream>
#include <vector>
#include <cstdlib>
#include <map>
#include <string>
#include <algorithm>
#include <cmath>
#include <climits>
#include <thread>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <chrono>

#include "players.hpp"
#include "helper.hpp"


int MiniMax::search(std::vector<char>& board, uint64_t hash, int currentDepth, int maxDepth_total, char currentPlayer, int alpha, int beta) {
    int orig_alpha = alpha;
    int orig_beta = beta;

    // Probe TT
    {
        std::lock_guard<std::mutex> lock(tt_mutex);
        auto it = transposition_table.find(hash);
        if (it != transposition_table.end() && it->second.hash_key == hash && it->second.depth >= (maxDepth_total - currentDepth)) {
            int tt_score = it->second.score;
            int tt_flag = it->second.flag;
            if (tt_flag == 0) { // exact
                return tt_score;
            }
            else if (tt_flag == 1) { // lowerbound
                alpha = std::max(alpha, tt_score);
            }
            else if (tt_flag == 2) { // upperbound
                beta = std::min(beta, tt_score);
            }
            if (alpha >= beta) {
                return tt_score;
            }
        }
    }

    char winner = checkWinner(board, size, targetLength);
    if (winner != ' ') {
        int sign = (winner == me ? 1 : -1);
        return sign * (10000 - currentDepth);
    }

    if (isBoardFull(board)) {
        return 0;
    }

    if (currentDepth >= maxDepth_total) {
        return evaluate(board);
    }

    std::vector<int> moves;
    int n = static_cast<int>(board.size());
    for (int i = 0; i < n; ++i) {
        if (board[i] == ' ') {
            moves.push_back(i);
        }
    }

    char nextPlayer = (currentPlayer == 'x') ? 'o' : 'x';
    bool isMax = (currentPlayer == me);
    char oppPlayer = isMax ? opponent : me;

    // Heuristic move ordering: prioritize wins, blocks, then eval
    auto move_heuristic = [&](int m) -> int {
        board[m] = currentPlayer;
        char w = checkWinner(board, size, targetLength);
        int h = 0;
        if (w == currentPlayer) {
            h = 2000000000; // Immediate win
        }
        else {
            // Check if blocks opponent win
            board[m] = oppPlayer;
            w = checkWinner(board, size, targetLength);
            if (w == oppPlayer) {
                h = 400000000; // Block
            } else {
                h = evaluate(board); // Fallback to eval
            }
            board[m] = currentPlayer; // Restore
        }
        board[m] = ' '; // Undo
        return h;
    };

    // Sort based on heuristic: descending for max, ascending for min
    std::sort(moves.begin(), moves.end(), [&](int a, int b) {
        int ha = move_heuristic(a);
        int hb = move_heuristic(b);
        return isMax ? (ha > hb) : (ha < hb);
    });

    int best;
    if (isMax) {
        best = INT_MIN;
        for (int move : moves) {
            board[move] = currentPlayer;
            uint64_t new_hash = hash ^ zobrist_keys[move][currentPlayer == 'x' ? 0 : 1];
            int score = search(board, new_hash, currentDepth + 1, maxDepth_total, nextPlayer, alpha, beta);
            board[move] = ' ';
            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (alpha >= beta) {
                break;
            }
        }
    }
    else {
        best = INT_MAX;
        for (int move : moves) {
            board[move] = currentPlayer;
            uint64_t new_hash = hash ^ zobrist_keys[move][currentPlayer == 'x' ? 0 : 1];
            int score = search(board, new_hash, currentDepth + 1, maxDepth_total, nextPlayer, alpha, beta);
            board[move] = ' ';
            best = std::min(best, score);
            beta = std::min(beta, best);
            if (alpha >= beta) {
                break;
            }
        }
    }

    // Store in TT
    int flag;
    if (best <= orig_alpha) {
        flag = 2; // upperbound
    }
    else if (best >= orig_beta) {
        flag = 1; // lowerbound
    }
    else {
        flag = 0; // exact
    }
    {
        std::lock_guard<std::mutex> lock(tt_mutex);
        TTEntry& entry = transposition_table[hash];
        if (entry.depth == -1 || currentDepth >= entry.depth) { // Replace if new or deeper or equal
            entry.hash_key = hash;
            entry.depth = maxDepth_total - currentDepth;
            entry.score = best;
            entry.flag = flag;
        }
    }

    return best;
}

long long MiniMax::evaluate(const std::vector<char>& board) {
    return score_for(board, me) - score_for(board, opponent);
}

long long MiniMax::score_for(const std::vector<char>& board, char player) {
    char opp = (player == 'x' ? 'o' : 'x');
    long long score = 0;

    // Rows
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c <= size - targetLength; ++c) {
            int count_player = 0, count_opp = 0;
            for (int i = 0; i < targetLength; ++i) {
                char cell = board[r * size + c + i];
                if (cell == player) ++count_player;
                else if (cell == opp) ++count_opp;
            }
            if (count_opp == 0) score += line_score[count_player];
        }
    }

    // Columns
    for (int c = 0; c < size; ++c) {
        for (int r = 0; r <= size - targetLength; ++r) {
            int count_player = 0, count_opp = 0;
            for (int i = 0; i < targetLength; ++i) {
                char cell = board[(r + i) * size + c];
                if (cell == player) ++count_player;
                else if (cell == opp) ++count_opp;
            }
            if (count_opp == 0) score += line_score[count_player];
        }
    }

    // Diagonals (top-left to bottom-right)
    for (int r = 0; r <= size - targetLength; ++r) {
        for (int c = 0; c <= size - targetLength; ++c) {
            int count_player = 0, count_opp = 0;
            for (int i = 0; i < targetLength; ++i) {
                char cell = board[(r + i) * size + (c + i)];
                if (cell == player) ++count_player;
                else if (cell == opp) ++count_opp;
            }
            if (count_opp == 0) score += line_score[count_player];
        }
    }

    // Anti-diagonals (top-right to bottom-left)
    for (int r = 0; r <= size - targetLength; ++r) {
        for (int c = targetLength - 1; c < size; ++c) {
            int count_player = 0, count_opp = 0;
            for (int i = 0; i < targetLength; ++i) {
                char cell = board[(r + i) * size + (c - i)];
                if (cell == player) ++count_player;
                else if (cell == opp) ++count_opp;
            }
            if (count_opp == 0) score += line_score[count_player];
        }
    }

    return score;
}

int MiniMax::makeMove(const std::vector<char>& board, char me, int size, int targetLength) {
    this->me = me;
    this->size = size;
    this->targetLength = targetLength;
    opponent = (me == 'x' ? 'o' : 'x');

    transposition_table.clear();

    // Set line_score based on size
    long long base = 10LL; // 10 is pretty much max accuracy but risky when compute is limited
        if (size > 7) {
        if (targetLength <= 4) base = 10LL;
        else if (targetLength == 5) base = 4LL;
        else if (targetLength == 6) base = 4LL;
        else if (targetLength == 7) base = 3LL;
        else base = 2LL;
    }
    line_score[0] = 0;
    line_score[1] = 1;
    for (int i = 2; i < 11; ++i) {
        line_score[i] = line_score[i-1] * base;
    }

    uint64_t initial_hash = 0;
    int len = size * size;
    for (int i = 0; i < len; ++i) {
        if (board[i] == 'x') {
            initial_hash ^= zobrist_keys[i][0];
        } else if (board[i] == 'o') {
            initial_hash ^= zobrist_keys[i][1];
        }
    }

    int empty = 0;
    for (char c : board) {
        if (c == ' ') ++empty;
    }

    std::vector<int> moves;
    for (int i = 0; i < len; ++i) {
        if (board[i] == ' ') moves.push_back(i);
    }

    // Initial sort by distance to center
    int center_r = size >> 1; // same as /2
    int center_c = size >> 1; // same as /2
    auto dist = [&](int pos) {
        int r = pos / size;
        int c = pos % size;
        return std::abs(r - center_r) + std::abs(c - center_c);
    };
    std::sort(moves.begin(), moves.end(), [&](int a, int b) {
        return dist(a) < dist(b);
    });

    auto start_time = std::chrono::steady_clock::now();
    double multiplier = size > 4 ? (size > 6 ? 5.0 : 4.0) : 3.0; // Initial conservative EBF guess
    double prev_time_for_depth = 0.0;
    unsigned previous_elapsed = 0U;

    int best_move = -1;
    int best_score = INT_MIN;
    (void)best_score; // For compiler warnings to stop complaining
    std::vector<int> move_scores(moves.size(), INT_MIN); // For reordering

    for (int depth = 1; ; ++depth) {
        // Reorder moves based on previous scores (best first)
        std::vector<std::pair<int, int>> ordered_pairs;
        for (size_t i = 0; i < moves.size(); ++i) {
            ordered_pairs.emplace_back(-move_scores[i], moves[i]); // Negative for descending sort
        }
        std::sort(ordered_pairs.begin(), ordered_pairs.end());
        std::vector<int> current_moves;
        for (const auto& p : ordered_pairs) {
            current_moves.push_back(p.second);
        }

        // Threaded search for this depth
        std::vector<std::pair<int, int>> results(moves.size(), {-1, INT_MIN});
        std::vector<std::thread> threads;
        for (size_t idx = 0; idx < current_moves.size(); ++idx) {
            threads.emplace_back([&, idx]() {
                std::vector<char> thread_board = board;
                int move = current_moves[idx];
                thread_board[move] = me;
                uint64_t new_hash = initial_hash ^ zobrist_keys[move][me == 'x' ? 0 : 1];
                int score = search(thread_board, new_hash, 1, depth, opponent, INT_MIN, INT_MAX);
                results[idx] = {move, score};
            });
        }
        for (auto& th : threads) {
            th.join();
        }

        // Update best and move_scores
        int this_best_score = INT_MIN;
        int this_best_move = -1;
        std::fill(move_scores.begin(), move_scores.end(), INT_MIN);
        for (const auto& res : results) {
            if (res.second > this_best_score) {
                this_best_score = res.second;
                this_best_move = res.first;
            }
            // Find original index
            auto it = std::find(moves.begin(), moves.end(), res.first);
            if (it != moves.end()) {
                size_t orig_idx = it - moves.begin();
                move_scores[orig_idx] = res.second;
            }
        }
        best_score = this_best_score;
        best_move = this_best_move;

        // Check time
        auto now = std::chrono::steady_clock::now();
        unsigned elapsed = std::chrono::duration_cast<std::chrono::microseconds>(now - start_time).count();
        unsigned time_for_this_depth = elapsed - previous_elapsed;
        previous_elapsed = elapsed;

        if (elapsed >= TIME_LIMIT_US) {
            std::cout << elapsed << " μs" << std::endl;
            std::cout << "depth reached: " << depth << std::endl;
            break;
        }

        // Adaptive estimate
        double d_time_this = static_cast<double>(time_for_this_depth);
        double d_prev_time = static_cast<double>(prev_time_for_depth);
        if (depth > 1 && d_prev_time > 0.0) {
            double observed_ratio = d_time_this / d_prev_time;
            if (observed_ratio < 1.0) observed_ratio = 1.0; // Avoid underest
            multiplier = (multiplier + observed_ratio) / 2.0; // Smooth average
            if (multiplier > 8.0) multiplier = 8.0; // Cap for safety
            if (multiplier < 1.5) multiplier = 1.5; // Min to push computation
        }
        prev_time_for_depth = time_for_this_depth;

        unsigned estimated_next = static_cast<unsigned>(d_time_this * multiplier);
        if (elapsed + estimated_next >= TIME_LIMIT_US) {
            std::cout << elapsed << " μs" << std::endl;
            std::cout << "depth reached: " << depth << std::endl;
            break;
        }

        if (depth >= empty) {
            std::cout << elapsed << " μs" << std::endl;
            std::cout << "depth reached: " << depth << " (maximum)" << std::endl;
            break; // Max possible
        }
    }

    if (best_move == -1 && !moves.empty()) {
        best_move = moves[0]; // Fallback
    }

    return best_move;
}


int Human::makeMove(const std::vector<char>&, char, int size, int) {
    std::map<std::string, int> coordMap;
    // Create coordinate mapping (a0, b1, etc.)
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            std::string coord = std::string(1, 'a' + y) + std::to_string(x);
            coordMap[coord] = y * size + x;
        }
    }

    std::string input;
    while (true) {
        std::cout << "Your turn (enter coordinate like a0, b1, etc.): ";
        std::cin >> input;
        for (char &c : input) c = ::tolower(c); // Convert to lowercase

        if (coordMap.find(input) != coordMap.end()) {
            int movePos = coordMap[input];
            // Optionally reprompt user on illegal move; currently disabled. Human will be disqualified instead now.
            /* if (board[movePos] == ' ') */ return movePos;
            // std::cout << "That spot is already taken!\n";
        } else {
            std::cout << "Invalid input! Please enter a coordinate like a0, b1, etc.\n";
        }
    }
}


int Random::makeMove(const std::vector<char>& board, char, int, int) {
    std::vector<int> availableMoves;
    for (int i = 0; i < static_cast<int>(board.size()); i++) {
        if (board[i] == ' ') {
            availableMoves.push_back(i);
        }
    }
    if (!availableMoves.empty()) {
        int randomIndex = std::rand() % availableMoves.size();
        return availableMoves[randomIndex];
    }
    return -1; // Shouldn't happen since game checks for full board first
}
