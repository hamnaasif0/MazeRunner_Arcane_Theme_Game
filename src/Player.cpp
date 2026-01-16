#include "Player.h"
#include <SFML/Graphics.hpp>
#include <iostream>

// Constructor that initializes the player object
Player::Player(int startX, int startY, int cellSize, float scaleFactor)
    : x(startX), y(startY), cellSize(cellSize), scaleFactor(scaleFactor)
{
    // Loading the texture of player's sprite
    loadTexture();
    // Setting the initial position of the player's sprite
    sprite.setPosition(x * cellSize, y * cellSize);
    // Scaling the player's sprite
    sprite.setScale(scaleFactor, scaleFactor);
    // Setting the origin of sprite (defining where the sprite will be placed relative to its position)
    sprite.setOrigin(texture.getSize().x * scaleFactor / 2, texture.getSize().y * scaleFactor / 2);
}

// Moves the player in the maze based on the movement direction
void Player::move(int dx, int dy, Graph& graph)
{
    // Checking if the desired move is valid
    if (isValidMove(dx, dy, graph))
    {
        // Changing the x, y positions by adding the movements(dx and dy)
        x += dx;
        y += dy;
        // Setting the new positions
        sprite.setPosition(x * cellSize, y * cellSize);
    }
}

// Renders the player on the screen
void Player::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

// Checks if the player's intended move is valid
bool Player::isValidMove(int dx, int dy, Graph& graph)
{
    // Calculating the intended position of the player
    int newX = x + dx;
    int newY = y + dy;

    // Checking if the intended position lies within the boundaries of the maze
    if (newX < 0 || newX >= graph.getCols() || newY < 0 || newY >= graph.getRows())
    {
        // If any one of the above conditions is true, the movement is invalid and thus returning false
        return false;
    }

    // Getting the current position of the cell
    Cell& currentCell = graph.getCell(x, y);

    // Checking for walls in the direction of movement

    // If player wants to move right, checking for right wall
    if (dx == 1 && currentCell.isRight)
    {
        // If right wall exists, can not move right
        return false;
    }

    // If player wants to move left, checking for left wall
    else if (dx == -1 && currentCell.isLeft)
    {
        // If left wall exists, can not move left
        return false;
    }
    // If player wants to move down, checking for bottom wall
    else if (dy == 1 && currentCell.isBottom)
    {
        // If bottom wall exists, can not move down
        return false;
    }
    // If player wants to move up, checking for top wall
    else if (dy == -1 && currentCell.isTop)
    {
        // If top wall exists, can not move up
        return false;
    }

    // If none of the above conditions are true, movement is valid
    return true;
}

// Loads texture of a sprite
void Player::loadTexture()
{
    if (!texture.loadFromFile("assets/images/character.png"))
    {
        std::cerr << "Error loading player texture!" << std::endl;
        exit(1);
    }
    sprite.setTexture(texture);
}
