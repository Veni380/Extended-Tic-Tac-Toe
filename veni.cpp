// My Bot: Base class, not yet implemented
class MyBot : public Player {
private:
    char me;
    int dimension;
    int targetLength;
    const int MAX_BRANCHES = 1000000;
    int depth;

    // Returns -1, 0, 1
    int scoreOf(const std::vector<char>& board) {
        return 0; // TBD
    }

public:
    MyBot() = default;
    int makeMove(const std::vector<char>& board, char me, int dimension, int targetLength) override {
        this->me = me;
        this->dimension = dimension;
        this->targetLength = targetLength;

        // Starting bestMove at -1 for the case that
        // board is full and no move is possible
        int bestMove = -1; // Saves best move
        int bestScore = -2; // -1: loss, 0: draw, 1: win
        // Starting at -2: In case all moves lose, programm still needs to make a move so the first -1 move will be played

        int len = dimension * dimension;
        for (int i = 0; i < len; i++) {
            if (board[i] == ' ') {
                int score = scoreOf(board);
                if (score > bestScore) {
                    bestMove = i;
                    bestScore = score;
                }
            }
        }
        return bestMove; // if board is full, no moves possible, return error value -1
    }
};