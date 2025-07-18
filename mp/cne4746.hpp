#include <vector>
#include <set>
#include <iostream>
#include <memory>
#include <algorithm>
#include <cstdint>
#include <cstring>

#include "Ai.hpp"

class Ai_cne4746 : public Ai {

    typedef enum dir {hor, ver, diTB, diBT} dir;

    typedef struct line_t {
        dir cdir;
        int start;
        int len;
        std::set<int> points;

        bool operator<(const line_t& other) const {
            if (start != other.start) return start < other.start;
            if (len != other.len) return len < other.len;
            return points < other.points;
        }

    }line_t;

public:

    std::tuple<std::set<line_t>, std::set<line_t>> getLineSet(char* field, char me, int size, int){
        std::vector<int> free = std::vector<int>{};
        for(int i = 0; i < size*size; i++){
            if(field[i] == ' '){
                free.push_back(i);
            }
        }

        #ifdef PRINT
        //iter hori:
        std::cout << " \thori" << std::endl;
        for(int li = 0; li < size; li++){
            char f;
            for(int i = 0; i < size; i++){
                f = field[size*li + i];
                std::cout << f;
            }
            std::cout << std::endl;
        }
        #endif


        std::set<line_t> selfLines;
        std::set<line_t> otherLines;

        char other = (me == 'x') ? 'o' : 'x';

        // Horizontal
        for(int row = 0; row < size; row++){
            int start = -1, len = 0;
            std::set<int> points;
            char last = ' ';
            for(int col = 0; col < size; col++){
                int idx = row * size + col;
                char f = field[idx];
                if(f == me) {
                    if(last != me) {start = idx; len = 1; points = {idx}; }
                    else { len++; points.insert(idx); }
                } else {
                    if(len > 1) selfLines.insert({hor, start, len, points});
                    len = 0; points.clear();
                }
                last = f;
            }
            if(len >= 1) selfLines.insert({ver, start, len, points});

            //enemy
            start = -1; len = 0; points.clear(); last = ' ';
            for(int col = 0; col < size; col++){
                int idx = row * size + col;
                char f = field[idx];
                if(f == other) {
                    if(last != other) { start = idx; len = 1; points = {idx}; }
                    else { len++; points.insert(idx); }
                } else {
                    if(len > 1) otherLines.insert({hor, start, len, points});
                    len = 0; points.clear();
                }
                last = f;
            }
            if(len >= 1) otherLines.insert({hor, start, len, points});
        }

        // Vertical
        for(int col = 0; col < size; col++){
            int start = -1, len = 0;
            std::set<int> points;
            char last = ' ';
            for(int row = 0; row < size; row++){
                int idx = row * size + col;
                char f = field[idx];
                if(f == me) {
                    if(last != me) { start = idx; len = 1; points = {idx}; }
                    else { len++; points.insert(idx); }
                } else {
                    if(len > 1) selfLines.insert({ver, start, len, points});
                    len = 0; points.clear();
                }
                last = f;
            }
            if(len >= 1) selfLines.insert({ver, start, len, points});

            //enemy
            start = -1; len = 0; points.clear(); last = ' ';
            for(int row = 0; row < size; row++){
                int idx = row * size + col;
                char f = field[idx];
                if(f == other) {
                    if(last != other) { start = idx; len = 1; points = {idx}; }
                    else { len++; points.insert(idx); }
                } else {
                    if(len > 1) otherLines.insert({ver, start, len, points});
                    len = 0; points.clear();
                }
                last = f;
            }
            if(len >= 1) otherLines.insert({ver, start, len, points});
        }

        // Diagonal Top-Left to Bottom-Right
        for(int k = 0; k <= 2*(size-1); k++){
            int start = -1, len = 0;
            std::set<int> points;
            char last = ' ';
            for(int row = 0; row < size; row++){
                int col = k - row;
                if(col >= 0 && col < size){
                    int idx = row * size + col;
                    char f = field[idx];
                    if(f == me) {
                        if(last != me) { start = idx; len = 1; points = {idx}; }
                        else { len++; points.insert(idx); }
                    } else {
                        if(len > 1) selfLines.insert({diTB, start, len, points});
                        len = 0; points.clear();
                    }
                    last = f;
                }
            }
            if(len >= 1) selfLines.insert({diTB, start, len, points});

            //enemy
            start = -1; len = 0; points.clear(); last = ' ';
            for(int row = 0; row < size; row++){
                int col = k - row;
                if(col >= 0 && col < size){
                    int idx = row * size + col;
                    char f = field[idx];
                    if(f == other) {
                        if(last != other) { start = idx; len = 1; points = {idx}; }
                        else { len++; points.insert(idx); }
                    } else {
                        if(len > 1) otherLines.insert({diTB, start, len, points});
                        len = 0; points.clear();
                    }
                    last = f;
                }
            }
            if(len >= 1) otherLines.insert({diTB, start, len, points});
        }

        // Diagonal Bottom-Left to Top-Right
        for(int k = 1-size; k < size; k++){
            int start = -1, len = 0;
            std::set<int> points;
            char last = ' ';
            for(int row = 0; row < size; row++){
                int col = row + k;
                if(col >= 0 && col < size){
                    int idx = row * size + col;
                    char f = field[idx];
                    if(f == me) {
                        if(last != me) { start = idx; len = 1; points = {idx}; }
                        else { len++; points.insert(idx); }
                    } else {
                        if(len > 1) selfLines.insert({diBT, start, len, points});
                        len = 0; points.clear();
                    }
                    last = f;
                }
            }
            if(len >= 1) selfLines.insert({diBT, start, len, points});

            //enemy
            start = -1; len = 0; points.clear(); last = ' ';
            for(int row = 0; row < size; row++){
                int col = row + k;
                if(col >= 0 && col < size){
                    int idx = row * size + col;
                    char f = field[idx];
                    if(f == other) {
                        if(last != other) { start = idx; len = 1; points = {idx}; }
                        else { len++; points.insert(idx); }
                    } else {
                        if(len > 1) otherLines.insert({diBT, start, len, points});
                        len = 0; points.clear();
                    }
                    last = f;
                }
            }
            if(len >= 1) otherLines.insert({diBT, start, len, points});
        }

        #ifdef PRINT
        // Print self lines
        std::cout << "Self lines:\n";
        for(const auto& l : selfLines) {
            std::cout << "DIR: " << l.cdir << " Start: " << l.start << ", Len: " << l.len << ", Points: ";
            for(int p : l.points) std::cout << p << " ";
            std::cout << "\n";
        }

        // Print enemy lines
        std::cout << "Enemy lines:\n";
        for(const auto& l : otherLines) {
            std::cout << "DIR: " << l.cdir << " Start: " << l.start << ", Len: " << l.len << ", Points: ";
            for(int p : l.points) std::cout << p << " ";
            std::cout << "\n";
        }
        #endif

        return std::tuple<std::set<line_t>, std::set<line_t>>{selfLines, otherLines};
    }

