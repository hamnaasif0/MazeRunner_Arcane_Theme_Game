#include "queue.h"

#include <iostream>
#include <stack>
#include <time.h>
#include <vector>
#include "Cell.h"

Cell::Cell(int x, int y)
    : posX(x), posY(y), isLeft(true), isRight(true), isTop(true), isBottom(true), isVisited(false), isCurrent(false) {}

void Cell::draw(sf::RenderTexture &texture, int cellSize) {
    sf::RectangleShape cellShape(sf::Vector2f(cellSize, cellSize));
    cellShape.setPosition(posX * cellSize, posY * cellSize);

    // Cell fill color based on state
    if (isCurrent) {
        cellShape.setFillColor(sf::Color::Black); // Current cell being processed
    } else if (isVisited) {
        cellShape.setFillColor(sf::Color::Black); // Visited cell
    } else {
        cellShape.setFillColor(sf::Color::White); // Unvisited cell
    }

    texture.draw(cellShape);

    // Draw walls
    sf::RectangleShape wall(sf::Vector2f(cellSize, 2)); // Horizontal wall
    wall.setFillColor(sf::Color::Magenta);

    if (isTop) {
        wall.setPosition(posX * cellSize, posY * cellSize);
        wall.setSize(sf::Vector2f(cellSize, 2)); // Full width of cell
        texture.draw(wall);
    }
    if (isLeft) {
        wall.setSize(sf::Vector2f(2, cellSize)); // Full height of cell
        wall.setPosition(posX * cellSize, posY * cellSize);
        texture.draw(wall);
    }
    if (isBottom) {
        wall.setPosition(posX * cellSize, (posY + 1) * cellSize - 2);
        wall.setSize(sf::Vector2f(cellSize, 2)); // Full width of cell
        texture.draw(wall);
    }
    if (isRight) {
        wall.setSize(sf::Vector2f(2, cellSize)); // Full height of cell
        wall.setPosition((posX + 1) * cellSize - 2, posY * cellSize);
        texture.draw(wall);
    }
}
