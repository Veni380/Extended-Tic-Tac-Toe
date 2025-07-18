#include <iostream>
#include <stdexcept>
#include <string>
#include <memory>
#include <string>
#include <thread>
#include <cstdlib>
#include <iostream>

#include "Ai.hpp"
#include "Di.hpp"
#include "ChatGPT_simple.hpp"
#include "ChatGPT_smart.hpp"
#include "cvc2355.hpp"
#include "cne4746.hpp"
#include "ctu2471.hpp"

using std::cout, std::endl;


struct Event {
    bool IsDraw = false;
    Ai* Winner = nullptr;
    char WinningChar = 0;
    std::string Message;
};

class TicTacKnowException : public std::runtime_error
{
public:
    Ai* player;
    char symbol;

    TicTacKnowException(Ai* player, char symbol, const std::string& message)
        : std::runtime_error(message), player(player), symbol(symbol) {}
};

class IllegalMove : public TicTacKnowException
{
public:
    int moveIndex;

    IllegalMove(Ai* player, char symbol, int moveIndex, const std::string& message)
        : TicTacKnowException(player, symbol, message), moveIndex(moveIndex) {}
};

class PlayerCausedException : public TicTacKnowException
{
public:
    PlayerCausedException(Ai* player, char symbol, const std::string& message)
        : TicTacKnowException(player, symbol, message) {}
};

int PlayerMakesMove(Ai* player, char piece, char* originalField, char* fieldCopy, int dimension, int targetLength)
{
    try
    {
        int move = player->makeMove(fieldCopy, piece, dimension, targetLength);
        if (move < 0 || move >= (dimension * dimension) || originalField[move] != ' ')
        {
            // Check for illegal move
            throw IllegalMove(player, piece, move, "Illegal move attempted ( " + std::to_string(move) + " ).");
        }

        return move;
    }
    catch (const IllegalMove& e)
    {
        // No handling required
        throw;
    }
    catch (const std::exception& e)
    {
        // What have they done this time?
        throw PlayerCausedException(player, piece, std::string("AI crashed: ") + e.what());
    }
    catch (...)
    {
        // WtF, why would you just throw sth random?
        throw PlayerCausedException(player, piece, "AI made a bubu! (threw sth weirdge)");
    }
}

bool PlayerWon(char* field, int placedAt, char symbol, int dimension, int targetLength)
{
    int rowPlaced = placedAt / dimension;
    int colPlaced = placedAt % dimension;

    // Direction vectors: {rowDelta, colDelta}
    const int directions[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Diagonal \ down
        {1, -1}   // Diagonal /
    };

    for (auto& direction : directions)
    {
        int count = 1;

        // Check in the positive direction
        int rowCheck = rowPlaced + direction[0];
        int colCheck = colPlaced + direction[1];
        while (rowCheck >= 0 && rowCheck < dimension && colCheck >= 0 && colCheck < dimension && field[rowCheck * dimension + colCheck] == symbol)
        {
            ++count;
            rowCheck += direction[0];
            colCheck += direction[1];
        }

        // Check in the negative direction
        rowCheck = rowPlaced - direction[0];
        colCheck = colPlaced - direction[1];
        while (rowCheck >= 0 && rowCheck < dimension && colCheck >= 0 && colCheck < dimension && field[rowCheck * dimension + colCheck] == symbol)
        {
            ++count;
            rowCheck -= direction[0];
            colCheck -= direction[1];
        }

        if (count >= targetLength)
        {
            return true;
        }
    }

    return false;
}

bool PlayerMovesAndWins(
    Ai* player,
    char piece,
    char* field,
    char* fieldCopy,
    int dimension,
    int targetLength,
    int& movesMade)
{
    // reset board for next plaer
    std::copy(field, field + dimension * dimension, fieldCopy);

    // place the x/o
    int placedAt = PlayerMakesMove(player, piece, field, fieldCopy, dimension, targetLength);
    field[placedAt] = piece;
    // movesMade++;

    // check if player won and return that value
    return PlayerWon(field, placedAt, piece, dimension, targetLength);
}


void PrintField(Ai* x, Ai* o, char* field, int dimension, int targetLength)
{
    system("clear");
    cout << "x: '" << x ->GetClassName() << "' vs. o:' "  << o->GetClassName() << "'" << endl << endl;
    for (int i = 0; i < (dimension - 1) / 2; i++)
    {
        // First header half
        cout << ":::::";
    }
    cout << std::to_string(dimension) << "x" << std::to_string(dimension) << "," << std::to_string(targetLength);
    for (int i = 0; i < (dimension - 1) / 2; i++)
    {
        // 2nd header half
        cout << ":::::";
    }
    cout << std::endl;

    for (int j = 0; j < dimension; j++)
    {
        // erstes ausgeben | am anfang vermeiden
        cout << ":: " << field[j * dimension];
        for (int i = 1; i < dimension; i++)
        {
            std::cout << " | " << field[j * dimension + i];
        }
        cout << " ::" << std::endl;
    }

    for (int i = 0; i < dimension; i++)
    {
        // lower border
        cout << "^^^^^";
    }
    cout << "  " << std::endl;
}


