#include "GameEngine.h"
#include <queue>
#include <cmath>
#include <algorithm>

GameEngine::GameEngine(Arena &a, Bot &b, Position exit, int mTicks)
    : arena(a), bot(b), exitPos(exit), maxTicks(mTicks) {}

bool GameEngine::isWithinBounds(int x, int y) const
{
    return x >= 0 && x < arena.getHeight() && y >= 0 && y < arena.getWidth();
}

bool GameEngine::canEnter(int x, int y) const
{
    std::string cell = arena.getCell(x, y);
    // Celulele E (void), W (wall) si F (fire) blocheaza accesul direct
    return cell != "E" && cell != "W" && cell != "F";
}

std::vector<std::vector<int>> GameEngine::calculateDistances(Position from)
{
    int h = arena.getHeight(), w = arena.getWidth();
    std::vector<std::vector<int>> dist(h, std::vector<int>(w, -1));
    std::queue<Position> q;

    if (isWithinBounds(from.x, from.y))
    {
        q.push(from);
        dist[from.x][from.y] = 0;
    }

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    while (!q.empty())
    {
        Position curr = q.front();
        q.pop();
        for (int i = 0; i < 4; i++)
        {
            Position n1(curr.x + dx[i], curr.y + dy[i]);
            if (isWithinBounds(n1.x, n1.y) && canEnter(n1.x, n1.y) && dist[n1.x][n1.y] == -1)
            {
                dist[n1.x][n1.y] = dist[curr.x][curr.y] + 1;
                q.push(n1);
            }
            if (bot.canJump())
            {
                Position n2(curr.x + 2 * dx[i], curr.y + 2 * dy[i]);
                if (isWithinBounds(n2.x, n2.y) && canEnter(n2.x, n2.y) && dist[n2.x][n2.y] == -1)
                {
                    if (arena.getCell(curr.x + dx[i], curr.y + dy[i]) != "F")
                    {
                        dist[n2.x][n2.y] = dist[curr.x][curr.y] + 1;
                        q.push(n2);
                    }
                }
            }
        }
    }
    return dist;
}


Position GameEngine::getNextBestMove(int currentTick)
{
    Position start = bot.getPos();
    int h = arena.getHeight(), w = arena.getWidth();
    int movesLeft = maxTicks - currentTick + 1;

    auto distFromBot = calculateDistances(start);
    auto distToExit = calculateDistances(exitPos);
    bool exitReachable = (distToExit[start.x][start.y] != -1);

    Position bestTarget = start; 
    double maxWeight = -1.0;

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (distFromBot[i][j] != -1) {
                std::string cell = arena.getCell(i, j);
                double value = 0;
                if (!cell.empty() && isdigit(cell[0])) value = std::stod(cell);
                else if (cell == "D") value = 400.0;
                else if (cell == "T") value = 600.0;
                else if (cell == "J" && !bot.canJump()) value = 5000.0; // PRIORITATE ABSOLUTA

                if (value > 0) {
                    bool safe = false;
                    // FIX: Daca e Jump si nu avem puterea, mergem ORICUM.
                    // E singura sansa sa deblocam drumul spre Exit.
                    if (cell == "J" && !bot.canJump()) safe = true;
                    else if (exitReachable && distToExit[i][j] != -1) {
                        if (distFromBot[i][j] + distToExit[i][j] <= movesLeft) safe = true;
                    }
                    else if (!exitReachable && distFromBot[i][j] < movesLeft) {
                        // Mergem spre resurse chiar daca nu stim drumul la exit inca
                        safe = true;
                    }

                    if (safe) {
                        double weight = value / (distFromBot[i][j] + 1);
                        if (weight > maxWeight) {
                            maxWeight = weight;
                            bestTarget = Position(i, j);
                        }
                    }
                }
            }
        }
    }

    // Daca nu am gasit nimic profitabil, mergem spre Exit (daca putem)
    if (bestTarget == start && exitReachable) bestTarget = exitPos;

    if (bestTarget == start) return start;

    // BFS pentru pasul urmator
    std::queue<Position> pathQ;
    std::vector<std::vector<Position>> parent(h, std::vector<Position>(w, Position(-1, -1)));
    std::vector<std::vector<bool>> visited(h, std::vector<bool>(w, false));
    pathQ.push(start); visited[start.x][start.y] = true;
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

    while (!pathQ.empty()) {
        Position curr = pathQ.front(); pathQ.pop();
        if (curr == bestTarget) break;
        for (int i = 0; i < 4; i++) {
            Position n1(curr.x + dx[i], curr.y + dy[i]);
            if (isWithinBounds(n1.x, n1.y) && canEnter(n1.x, n1.y) && !visited[n1.x][n1.y]) {
                visited[n1.x][n1.y] = true; parent[n1.x][n1.y] = curr; pathQ.push(n1);
            }
            if (bot.canJump()) {
                Position n2(curr.x + 2 * dx[i], curr.y + 2 * dy[i]);
                if (isWithinBounds(n2.x, n2.y) && canEnter(n2.x, n2.y) && !visited[n2.x][n2.y]) {
                    if (arena.getCell(curr.x + dx[i], curr.y + dy[i]) != "F") {
                        visited[n2.x][n2.y] = true; parent[n2.x][n2.y] = curr; pathQ.push(n2);
                    }
                }
            }
        }
    }

    if (!visited[bestTarget.x][bestTarget.y]) return start;
    Position step = bestTarget;
    while (parent[step.x][step.y].x != -1 && !(parent[step.x][step.y] == start))
        step = parent[step.x][step.y];
    return step;
}