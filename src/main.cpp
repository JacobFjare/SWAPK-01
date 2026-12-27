#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include <boost/signals2.hpp>
#include <chrono>
#include "include/SnakeList.hpp"
#include "include/SnakeVector.hpp"
#include "include/Point.hpp"
#include "config.hpp"
#include "iostream"
#include <string>
#include <vector>

struct AliveStatus
{
    using result_type = bool;

    template <typename itinput>
    bool operator()(itinput first, itinput last) const
    {
        for (auto it = first; it != last; ++it)
        {
            if (*it)
            {
                return true;
            }
        }
        return false;
    }
};
int main()
{
    // boost stuff
    boost::signals2::signal<bool(), AliveStatus> GameAlive;

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw<20, 20> drawer(0);   // no offset
    Draw<20, 20> drawer2(26); // offset = 26

    // Init snake - as list
    /*SnakeList snake_list;
    snake_list.push_front(Point{3, 5});
    snake_list.push_front(Point{4, 5});
    snake_list.push_front(Point{5, 5});
    Snake snake(std::move(snake_list));*/
    // snake list is move-only

    /*SnakeList snake_list2;
    snake_list2.push_front(Point{3, 5});
    snake_list2.push_front(Point{4, 5});
    snake_list2.push_front(Point{5, 5});
    Snake snake2(std::move(snake_list2));*/

    // Init snake - as vector
    SnakeVector snake_vector(10); // to do: add possibility to resize
    snake_vector.push_back(Point{3, 5});
    snake_vector.push_back(Point{4, 5});
    snake_vector.push_back(Point{5, 5});
    // snake vector is copyable
    Snake snake(snake_vector);
    Snake snake2(snake_vector);

    // Init fruit
    struct Fruit fruit;
    fruit.pos_x = 10;
    fruit.pos_y = 10;

    struct Fruit fruit2;
    fruit2.pos_x = 10;
    fruit2.pos_y = 10;

    // get the names from the build.sh
    std::vector<std::string> scoreboardNames;
    for (int i = 0; i < playerCount; i++)
    {
        // build sh playerNames gets extracted here
        scoreboardNames.emplace_back(::playerNames[i]);
    }
    /* 
    A Note on scoreboard and usage of shared pointer.
    An idea was to showcase usage of shared pointer for the scoreboard.
    One would make it from main using std::make_shared
    auto board = std::make_shared<Scoreboard>(scoreboard_instances);
    Game classes (1-4 instances) would then have this passed.
    In each game class it would store std::shared_ptr<Scoreboard> board; 
    This would then increment the shared pointer for each game class - i.e. 1 - 2 - 3 and decrement again 3 - 2 - 1 etc.
    In reality game classes and scoreboard's lifetime is exactly the same because game classes are not destroyed during game play.
    Therefore there is not sense to use shared pointer but the above guidelines is an example of what needs to be modified in game class and main.
     
    */
    // score board
    Scoreboard board(scoreboardNames);
    // Init and start the game
    // uses height from build script
    Key<int, 1> key;
    Key<int, 2> key2;

    Game<width, height, playerCount, Key<int, 1>> game(snake, fruit, drawer, key, board, height + 3, 1);
    Game<width, height, playerCount, Key<int, 2>> game2(snake2, fruit2, drawer2, key2, board, height + 3, 2);

    // boost signal connection
    GameAlive.connect([&game]()
                      { return game.game_alive(); });
    GameAlive.connect([&game2]()
                      { return game2.game_alive(); });

    game.init_map();
    game2.init_map();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE); // normally special keys turned off. now on.
    using clk = std::chrono::steady_clock;
    constexpr auto ms = std::chrono::milliseconds(1000);
    auto tick = clk::now() + ms;

    KEYPOS m1{NO, PlayerONE, false};
    KEYPOS m2{NO, PlayerTWO, false};

    while (GameAlive())
    {

        int ch;
        while ((ch = getch()) != ERR)
        {
            if (KEYPOS k = key.KeySTM(ch); k.pressed)
                m1 = k;
            if (KEYPOS k = key2.KeySTM(ch); k.pressed)
                m2 = k;
        }

        if (clk::now() >= tick)
        {
            tick += ms;
            erase();
            game.update(m1);
            game2.update(m2);
            refresh();
            // reset moves
            m1.pressed = false;
            m2.pressed = false;
        }
        napms(15);
    }

    endwin(); // end ncurses

    // to do: fetch reasons (wall vs. tail collision) and print for each player?
    std::cout << "Game ended - both players either hit a wall or the snake tail." << std::endl;
}
