#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Graph.h"

class Player {
public:
    // Constructor
    Player(int startX, int startY, int cellSize, float scaleFactor = 0.8f);

    // Handles player movement
    void move(int dx, int dy, Graph& graph);

    // Renders the player on the window
    void draw(sf::RenderWindow& window);

    // Gets the player's current X-coordinate
    int getX() const { return x; }

    // Gets the player's current Y-coordinate
    int getY() const { return y; }

private:
    // Player's position in the maze
    int x, y;

    // Size of a single maze cell
    int cellSize;

    // Sprite for the player
    sf::Sprite sprite;

    // Texture applied to the sprite (image of the player)
    sf::Texture texture;

    // Checks if the player can move in the intended direction
    bool isValidMove(int dx, int dy, Graph& graph);

    // Loads the texture for the player sprite
    void loadTexture();

    // Factor used for scaling
    float scaleFactor;
};

#endif // PLAYER_H
