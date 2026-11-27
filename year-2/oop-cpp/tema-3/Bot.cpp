#include "Bot.h"

Bot::Bot(Position start) : pos(start), score(0), multiplier(1), hasJump(false) {}

void Bot::move(Position newPos, std::string cellType)
{
    pos = newPos;
    // Nu facem nimic daca celula e goala sau invalida
    if (cellType.empty() || cellType == "0" || cellType == "E")
        return;

    // Verificam daca celula contine puncte
    if (isdigit(cellType[0]))
    {
        score += (long)std::stoi(cellType) * multiplier;
    }
    else if (cellType == "D")
    {
        multiplier *= 2;
    }
    else if (cellType == "T")
    {
        multiplier *= 3;
    }
    else if (cellType == "J")
    {
        hasJump = true; // Deblocheaza abilitatea de jump
    }
}