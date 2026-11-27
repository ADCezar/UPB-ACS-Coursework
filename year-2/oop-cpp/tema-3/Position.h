#ifndef POSITION_H
#define POSITION_H

// Structura Position gestioneaza coordonatele (x, y).

struct Position
{
    int x, y;

    // Constructor cu lista de initializare pentru performanta
    Position(int _x = 0, int _y = 0) : x(_x), y(_y) {}

    // Supraincarcarea operatorului == pentru a putea compara doua pozitii direct
    bool operator==(const Position &other) const
    {
        return x == other.x && y == other.y;
    }
};

#endif