#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include "config.hpp"
#include "iostream"
#include <string>
#include <vector>

int main()
{
/*     std::cout << "CONFIG SETTINGS\n";

    std::cout 
        << "|Player Count: " << playerCount
        << "|Speed: "  << speed 
        << "|Width: " << width 
        << "|Height: " << height << "|\n\n";

    std::cout << "PLAYER NAMES\n";
    for (int i = 1; i <= playerCount; i++){
        std::cout << "Player " << i << ": " << playerNames[i-1] << std::endl;
    }
    return 0;
     */

    // init key
    Key<int, 1> key;

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw drawer;

    // Init snake
    std::deque<Draw::Point> snakeBody;      // because deque has push_front()
    snakeBody.push_back(Draw::Point{5, 5}); // head
    snakeBody.push_back(Draw::Point{4, 5});
    snakeBody.push_back(Draw::Point{3, 5}); // tail
    Snake snake(snakeBody);

    // Init fruit
    // Draw::Point fruit_point{10, 8};
    struct Fruit fruit;
    fruit.pos_x = 10;
    fruit.pos_y = 10;
    std::vector<std::string> playerNames;
    for (int i = 0; i < playerCount; i++)
    {
        // Replace these temporary names with input or CSV values later.
        playerNames.push_back("Player " + std::to_string(i + 1));
    }
    //score board
    Scoreboard board(playerNames);
    // Init and start the game
    //height = 0;
    Game game(snake, &fruit, drawer, key, board, height + 3, 1);
    game.init_map();
    game.run();
};