// Tic Tac Toe game implementation for testing bot players
// Add to this your own Player child class with your own algorithm.

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <iomanip>
#include <memory>

#include "tictactoe.hpp"
#include "helper.hpp"


void ExtendedTicTacToe::initializeBoard() {
    board = std::vector<char>(boardSize * boardSize, ' ');
    coordMap.clear();
    
    // Create coordinate mapping (a1, b2, etc.)
    for (int y = 0; y < boardSize; y++) {
        for (int x = 0; x < boardSize; x++) {
            std::string coord = std::string(1, 'a' + y) + std::to_string(x);
            coordMap[coord] = y * boardSize + x;
        }
    }
}

void ExtendedTicTacToe::printBoard() {
    // Print column numbers
    std::cout << "   ";
    for (int x = 0; x < boardSize; x++) {
        std::cout << std::setw(3) << x << "  ";
    }
    std::cout << "\n";
    
    // Print each row
    for (int y = 0; y < boardSize; y++) {
        // Print row letter
        std::cout << std::string(1, 'a' + y) << "  ";
        
        // Print cells
        for (int x = 0; x < boardSize; x++) {
            std::cout << std::setw(3) << board[y * boardSize + x] << " ";
            if (x < boardSize - 1) std::cout << "|";
        }
        std::cout << "\n";
        
        // Print horizontal divider
        if (y < boardSize - 1) {
            std::cout << "   ";
            for (int x = 0; x < boardSize; x++) {
                std::cout << "----";
                if (x < boardSize - 1) std::cout << "+";
            }
            std::cout << "\n";
        }
    }
    std::cout << "\n";
}

void ExtendedTicTacToe::play() {
    bool playerXTurn = true;
    
    while (true) {
        printBoard();
        
        if (playerXTurn) {
            int move = playerX->makeMove(board, 'x', boardSize, winLength);
            if (!isValidMove(board, move)) {
                std::cout << "Illegal move. Player X disqualified!" << std::endl;
                return;
            }
            board[move] = 'x';
            int x = move % boardSize;
            char y = move / boardSize + 'a';
            std::cout << "Player X: " << y << x << std::endl;
        }
        else {
            int move = playerO->makeMove(board, 'o', boardSize, winLength);
            if (!isValidMove(board, move)) {
                std::cout << "Illegal move. Player O disqualified!" << std::endl;
                return;
            }
            board[move] = 'o';
            int x = move % boardSize;
            char y = move / boardSize + 'a';
            std::cout << "Player O: " << y << x << std::endl;
        }

        char winner = checkWinner(board, boardSize, winLength);
        if (winner != ' ') {
            printBoard();
            std::cout << "Player " << winner << " wins!\n";
            return;
        }
        
        if (isBoardFull(board)) {
            printBoard();
            std::cout << "It's a draw!\n";
            return;
        }
        
        playerXTurn = !playerXTurn;
    }
}

int main() {
    int size = enterIntInRange(3, 10, "board size");
    int length = enterIntInRange(3, size, "winning length");
    std::cout << std::endl;

    // Create players, you can change these to have different players
    auto playerX = std::make_unique<MiniMax>();   // <Human> / <Random> / <MiniMax>(ms)
    auto playerO = std::make_unique<MiniMax>(); // <Human> / <Random> / <MiniMax>(ms)

    ExtendedTicTacToe game(size, length, std::move(playerX), std::move(playerO));
    game.play();
    return 0;
}