#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include <boost/signals2.hpp>
#include <chrono>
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

    // init key

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw<20, 20> drawer(0);

    // Init snake
    std::deque<Point> snakeBody;      // because deque has push_front()
    snakeBody.push_back(Point{5, 5}); // head
    snakeBody.push_back(Point{4, 5});
    snakeBody.push_back(Point{3, 5}); // tail
    Snake snake(snakeBody);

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
    Key<int, 1> key;
    Key<int, 2> key2;
    struct Fruit fruit2;
    fruit2.pos_x = 10;
    fruit2.pos_y = 10;
    Snake snake2(snakeBody);
    Draw<20, 20> drawer2(26);

    Game<width, height, playerCount, Key<int, 1>> game(snake, &fruit, drawer, key, board, height + 3, 1);
    Game<width, height, playerCount, Key<int, 2>> game2(snake2, &fruit2, drawer2, key2, board, height + 3, 2);

    // boost signal connection
    GameAlive.connect([&game]()
                      { return game.game_alive(); });
    GameAlive.connect([&game2]()
                      { return game2.game_alive(); });

    game.init_map();
    game2.init_map();
    //nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    using clk = std::chrono::steady_clock;
    auto last = clk::now();
    double ms = 0.0;
    constexpr double GameSpeed = 1000.0;
    while (GameAlive())
    {
        auto now = clk::now();
        ms += std::chrono::duration<double, std::milli>(now - last).count();
        last = now;
       
        KEYPOS m1 = game.game_alive() ? key.KeySTM() : KEYPOS{NO, PlayerONE, false};
        KEYPOS m2 = game2.game_alive() ? key2.KeySTM() : KEYPOS{NO, PlayerTWO, false};
        /*
        if(game.game_alive())
        {
            m = key.KeySTM();
            game.run(m);
        }
        
       
        delay_output(1000);
        if(game2.game_alive())
        {
            m = key2.KeySTM();
            game2.run(m);
        }
            */
        if (ms >= GameSpeed)
        {
            ms -= GameSpeed;
            erase();
           if(game2.game_alive())
            game2.run(m2);
           if(game.game_alive())
            game.run(m1);
         refresh();

        }
        //
       // delay_output(1000);
        // refresh terminal
         napms(15);
    }
   
    //endwin();
    // game.run();
};