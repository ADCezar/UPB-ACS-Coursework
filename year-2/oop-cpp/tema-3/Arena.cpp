#include "Arena.h"

Arena::Arena() : height(0), width(0), matrix(nullptr) {}

// Alocarea dinamica a matricei
Arena::Arena(int h, int w) : height(h), width(w)
{
    matrix = new std::string *[height];
    for (int i = 0; i < height; ++i)
    {
        matrix[i] = new std::string[width];
    }
}

// Eliberarea memoriei
void Arena::cleanup()
{
    if (matrix)
    {
        for (int i = 0; i < height; ++i)
            delete[] matrix[i];
        delete[] matrix;
        matrix = nullptr;
    }
}

Arena::~Arena() { cleanup(); }

// Deep copy, alocam memorie noua si copiem valorile
void Arena::copyFrom(const Arena &other)
{
    height = other.height;
    width = other.width;
    matrix = new std::string *[height];
    for (int i = 0; i < height; ++i)
    {
        matrix[i] = new std::string[width];
        for (int j = 0; j < width; ++j)
            matrix[i][j] = other.matrix[i][j];
    }
}

Arena::Arena(const Arena &other) { copyFrom(other); }

Arena &Arena::operator=(const Arena &other)
{
    if (this != &other)
    {
        cleanup();
        copyFrom(other);
    }
    return *this;
}

void Arena::setCell(int x, int y, std::string value)
{
    if (x >= 0 && x < height && y >= 0 && y < width)
        matrix[x][y] = value;
}

std::string Arena::getCell(int x, int y) const
{
    // Modificat pentru a returna "W" la margini, evitand confuzia cu celulele 'E' din interior
    if (x < 0 || x >= height || y < 0 || y >= width)
        return "W";
    return matrix[x][y];
}