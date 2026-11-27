#include <iostream>
#include <string>
#include <sstream>
#include "Arena.h"
#include "Bot.h"
#include "GameEngine.h"

int main()
{

    std::string token, line;
    int h, w, maxT;
    // Citim configuratia arenei conform protocolului
    if (!(std::cin >> token >> h >> w >> maxT))
        return 0;

    Position start, opStart, exitP;
    std::cin >> start.x >> start.y >> opStart.x >> opStart.y >> exitP.x >> exitP.y;

    Arena arena(h, w);
    std::cin >> token; // MAP
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
        {
            std::cin >> token;
            arena.setCell(i, j, token);
        }
    std::cin >> token >> token;   // END_MAP si STREAM
    std::getline(std::cin, line); // Curatam bufferul dupa STREAM

    Bot myBot(start);
    GameEngine engine(arena, myBot, exitP, maxT);

    // Bucla principala de joc
    while (std::getline(std::cin, line))
    {
        if (line.empty() || line.find("END") != std::string::npos)
            break;
        
        std::stringstream ss(line);
        ss >> token; // Citim TICK

        if (token == "TICK")
        {
            int t;
            ss >> t;
            
            // Verificam mutarile adversarului pentru a actualiza resursele
            std::string sub;
            while (ss >> sub)
            {
                if (sub == "MOVE")
                {
                    int ox, oy;
                    ss >> ox >> oy;
                    arena.setCell(ox, oy, "0"); // Resursa colectata dispare din arena
                }
            }

            // Calculam urmatoarea miscare optima
            Position next = engine.getNextBestMove(t);
            
            // Respectam formatul de output din Exemplul Simplificat (Sectiunea 7)
            if (next == myBot.getPos())
            {
                // Daca botul decide sa stea sau este la final
                std::cout << "WAIT" << std::endl;
            }
            else
            {
                // Trimitem miscarea in formatul strict: MOVE X Y
                std::cout << "MOVE " << next.x << " " << next.y << std::endl;
                
                // Actualizam starea botului si arenei local
                myBot.move(next, arena.getCell(next.x, next.y));
                arena.setCell(next.x, next.y, "0");
            }
        }
    }
    return 0;
}