Event Play(Ai* x, Ai* o, int dimension, int targetLength)
{
    int fieldCount = dimension * dimension;

    // "..safe" for auto deletion on end
    auto fieldSafe = std::make_unique<char[]>(fieldCount);
    auto fieldCopySafe = std::make_unique<char[]>(fieldCount);
    // w/o safe so that we dont have to `.get()` everywhere
    auto field = fieldSafe.get();
    auto fieldCopy = fieldCopySafe.get();
    // Empty bored
    std::fill_n(field, fieldCount, ' ');

    auto framerateInMs = 400;
    PrintField(x, o, field, dimension, targetLength);
    std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(framerateInMs));

    try
    {
        // more efficient to check for free spaces
        int movesMade = 0;
        bool isWinningMove = false;
        while (movesMade != (fieldCount /* ? */))
        {
            // x goes, first reset board, prompt to play
            isWinningMove = PlayerMovesAndWins(
                x, 'x',
                field, fieldCopy, dimension, targetLength,
                movesMade
            );
            movesMade++;

            PrintField(x, o, field, dimension, targetLength);
            std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(framerateInMs));

            if (isWinningMove)
            {
                return {
                    false,
                    x,
                    'x',
                    "By placing " + std::to_string(targetLength) + " in a row!"
                };
            }

            if(movesMade == fieldCount)
            {
                break;
            }

            // x didn't win, o get's a move
            isWinningMove = PlayerMovesAndWins(
                o, 'o',
                field, fieldCopy, dimension, targetLength,
                movesMade
            );
            movesMade++;


            PrintField(x, o, field, dimension, targetLength);
            std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(framerateInMs));

            if (isWinningMove)
            {
                return {
                    false,
                    o,
                    'o',
                    "By placing " + std::to_string(targetLength) + " in a row!"
                };
            }
        }

        // nobody won, it's a draw
        return {
            true,
            nullptr,
            0,
            "Draw, no one won!"
        };
    }
    catch (const TicTacKnowException& e)
    {
        Ai* winner = e.player == x ? o : x;
        char winnerChar = e.player == x ? 'o' : 'x';
        return {
            false,
            winner,
            winnerChar,
            "Player '" + std::string(1, e.symbol) + "', '" + e.player->GetClassName() + "' did something bad apparently: " + e.what()
        };
    }
}

int main(int argc, char *argv[])
{
    int dimensionToWin[20][2] = {
        {3, 3},
        {4, 3},
        {4, 4},
        {5, 4},
        {5, 5},
        {6, 4},
        {6, 5},
        {6, 6},
        {7, 5},
        {7, 6},
        {7, 7},
        {8, 6},
        {8, 7},
        {8, 8},
        {9, 7},
        {9, 8},
        {9, 9},
        {10, 8},
        {10, 9},
        {10, 10}
    };

    Ai* winner = nullptr;

    for (int i = 0; i < 20; i++)
    {
        int dimension = dimensionToWin[i][0];
        int target_length = dimensionToWin[i][1];

        Ai* firstAi = new Ai_cvc2355();
        Ai* secondAi = new Di(1, dimension);
        // initilize p1

        // Hinrunde
        auto event1 = Play(firstAi, secondAi, dimension, target_length);
        cout << "Settings: " << std::to_string(dimension) << "x" << std::to_string(dimension) << ", " << std::to_string(target_length)
            << "; Game 1 - Status: " << (event1.IsDraw ? "draw" : " winner: " + event1.Winner->GetClassName()) << std::endl
            << "\tReason: "<< event1.Message << std::endl;
        std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(1000));

        cout << "Press enter for second game!" << std::endl;
        char ch = std::cin.get();  // reads a single character

        // Rückrunde
        auto event2 = Play(secondAi, firstAi, dimension, target_length);
        cout << "Settings: " << std::to_string(dimension) << "x" << std::to_string(dimension) << ", " << std::to_string(target_length)
            << "; Game 1 - Status: " << (event2.IsDraw ? "draw" : " winner: " + event2.Winner->GetClassName()) << std::endl
            << "\tReason: "<< event2.Message << std::endl;

        std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(1000));

        bool bothDraw = event1.IsDraw && event2.IsDraw;
        bool oneWin = (event1.IsDraw && !event2.IsDraw) || (!event1.IsDraw && event2.IsDraw);
        bool bothWin = !event1.IsDraw && !event2.IsDraw;

        if (
            // bothDraw
            // || !oneWin 
            // || (bothDraw && (event1.Winner != event2.Winner))
            !(event1.Winner == event2.Winner || (event1.IsDraw && !event2.IsDraw) || (!event1.IsDraw && event2.IsDraw))
        )
        {
            // no winner decided yet, go next board
            cout << endl
                << "======================================" << std::endl
                << endl
                << "We have a draw." << endl
                << "Press enter to continue... "
            ;

            char ch = std::cin.get();  // reads a single character

            cout
                << endl
                <<  "======================================" << std::endl
                << endl
            ;

            continue;
        }

        // we have a winner!
        auto winnerEvent = event1.IsDraw ? event2 : event1;
        winner = winnerEvent.Winner;
        cout << "Someone won!" << endl << "\t" << winnerEvent.Message << endl;
        break;
    }

    if (winner != nullptr)
    {
        cout << "This guy won the game: " << winner->GetClassName() << endl;
        // todo fireworks in python
    }
    else
    {
        // todo wtf face in python
        cout << "After 20 rounds still a draw?!" << endl;
    }

    return 0;
}
