#ifndef HELPER_H
#define HELPER_H

#include <vector>


bool isValidMove(const std::vector<char>& board, int pos);

bool checkLine(const std::vector<char>& board, int start, int step, char player, int winLength);

char checkWinner(const std::vector<char>& board, int boardSize, int winLength);

bool isBoardFull(const std::vector<char>& board);

int enterIntInRange(int min, int max, const char* prompt);

#endif // HELPER_H