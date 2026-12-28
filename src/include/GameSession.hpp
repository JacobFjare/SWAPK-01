#pragma once

#include <array>
#include <chrono>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

#include <boost/signals2.hpp>
#include <ncurses.h>

#include "../config.hpp"
#include "Draw.hpp"
#include "Game.hpp"
#include "Key.hpp"
#include "Point.hpp"
#include "SnakeVector.hpp"
#include "scoreboard.hpp"

struct AliveStatus
{
    using result_type = bool;

    template <typename InputIterator>
    bool operator()(InputIterator first, InputIterator last) const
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
    void run()
    {

        // Create starting snake body

        /*The snake body can be initialized as a list (SnakeList) or as a circular buffer (SnakeVector).
        The snake body is then passed to the object of class Snake which stores it in a std::variant<SnakeList, SnakeVector>*/
        // Init snake - as list
        /*SnakeList snake_list;
        snake_list.push_front(Point{3, 5});
        snake_list.push_front(Point{4, 5});
        snake_list.push_front(Point{5, 5});
        Snake snake(std::move(snake_list));*/
        // snake list is move-only

        /*SnakeList starting_body;
        starting_body.push_front(Point{3, 5});
        starting_body.push_front(Point{4, 5});
        starting_body.push_front(Point{5, 5});*/
        // Snake snake(std::move(starting_body));

        // Init snakebody - as vector
        // snake vector is copyable
        /*SnakeVector starting_body(10); // to do: add possibility to resize
        starting_body.push_back(Point{3, 5});
        starting_body.push_back(Point{4, 5});
        starting_body.push_back(Point{5, 5});*/

        // Create shared Renderer and Scoreboard

        Draw<width, height> renderer;

        std::vector<std::string> player_names;
        for (int i = 0; i < playerCount; i++)
        {
            player_names.emplace_back(::playerNames[i]);
        }

        Scoreboard scoreboard(player_names);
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
        // Construct game instances

        using GameType = Game<width, height, playerCount>;
        // Deque preserves game addresses when appending new games.
        std::deque<GameType> games;

        // Create starting snake body

        /*The snake body can be initialized as a list (SnakeList) or as a circular buffer (SnakeVector).
        The snake body is then passed to the object of class Snake which stores it in a std::variant<SnakeList, SnakeVector>*/

        // Init snakebody - as vector
        // snake vector is copyable
        /*SnakeVector starting_body(10); // to do: add possibility to resize
        starting_body.push_back(Point{3, 5});
        starting_body.push_back(Point{4, 5});
        starting_body.push_back(Point{5, 5});*/

        for (int i = 0; i < playerCount; i++)
        {
            SnakeList starting_body;
            starting_body.push_front(Point{3, 5});
            starting_body.push_front(Point{4, 5});
            starting_body.push_front(Point{5, 5});
            games.emplace_back(std::move(starting_body), renderer, scoreboard, i * (width + 6), height + 3, i + 1);

            // for the vector
            // games.emplace_back(starting_body, renderer, scoreboard, i * (width + 6), height + 3, i + 1);
        }

        // Connect game signals

        boost::signals2::signal<bool(), AliveStatus> game_alive;

        for (auto &game : games)
        {
            game_alive.connect([&game]
                               { return game.game_alive(); });
        }

        // Initialize terminal

        initscr(); /* starts curses mode */
        noecho();
        curs_set(0);
        nodelay(stdscr, TRUE);
        keypad(stdscr, TRUE); // normally special keys turned off. now on.

        // Draw initial boards

        for (auto &game : games)
        {
            game.init_map();
        }

        // Initialize input handling

        Key<int, 1> wasd_input;
        Key<int, 2> arrow_input;
        std::array<KEYPOS, playerCount> pending_moves{};

        // Initialize game clock

        using clock = std::chrono::steady_clock;
        constexpr auto tick_interval = std::chrono::milliseconds(1000);
        auto next_tick = clock::now() + tick_interval;

        // Run game loop

        while (game_alive())
        {

            int key_code;
            // Keep the most recent input for each player until the next tick.
            while ((key_code = getch()) != ERR)
            {
                if (KEYPOS k = wasd_input.KeySTM(key_code); k.pressed && k.playerID >= 1 && k.playerID <= playerCount)
                {
                    pending_moves[k.playerID - 1] = k;
                }
                if (KEYPOS k = arrow_input.KeySTM(key_code); k.pressed && k.playerID >= 1 && k.playerID <= playerCount)
                {
                    pending_moves[k.playerID - 1] = k;
                }
            }

            if (clock::now() >= next_tick)
            {
                next_tick += tick_interval;
                erase();

                for (int i = 0; i < playerCount; ++i)
                {
                    games[i].update(pending_moves[i]);
                    pending_moves[i].pressed = false;
                }

                refresh();
            }
            napms(15);
        }

        // Restore terminal

        endwin(); // end ncurses

        // to do: fetch reasons (wall vs. tail collision) and print for each player?
        std::cout << "Game ended - both players either hit a wall or the snake tail." << std::endl;
    }
};