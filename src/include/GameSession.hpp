#pragma once

#include "Key.hpp"
#include "Draw.hpp"
#include "Game.hpp"
#include "Snake.hpp"
#include "scoreboard.hpp"
#include "Fruit.hpp"
#include <boost/signals2.hpp>
#include <chrono>
#include "SnakeList.hpp"
#include "SnakeVector.hpp"
#include "Point.hpp"
#include "iostream"
#include <string>
#include <vector>
#include "../config.hpp"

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

class GameSession
{
public:
        void run() {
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
};