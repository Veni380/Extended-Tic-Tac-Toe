#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <vector>
#include <map>
#include <ctime>
#include <memory>

#include "players.hpp"


class ExtendedTicTacToe {
private:
    int boardSize;
    int winLength;
    std::vector<char> board;
    std::map<std::string, int> coordMap;
    std::unique_ptr<Player> playerX;
    std::unique_ptr<Player> playerO;
    
    void initializeBoard();
    
    void printBoard();

public:
    ExtendedTicTacToe(int size, int length, std::unique_ptr<Player> p1, std::unique_ptr<Player> p2)
               : boardSize(size), winLength(length), playerX(std::move(p1)), playerO(std::move(p2))
    {
        std::srand(std::time(0));
        initializeBoard();
    }
    void play();
};

#endif // TICTACTOE_H