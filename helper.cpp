#include <iostream>
#include <limits> // Needed for input validation

#include "helper.hpp"

bool isValidMove(const std::vector<char>& board, int pos) {
    return pos >= 0 && pos < (int)board.size() && board[pos] == ' ';
}

bool checkLine(const std::vector<char>& board, int start, int step, char player, int winLength) {
    int pos = start;
    int totalSize = board.size();

    for (int i = 0; i < winLength; i++) {
        if (pos >= totalSize || board[pos] != player) {
            return false;
        }
        pos += step;
    }
    return true;
}

char checkWinner(const std::vector<char>& board, int boardSize, int winLength) {
    // Check horizontal, vertical and diagonal lines
    const int directions[4] = {1, boardSize, boardSize + 1, boardSize - 1};
    
    for (int y = 0; y < boardSize; y++) {
        for (int x = 0; x < boardSize; x++) {
            int pos = y * boardSize + x;
            if (board[pos] == ' ') continue;
            
            char player = board[pos];
            
            // Check all directions
            for (int dir : directions) {
                // Check if we have enough space in this direction
                if (dir == 1 && x + winLength > boardSize) continue; // horizontal
                if (dir == boardSize && y + winLength > boardSize) continue; // vertical
                if (dir == boardSize + 1 && (x + winLength > boardSize || y + winLength > boardSize)) continue; // diagonal down
                if (dir == boardSize - 1 && (x - winLength + 1 < 0 || y + winLength > boardSize)) continue; // diagonal up
                
                if (checkLine(board, pos, dir, player, winLength)) {
                    return player;
                }
            }
        }
    }
    
    return ' '; // No winner yet
}

bool isBoardFull(const std::vector<char>& board) {
    for (char cell : board) {
        if (cell == ' ') {
            return false;  // Found an empty space → board is not full
        }
    }
    return true;  // No empty spaces → board is full
}

int enterIntInRange(int min, int max, const char* prompt) {
    int integer;
    while (true) {
        std::cout << "Enter " << prompt << " (" << min << "-" << max << "): ";
        if (!(std::cin >> integer)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (integer < min || integer > max) {
            std::cout << (char)(prompt[0] - 32) << &prompt[1] // Capitalize first letter
            << " must be between " << min << " and " << max << ".\n";
            continue;
        }
        break;
    }
    return integer;
}
