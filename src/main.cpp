#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include "include/SnakeBody.hpp"
#include "config.hpp"
#include "iostream"
#include <string>
#include <vector>

int main()
{
    // init key
    Key<int, 1> key;

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw<20, 20> drawer;

    // Init snake
    // std::deque<Draw::Point> snakeBody;      // because deque has push_front()
    SnakeBody snake_body(10);
    snake_body.push_back(Point{5, 5}); // tail
    snake_body.push_back(Point{4, 5});
    snake_body.push_back(Point{3, 5}); // head
    Snake snake(snake_body);

    // Init fruit
    // Draw::Point fruit_point{10, 8};
    struct Fruit fruit;
    fruit.pos_x = 10;
    fruit.pos_y = 10;

    // get the names from the build.sh
    std::vector<std::string> scoreboardNames;
    for (int i = 0; i < playerCount; i++)
    {
        // build sh playerNames gets extracted here
        scoreboardNames.emplace_back(::playerNames[i]);
    }
    // score board
    Scoreboard board(scoreboardNames);
    // Init and start the game
    // uses height from build script
    Game game(snake, &fruit, drawer, key, board, height + 3, 1);
    game.init_map();
    game.run();
};