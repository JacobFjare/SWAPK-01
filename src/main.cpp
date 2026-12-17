#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/Fruit.hpp"
#include "config.hpp"
#include "iostream"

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
    Scoreboard board(playerCount, playerNames);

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
    //score board
    scoreboard board_(1,"name");
    // Init and start the game
    Game game(snake, &fruit, drawer, key, board, height + 3,board_, 19, 1);
    game.init_map();
    game.run();
};