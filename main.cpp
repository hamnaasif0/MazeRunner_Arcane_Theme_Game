#include "Graph.h"
#include "Player.h"

//built in graphic libraries
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

//built in library for I/O and time
#include <iostream>
#include <chrono>

int main()
{
    //Random Number Generator using current time
    srand(static_cast<unsigned>(time(0)));

    //clock to handle visibility duration of hint path
    sf::Clock pathClock;
    bool pathVisible = false;

    //setting up maze and window dimensions
    const int cellSize = 40;
    const int rows = 15, cols = 20;
    const int mazeWidth = cols * cellSize;
    const int mazeHeight = rows * cellSize;
    const int windowWidth = mazeWidth + 210;
    const int windowHeight = mazeHeight;

    //creating main game window
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Arcane Maze Generator");
    sf::RenderTexture texture;
    texture.create(mazeWidth, mazeHeight);

    //Loading textures of game pages
    sf::Texture startPageTexture, winPageTexture, losePageTexture;
    if (!startPageTexture.loadFromFile("assets/images/start-page.png") ||
        !winPageTexture.loadFromFile("assets/images/win-page.png") ||
        !losePageTexture.loadFromFile("assets/images/lose-page.png"))
    {
        cerr<<"Error loading page images!"<<endl;
        return -1;
    }

    //Converting the images into sprite objects to be loaded later
    sf::Sprite startPageSprite(startPageTexture);
    sf::Sprite winPageSprite(winPageTexture);
    sf::Sprite losePageSprite(losePageTexture);

    //Creating an instance of graph
    Graph graph(rows, cols);

    //Setting the initial state of the maze
    graph.initializeMaze();

    //Creating a player object and setting its position to bottom-right cell of the maze
    Player player(cols - 1, rows - 1, cellSize, 0.2f);

    //timer to track elapsed time during game
    using namespace chrono;

    //starting time
    steady_clock::time_point startTime;

    //time initialized to zero
    duration<float> elapsedTime = duration<float>::zero();

    //loading font for timer and hint button text
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/arial.ttf"))
    {
        cerr<< "Error loading font!" <<endl;
        return -1;
    }

    //setting timer text
    sf::Text timerText;
    timerText.setFont(font);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color(255, 16, 240));

    //setting timer background
    sf::RectangleShape timerBackground(sf::Vector2f(190, 60));
    timerBackground.setFillColor(sf::Color(248, 200, 220));
    timerText.setPosition(mazeWidth + 10, 10);
    timerBackground.setPosition(timerText.getPosition().x - 5, timerText.getPosition().y - 5);

    //setting hint button
    sf::RectangleShape hintButton(sf::Vector2f(190, 60));
    hintButton.setFillColor(sf::Color(248, 200, 220));
    hintButton.setPosition(mazeWidth + 4, 120);

    //setting hint button text
    sf::Text hintButtonText;
    hintButtonText.setFont(font);
    hintButtonText.setCharacterSize(40);
    hintButtonText.setFillColor(sf::Color(255, 16, 240));
    hintButtonText.setString("Hint");
    hintButtonText.setPosition(hintButton.getPosition().x + 50, hintButton.getPosition().y + 10);

    //loading treasure texture
    sf::Texture treasureTexture;
    if (!treasureTexture.loadFromFile("assets/images/treasure.png"))
    {
        std::cerr << "Error loading treasure image!" << std::endl;
        return -1;
    }

    //setting up treasure sprite
    sf::Sprite treasureSprite(treasureTexture);
    treasureSprite.setScale(static_cast<float>(cellSize) / treasureSprite.getGlobalBounds().width,
                            static_cast<float>(cellSize) / treasureSprite.getGlobalBounds().height);
    treasureSprite.setPosition(0 * cellSize + cellSize * 0.5f - treasureSprite.getGlobalBounds().width * 0.5f,
                               0 * cellSize + cellSize * 0.5f - treasureSprite.getGlobalBounds().height * 0.5f);

    //Variables to hold sound data
    sf::SoundBuffer winSoundBuffer, loseSoundBuffer;
    sf::Sound winSound, loseSound;

    //Objects to handle background music
    sf::Music homeMusic, gameplayMusic;

    //Loading the sound files
    if (!winSoundBuffer.loadFromFile("assets/sounds/win-sound.wav") ||
        !loseSoundBuffer.loadFromFile("assets/sounds/lose-sound.wav") ||
        !homeMusic.openFromFile("assets/sounds/home-music.wav") ||
        !gameplayMusic.openFromFile("assets/sounds/gameplay-music.wav"))
    {
        cerr<< "Error loading sound files!"<<endl;
        return -1;
    }

    //Linking sounds to their respective buffers to load them later
    winSound.setBuffer(winSoundBuffer);
    loseSound.setBuffer(loseSoundBuffer);

    //Setting home screen music on loop
    homeMusic.setLoop(true);

    //Starting to play home screen music
    homeMusic.play();

    //Flags to control the states of the game
    bool mazeGenerated = false;
    bool timerStarted = false;
    bool inStartPage = true;

    //To track the time between player movements
    sf::Clock movementClock;

    //main game loop
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)

                //close game main window
                window.close();

            //If the game is on start page and the user clicks on the left mouse button
            if (inStartPage && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                //Closing the start page
                inStartPage = false;

                //Stopping the homescreen music
                homeMusic.stop();

                //Playing the gameplay music on loop
                gameplayMusic.setLoop(true);

                //starting game music
                gameplayMusic.play();
            }

            //handling hint button when pressed
            if (!inStartPage && event.type == sf::Event::MouseButtonPressed)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (hintButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                {
                    auto path = graph.BFS(player.getX(), player.getY());

                    //clear texture with background color
                    texture.clear(sf::Color::Magenta);

                    //redraws the maze
                    graph.draw(texture, cellSize);

                    //make path visible
                    pathVisible = true;

                    //reset timer for path visible
                    pathClock.restart();
                    texture.display();
                }
            }
        }

        //to show path for 5 seconds as a hint
        if (pathVisible)
        {
            if (pathClock.getElapsedTime().asSeconds() <= 5.0f)
            {
                //generates path using BFS
                auto path = graph.BFS(player.getX(), player.getY());

                //clearing texture to prepare for drawing
                texture.clear(sf::Color::Magenta);

                //drawing maze onto texture
                graph.draw(texture, cellSize);

                //draw the path on top of maze
                graph.drawPath(texture, path, cellSize);

                //updates texture with drawn path and maze
                texture.display();
            }
            else
            {
                pathVisible = false;
                texture.clear(sf::Color::Magenta);
                graph.draw(texture, cellSize);
                texture.display();
            }
        }

        //If game is currently on the start page
        if (inStartPage)
        {
            //Clearing window
            window.clear();

            //Drawing the start page sprite
            window.draw(startPageSprite);

            window.display();

            //Skipping rest of the game code and continuing the loop to handle next event
            continue;
        }

        //maze generation step
        if (!mazeGenerated)
        {
            mazeGenerated = !graph.stepMazeGeneration();
            texture.clear(sf::Color::Magenta);
            graph.draw(texture, cellSize);
            texture.display();

            //clearing window then drawing timer and hint
            window.clear();
            window.draw(timerBackground);
            window.draw(timerText);
            window.draw(hintButton);
            window.draw(hintButtonText);
            sf::Sprite sprite(texture.getTexture());
            sprite.setPosition(0.f, 0.f);
            window.draw(sprite);
            window.display();

            //delay for smooth animation
            sf::sleep(sf::milliseconds(0.5));
        }

        //timer setup after maze generation
        if (mazeGenerated && !timerStarted)
        {
            //starting the timer
            startTime = steady_clock::now();
            timerStarted = true;
        }

        //rendering game after maze generation
        if (mazeGenerated)
        {
            elapsedTime = duration_cast<duration<float>>(steady_clock::now() - startTime);
            int minutes = static_cast<int>(elapsedTime.count()) / 60;
            int seconds = static_cast<int>(elapsedTime.count()) % 60;
            std::string timeText = "Time: " + std::to_string(minutes) + "m " + std::to_string(seconds) + "s";
            timerText.setString(timeText);

            //Checking if at least 200 milliseconds have passed since the last movement of player
            if (movementClock.getElapsedTime().asMilliseconds() > 200)
            {
                bool moved = false;
                //checks if W key is pressed and if player hasn't already moved in the current frame
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && !moved)
                {
                    //calling move function to Move up
                    player.move(0, -1, graph);
                    moved = true;
                }
                //checks if S key is pressed
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && !moved)
                {
                    //moving down
                    player.move(0, 1, graph);
                    moved = true;
                }
                //checks if A key is pressed
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && !moved)
                {
                    //moving left
                    player.move(-1, 0, graph);
                    moved = true;
                }
                //checks if D key is pressed
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && !moved)
                {
                    //moving right
                    player.move(1, 0, graph);
                    moved = true;
                }
                //If a movement has occurred then restarting the movementClock
                if (moved)
                    movementClock.restart();
            }

            //rendering the maze, player, timer and hint button
            window.clear();
            window.draw(timerBackground);
            window.draw(timerText);
            window.draw(hintButton);
            window.draw(hintButtonText);
            sf::Sprite sprite(texture.getTexture());
            sprite.setPosition(0.f, 0.f);
            window.draw(sprite);
            player.draw(window);
            window.draw(treasureSprite);
            window.display();

            //If player has reached the destination (top left cell)
            if (player.getX() == 0 && player.getY() == 0)
            {
                //stopping gameplay music
                gameplayMusic.stop();

                //playing win-sound
                winSound.play();

                //clearing window
                window.clear();

                //placing the win-page sprite in center
                winPageSprite.setPosition(
                    (windowWidth - winPageSprite.getGlobalBounds().width) / 2,
                    (windowHeight - winPageSprite.getGlobalBounds().height) / 2
                );

                //rendering and displaying win-sprite
                window.draw(winPageSprite);
                window.display();
                sf::sleep(sf::seconds(4));
                window.close();
            }

            //if player has not reached the destination within time
            if (elapsedTime.count()>60.0f)
            {
                //stopping gameplay music
                gameplayMusic.stop();

                //playing lose sound
                loseSound.play();

                //clearing window
                window.clear();

                //placing lose-page sprite in center
                losePageSprite.setPosition(
                    (windowWidth - losePageSprite.getGlobalBounds().width) / 2,
                    (windowHeight - losePageSprite.getGlobalBounds().height) / 2
                );
                //rendering and displaying lose-sprite
                window.draw(losePageSprite);
                window.display();
                sf::sleep(sf::seconds(4));
                window.close();
            }
        }
    }

    return 0;
}
