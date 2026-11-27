#ifndef BOT_H
#define BOT_H

#include "Position.h"
#include <string>

class Bot
{
private:
    Position pos;   // Pozitia curenta
    long score;     // Scorul acumulat
    int multiplier; // Multiplicatorul
    bool hasJump;   // Daca a fost colectata abilitatea de jump

public:
    Bot(Position start = Position(0, 0));
    Position getPos() const { return pos; }
    long getScore() const { return score; }
    bool canJump() const { return hasJump; }

    // Actualizeaza starea botului in functie de celula pe care ajunge
    void move(Position newPos, std::string cellType);
};

#endif