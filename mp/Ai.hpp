#ifndef AI_H
#define AI_H

class Ai
{
public:
    /**
     * Es wird zug pro zug diese Funktion aufgerufen.
     * x beginnt.
     *
     * Ziel ist, ein reihe zu haben, entweder gerade oder diagonal der länge "size"
     *
     * Ihr implementiert büdde die classe Ai_KENNUNG, wobei kennen eure Kennung ist - siehe beispiel unten.
     * Dort muss die makeMove methode überschrieben werden, und es wird runde pro runde das feld ausgegeben.
     * Der gewinner kriegt einen Erdnussriegel o. Ä. (angaben ohne gewähr)
     *
     * Wird ein illegaler move gemacht, z. B. über einem anderen geschrieben, dann ist man ausgeschieden und verliert.
     * Dauert ein Spielzug länger als 10ms (Zeit steht zur Debatte), ist man ebenfalls ausgeschieden
     *
     * Wie Gepsielt wird:
     *      Es wird AI vs AI gespielt, so lange bis es kein Unentschieden gibt.
     *      Dabei wird die dimension (size) des feldes immer um 1 erhöhrt
     *      1. Runde 3x3
     *      2. Runde 4x4
     *      3. Runde 5x5
     *      ..
     *      x. Runde 10x10 (max. 3 Spiele)
     *
     * @param field ein array der größe 0..size², oben links 0, oben rechts size -1, unten rechts size²-1
     * @param me entweder 'x' oder 'o', welcher spieler ihr seid
     * @param dimension Die größe des Tic-Tac-Toe feldes
     *      Bspw. 3 übergebnen wird haben wir ein 3x3 Feld
     * @param targetLength Die gewollte anzahl an "in a row" um zu gewinnen,
     *      Bspw: 4 == man muss 4 in einer reihe (horizontal, diagonal, vertikal) haben um zu gewinnen
     *
     * @return den index(!) wo ihr euer stück platzieren wollt
     */
    virtual int makeMove(char* field, char me, int dimension, int targetLength) = 0;

    
    virtual std::string GetClassName() const {
        return typeid(*this).name();
    }
};


#endif //AI_H
