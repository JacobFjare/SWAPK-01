#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/Fruit.hpp"
#include "config.hpp"

constexpr int config[] = {
    #include "config.csv"
};

int main()
{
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

    // Init and start the game
    Game game(snake, &fruit, drawer, key);
    game.init_map();
    game.run();
};