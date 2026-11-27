#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include "Arena.h"
#include "Bot.h"
#include <vector>

class GameEngine {
private:
    Arena& arena;
    Bot& bot;
    Position exitPos;
    int maxTicks;

    bool isWithinBounds(int x, int y) const;
    bool canEnter(int x, int y) const;
    // Calculeaza toate distantele dintr-un punct folosind BFS
    std::vector<std::vector<int>> calculateDistances(Position from);

public:
    GameEngine(Arena& a, Bot& b, Position exit, int mTicks);
    // Functia care decide urmatoarea miscare optima
    Position getNextBestMove(int currentTick);
};

#endif