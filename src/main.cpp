#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include "include/SnakeList.hpp"
#include "include/SnakeVector.hpp"
#include "include/Point.hpp"
#include "config.hpp"
#include "iostream"
#include <string>
#include <vector>
#include <fstream>

int main()
{
    // init key
    Key<int, 1> key;

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw<20, 20> drawer(20);

    // Init snake - as list
    /*SnakeList snake_list;
    snake_list.push_front(Point{5, 5});
    snake_list.push_front(Point{4, 5});
    snake_list.push_front(Point{3, 5});
    Snake snake(std::move(snake_list));*/
    // snake list is move-only

    // Init snake - as vector
    SnakeVector snake_vector(10); // to do: add possibility to resize
    snake_vector.push_back(Point{5, 5});
    snake_vector.push_back(Point{4, 5});
    snake_vector.push_back(Point{3, 5});
    Snake snake(snake_vector);
    // snake vector is copyable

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
    //uses height from build script)
    //testing...
    
    Game game(snake, &fruit, drawer, key, board, height + 3, 1);
    game.init_map();
    game.run();
};