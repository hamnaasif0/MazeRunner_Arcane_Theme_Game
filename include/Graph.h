#ifndef GRAPH_H
#define GRAPH_H

#include "Cell.h"
#include "Stack.h"

#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class Graph
{
    //Adjacency matrix for the graph
    vector<vector<int>> adjacencyMatrix;

    //stack for backtracking during maze generation
    Stack cellStack;

    //number of rows, cols in graph
    int rows, cols;

    //To track visited cells
    vector<vector<bool>> visited;

    //pointer to active cell during maze generation
    Cell *currentCell;

    //Keep cells for rendering and accessing properties
    vector<Cell> cells;


public:
    //constructor
    Graph(int rows, int cols);

    //preparing grid
    void initializeMaze();

    //performs one step of maze generation
    bool stepMazeGeneration();

    //draws the maze
    void draw(sf::RenderTexture &texture, int cellSize);

    //gets cell at x,y position
    Cell &getCell(int x, int y);

    //find and return list of unvisited neighbor of current cell
    vector<Cell*> getUnvisitedNeighbours(Cell &current);

    //returns path from player to treasure
    vector<Cell*> BFS(int playerX, int playerY);

    //remove wall from between current cell and next cell
    void removeWall(Cell &current, Cell &next);

    //Helper to convert (x, y) to index
    int getIndex(int x, int y);

    //Helper to convert index to (x, y)
    pair<int, int> getCoordinates(int index);

    //draw path of BFS as a connected line
    void drawPath(sf::RenderTexture &texture, const std::vector<Cell *> &path, int cellSize);

    //draw treasure at the end point
    void drawEnd(sf::RenderTexture &texture, int cellSize);

    //Get number of rows
    int getRows() const { return rows; }

    //Get number of columns
    int getCols() const { return cols; }
};
#endif // GRAPH_H