    //-999..999
    double positionEval(std::tuple<std::set<line_t>, std::set<line_t>> posIn, char, int size, int targetLength){
        std::set<line_t> selfLines = std::get<0>(posIn);
        std::set<line_t> otherLines = std::get<1>(posIn);

        double sum = 0;
        int maxLen = 0;
        int maxLenOther = 0;

        for(line_t l: selfLines){
            if(l.len == targetLength){//win
                return 9999;
            } else if (l.len == targetLength-1){
                sum += 500;
            } else if (l.len == targetLength-2){
                sum += 200;
            }

            if(l.cdir == diTB || l.cdir == diBT){//max diagonals
                sum += 10;
            }
            if(l.len > maxLen){//add points for len
                maxLen = l.len;
            }

            sum += l.len*10;

            for(int p: l.points){//look at center
                if(p == (size*size) / 2){
                    //sum += 750;
                }
                if((p%size <= size/3.0 || p%size >= (2.0*size)/3.0) && p<=2*size){
                    sum-=275;
                } else if((p%size <= size/3.0 || p%size >= (2.0*size)/3.0) && p>=(size-2)*size) {
                    sum-=275;
                } else {
                    sum -= 1;
                }

                if(p >= ((size*size)/2)-size && p <= ((size*size)/2)+size){
                    sum+=5;
                }
            }
        }

        for(const line_t& l : otherLines){
            if(l.len == targetLength-1) sum -= 200;
            else if(l.len == targetLength-2) sum -= 20;
            if(l.cdir == diTB || l.cdir == diBT) sum -= 1;
            sum -= l.len;
        }

        sum += maxLen*10;
        sum -= maxLenOther*5;

        return sum;

        /*
         * before:
           * check for all moves
           * give all lines (self and enemy)
           * check missing connectors for lines
         * eval:
         * check if has winning move? X
         * check if enemy has winning move?
           * block if possible
           * else block threads
           * minimizen enemy connection
         * check for many points in the middle and edge X
         * has a lot of diagonals X
         * max len X
         * has create connector?
        */
    }

