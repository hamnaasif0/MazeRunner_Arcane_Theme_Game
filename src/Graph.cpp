#include "Graph.h"
#include "Queue.h"
#include "Cell.h"
#include "Player.h"
#include "Stack.h"

//built-in libraries
#include <iostream>
#include <time.h>
#include <vector>
#include <SFML/Graphics.hpp>

//constructor
Graph::Graph(int r, int c)
{
    rows=r;
    cols=c;
    currentCell=NULL;

    int totalCells = rows * cols;

    //Initialize the adjacency matrix with zeros
    adjacencyMatrix = vector<vector<int>>(totalCells, vector<int>(totalCells, 0));

    //Initialize visited cells
    visited = vector<vector<bool>>(rows, vector<bool>(cols, false));

    //Create all cells for rendering and accessing properties
    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            cells.emplace_back(x, y);
        }
    }
}

void Graph::initializeMaze()
{
    //Setting the starting point of maze
     int startX = 0, startY = 0;

    //Starting point named as current cell
    currentCell = &getCell(startX, startY);

    //Starting point marked as visited
    visited[0][0] = true;

    //Mark the cell as visited
    currentCell->isVisited = true;
    currentCell->isCurrent = true;

    //Makes sure start is not marked as end
    currentCell->isEnd = false;

    //Starting cell is pushed on stack
    cellStack.push(currentCell);

    //Setting the ending point of maze
    int endX = cols - 1, endY = rows - 1;

    //Marking the last cell as the endpoint
    getCell(endX, endY).isEnd = true;
}

bool Graph::stepMazeGeneration()
{
    //Continue maze generation if the stack becomes empty
    if (!cellStack.empty())
        {
        //Get all unvisited neighbours of the current cell
        vector<Cell *> neighbours = getUnvisitedNeighbours(*currentCell);

        if (!neighbours.empty())
            {
            //Pick a random neighbour
            Cell *nextCell = neighbours[rand() % neighbours.size()];

            //Remove wall between current cell and randomly selected neighbour
            removeWall(*currentCell, *nextCell);

            //Update adjacency matrix
            // Get index of current cell
            int currentIndex = getIndex(currentCell->getX(), currentCell->getY());

            // Get index of randomly selected neighbour
            int nextIndex = getIndex(nextCell->getX(), nextCell->getY());

            adjacencyMatrix[currentIndex][nextIndex] = 1;
            adjacencyMatrix[nextIndex][currentIndex] = 1;

            //Move to next cell
            currentCell->isCurrent = false;
            nextCell->isVisited = true;
            visited[nextCell->getY()][nextCell->getX()] = true;
            nextCell->isCurrent = true;

            //Push value of new cell onto the stack
            cellStack.push(nextCell);

            //Set the new cell as current
            currentCell = nextCell;
        }
        //Backtracking
        else
        {
            //Mark current cell as visited
            currentCell->isCurrent = false;

            //Remove the cell from the stack
            cellStack.pop();

            //If stack is not empty, set new cell
            if (!cellStack.empty())
            {
                currentCell = cellStack.Top();
                currentCell->isCurrent = true;
            }
        }

        //Maze generation ongoing
        return true;
    }

    //Maze generation is complete
    return false;
}

Cell &Graph::getCell(int x, int y)
{
    //Access the cell at the given (x, y) coordinates in a 1D array representation
    return cells[y * cols + x];
}

vector<Cell*> Graph::getUnvisitedNeighbours(Cell &current)
{
    vector<Cell*> neighbours;

    int x = current.getX(), y = current.getY();

    //Checks all neighbours and whether they are visited or not
    //Top
    if (y > 0 && !visited[y - 1][x]) neighbours.push_back(&getCell(x, y - 1));
    //Right
    if (x < cols - 1 && !visited[y][x + 1]) neighbours.push_back(&getCell(x + 1, y));
    //Bottom
    if (y < rows - 1 && !visited[y + 1][x]) neighbours.push_back(&getCell(x, y + 1));
    //Left
    if (x > 0 && !visited[y][x - 1]) neighbours.push_back(&getCell(x - 1, y));

    //Returns all unvisited neighbours
    return neighbours;
}

