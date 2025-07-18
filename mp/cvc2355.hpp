#include "Ai.hpp"
#include <stdlib.h>

// ai sucht ein feld mit seinem zeichen. probiert erst links dann rechts ein neues zu setzen.
// wenn es nicht klappt dann zum nächsten feld.
// wenn alle nicht klappen, oder noch kein feld gesetzt wurde, nimmt es das erst beste feld
class Ai_cvc2355 : public Ai
{

private:

public:



    int makeMove(char* field, char me, int size, int targetLength) override
    {
        // this is the block bot
        
        int move = (size * size) / 2;
        char other = 'x';
        if(me == 'x') other = 'o';
        // find cells of the others
        

        int start = -1;
        int end = -1;
        int curr = 0;
        int dir = -1;
        for(int i = 0; i < size*size; i++){
            if(field[i] == other){
                int row = i / size;
                int col = i % size;
        
                // check horizontal (right)
                int j = 1;
                while (col + j < size && field[i + j] == other && j < targetLength) {
                    j++;
                }
                if(curr < j){
                    curr = j;
                    start = i;
                    end = i + j - 1;
                    dir = 0;
                }
        
                // check vertical (down)
                j = 1;
                while (row + j < size && field[i + j*size] == other && j < targetLength) {
                    j++;
                }
                if(curr < j){
                    curr = j;
                    start = i;
                    end = i + (j - 1) * size;
                    dir = 1;
                }

                // check diagonal (down-right)
                j = 1;
                while (row + j < size && col + j < size && field[i + j * (size + 1)] == other && j < targetLength) {
                    j++;
                }
                if(curr < j){
                    curr = j;
                    start = i;
                    end = i + (j - 1) * (size + 1);
                    dir = 2;
                }

                // check diagonal (down-left)
                j = 1;
                while (row + j < size && col - j >= 0 && field[i + j * (size - 1)] == other && j < targetLength) {
                    j++;
                }
                if(curr < j){
                    curr = j;
                    start = i;
                    end = i + (j - 1) * (size - 1);
                    dir = 3;
                }
            }
        }

        if(start != -1){
            if(dir == 0){
                // check for a free left
                if(start % size > 0 && field[start - 1] == ' ') return start - 1;
                // check for right
                if((end % size) < size - 1 && field[end + 1] == ' ') return end + 1;
            }
            if(dir == 1){
                // check for above
                if(start / size > 0 && field[start - size] == ' ') return start - size;
                // check below
                if((end / size) < size - 1 && field[end + size] == ' ') return end + size;
            }
            if(dir == 2){
                // check for top-left
                if(start / size > 0 && start % size > 0 && field[start - (size + 1)] == ' ') return start - (size + 1);
                // check for bottom-right
                if((end / size) < size - 1 && (end % size) < size - 1 && field[end + (size + 1)] == ' ') return end + (size + 1);
            }
            if(dir == 3){
                // check for top-right
                if(start / size > 0 && start % size < size - 1 && field[start - (size - 1)] == ' ') return start - (size - 1);
                // check for bottom-left
                if((end / size) < size - 1 && (end % size) > 0 && field[end + (size - 1)] == ' ') return end + (size - 1);
            }
        }


        while(field[move] != ' '){
            move++;
            move = move % (size * size);
        }
        return move;
    

}
};