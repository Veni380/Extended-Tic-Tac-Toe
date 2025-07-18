#ifndef DI_H
#define DI_H
#include "Ai.hpp"


/**
 * Dumb Intelligence
 * Just goes one moa in each row
 */
class Di : public Ai {
    int i;
public:
    Di(int startInRow, int dimension) {
        i = startInRow * dimension;
    }
    int makeMove(char* field, char me, int size, int targetLength) override
    {
        // Oben links uns setzten
        field[3] = me;
        return i++;
    }
};



#endif //DI_H