void Graph::removeWall(Cell &current, Cell &next)
{
    //Determine position of the next cell to current cell
    int dx = current.getX() - next.getX();
    int dy = current.getY() - next.getY();

     //Removing walls between the two cells based on position
    //Next is to the left
    if (dx == 1)
    {
        current.isLeft = false;
        next.isRight = false;
    }

    //Next is to the right
    else if (dx == -1)
    {
        current.isRight = false;
        next.isLeft = false;
    }

    //Next is above
    if (dy == 1)
    {
        current.isTop = false;
        next.isBottom = false;
    }

    //Next is below
    else if (dy == -1)
    {
        current.isBottom = false;
        next.isTop = false;
    }
}

//Converting x, y coordinates to a 1D index
int Graph::getIndex(int x, int y)
{
    return y * cols + x;
}

//Converting 1D index back to x, y coordinates
pair<int, int> Graph::getCoordinates(int index)
{
    return {index % cols, index / cols};
}

//Finds path from character current position to Treasure
vector<Cell *> Graph::BFS(int playerX, int playerY)
{
    //player current position as starting point
    int start = getIndex(playerX, playerY);

    //treasure as the ending point
    int end = getIndex(0,0);

    //dynamic array to hold visited nodes
    vector<bool> visited(cells.size(), false);

    //dynamic array to store previous nodes to reconstruct the path
    vector<int> previous(cells.size(), -1);

    //instance of Queue class
    Queue q;

    //inserts start in queue
    q.enqueue(start);

    //mark start point as visited
    visited[start] = true;

    while (!q.isEmpty())
        {
        //retrieves first element from queue
        int current = q.peekFirst();

        //removes first element
        q.dequeue();

        //stops when it reach treasure
        if (current == end)
        {
            break;
        }

        //Get neighbors of current from the adjacency matrix
        for (int neighbor = 0; neighbor < adjacencyMatrix[current].size(); ++neighbor)
        {
            if (adjacencyMatrix[current][neighbor] == 1 && !visited[neighbor])
            {
                //marks neighbor as visited
                visited[neighbor] = true;

                //records the path
                previous[neighbor] = current;

                //adds neighbor to queue
                q.enqueue(neighbor);
            }
        }
        }

    //Reconstructing the path from end to start
    vector<Cell *> path;
    for (int at = end; at != -1; at = previous[at])
    {
        //gets x,y coordinates of current node
        pair<int, int> coords = getCoordinates(at);
        int x = coords.first;
        int y = coords.second;

        //adds corresponding cell to path
        path.push_back(&getCell(x, y));
    }

    //reverse to get correct path
    reverse(path.begin(), path.end());

    //Return the path from start to end
    return path;
}

//draw the path return by BFS
void Graph::drawPath(sf::RenderTexture &texture, const std::vector<Cell *> &path, int cellSize)
{
    //declaring dynamic array to store vertices that define path
    vector<sf::Vertex> vertices;

    //Adding the path vertices for line drawing
    for (const auto &cell : path)
    {
        int x = cell->getX();
        int y = cell->getY();

        //Calculating center point of each cell
        float centerX = x * cellSize + cellSize * 0.5f;
        float centerY = y * cellSize + cellSize * 0.5f;
        vertices.emplace_back(sf::Vector2f(centerX, centerY), sf::Color(143, 252, 255));
    }

    //Drawing the path as a connected line
    texture.draw(&vertices[0], vertices.size(), sf::LineStrip);
}

//draws each cell of the graph
void Graph::draw(sf::RenderTexture &texture, int cellSize)
{
    for (Cell &cell : cells)
    {
        //calling each cell draw method
        cell.draw(texture, cellSize);
    }
}

//Drawing treasure at end position
void Graph::drawEnd(sf::RenderTexture &texture, int cellSize)
{
    //Define position for treasure
    int treasureX = 0, treasureY = 0;

    //Loading the treasure image
    sf::Texture treasureTexture;

    //if not found throw error
    if (!treasureTexture.loadFromFile("assets/treasure.png"))
    {
        cerr<<"Error loading treasure image!"<<endl;
        return;
    }

    //Creating sprite to hold the texture
    sf::Sprite treasureSprite(treasureTexture);

    //Position treasure at defined position
    treasureSprite.setPosition(treasureX * cellSize + cellSize * 0.5f - treasureSprite.getGlobalBounds().width * 0.5f,
                               treasureY * cellSize + cellSize * 0.5f - treasureSprite.getGlobalBounds().height * 0.5f);

    //Drawing the treasure sprite
    texture.draw(treasureSprite);
}
