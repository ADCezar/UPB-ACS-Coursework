#ifndef ARENA_H
#define ARENA_H

#include <string>
#include <iostream>

class Arena
{
private:
    int height, width;
    std::string **matrix; // Matrice alocata dinamic pentru a suporta string-uri (ex: "99")

    void cleanup();
    void copyFrom(const Arena &other);

public:
    Arena();
    Arena(int h, int w);

    // Constructor de copiere, operator de asignare, destructor
    Arena(const Arena &other);
    Arena &operator=(const Arena &other);
    ~Arena();

    void setCell(int x, int y, std::string value);
    std::string getCell(int x, int y) const;
    int getHeight() const { return height; }
    int getWidth() const { return width; }
};

#endif