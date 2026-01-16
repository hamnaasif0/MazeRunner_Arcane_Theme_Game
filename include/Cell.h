#ifndef CELL_H
#define CELL_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class Cell {
    int posX, posY;

public:
    bool isLeft, isRight, isTop, isBottom, isVisited, isCurrent;

    bool isEnd = false;

    Cell(int x, int y);
    void draw(sf::RenderTexture &texture, int cellSize);
    int getX() const { return posX; }
    int getY() const { return posY; }
};

#endif // CELL_H