    int makeMove(char* field, char me, int size, int targetLength) override {
        #ifdef FUCK
            for(int i = 0; i < size; i++){
                field[i] = me;
            }
            int pos = 0;
            while(field[pos] != ' ') {
                pos++;
            }
            return pos;
        #endif

        char other = (me=='x')?'o':'x';

        std::vector<int> free = std::vector<int>{};
        for(int i = 0; i < size*size; i++){
            if(field[i] == ' '){
                free.push_back(i);
            }
        }

        std::vector<double> evals(free.size());
        for(size_t i = 0; i < free.size(); i++){
            evals.at(i) = 0;
        }

        char* newBoard = (char*)malloc(sizeof(char)*size*size);
        for(size_t i = 0; i < free.size(); i++){
            std::memcpy(newBoard, field, sizeof(char)*size*size);
            newBoard[free[i]] = me;
            evals.at(i) = positionEval(getLineSet(newBoard, me, size, targetLength),
                    me,
                    size,
                    targetLength);
        }

            double sum = 0.0;
            double avgEval = 0.0;
            for(double e: evals){
                sum += e;
            }
            avgEval = sum/(double)evals.size();

            for(size_t i = 0; i < evals.size(); i++){
                if(evals.at(i) < avgEval){
                    evals.at(i) = -999;
                }
            }

            for(size_t i = 0; i < evals.size(); i++){
                if(evals.at(i) < avgEval) { continue; }

                char* newNewBoard = (char*)calloc(size*size, sizeof(char));
                std::memcpy(newNewBoard, field, sizeof(char)*size*size);
                newNewBoard[free[i]] = me;
                std::vector<int> free2 = std::vector<int>{};
                for(int i = 0; i < size*size; i++){
                    if(newNewBoard[i] == ' '){
                        free2.push_back(i);
                    }
                }

                for(size_t j = 0; j < free2.size(); j++){
                    newNewBoard[free2[j]] = other;
                    double res = positionEval(getLineSet(newNewBoard, other, size, targetLength),
                        other,
                        size,
                        targetLength);
                    //FUCK FUCK
                    if(res >= 999 && evals.at(i) < 999){
                        res *= 2;
                    }
                    evals.at(i) -= res/(free.size());
                    //FUCK FUCK
                    newNewBoard[free2[j]] = ' ';
                }

                std::free(newNewBoard);
            }


        double maxVal = 0.0;
        int index = 0;
        for(size_t i = 0; i < free.size(); i++){
            if(evals.at(i) >= maxVal){
                maxVal = evals.at(i);
                index = i;
            }
        }

        #ifdef PRINTO
            std::cout << "eval:" << evals.at(index) << std::endl;
            std::cout << "index:" << free.at(index) << std::endl;
            std::cout << "index in free:" << (index) << std::endl;
        #endif
        return free.at(index);

        //return free.empty() ? 0 : free[0];
    }
};
