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
#include <deque>
#include <array> 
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
        Draw<width, height> drawer;   // no offset

        // Init snake - as list
        /*SnakeList snake_list;
        snake_list.push_front(Point{3, 5});
        snake_list.push_front(Point{4, 5});
        snake_list.push_front(Point{5, 5});
        Snake snake(std::move(snake_list));*/
        // snake list is move-only

        // Init snakebody - as vector
        // snake vector is copyable
        SnakeVector snake_vector(10); // to do: add possibility to resize
        snake_vector.push_back(Point{3, 5});
        snake_vector.push_back(Point{4, 5});
        snake_vector.push_back(Point{5, 5});
        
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
        // uses height and widht from build script
        Key<int, 1> key;
        Key<int, 2> key2;

        using GameType = Game<width, height, playerCount>;
        std::deque<GameType> games;

        for(int i = 0 ; i < playerCount; i++){
            games.emplace_back(snake_vector, drawer, board, i * (width + 6), height + 3, i + 1);
        }

        auto& game = games[0];
        auto& game2 = games[1];

        // boost signal connection
        GameAlive.connect([&game]()
                        { return game.game_alive(); });
        GameAlive.connect([&game2]()
                        { return game2.game_alive(); });

        for (auto& game : games) {
            game.init_map();
        }
    
        nodelay(stdscr, TRUE);
        keypad(stdscr, TRUE); // normally special keys turned off. now on.
        using clk = std::chrono::steady_clock;
        constexpr auto ms = std::chrono::milliseconds(1000);
        auto tick = clk::now() + ms;

        std::array<KEYPOS, playerCount> pending_moves{};

        while (GameAlive())
        {

            int ch;
            while ((ch = getch()) != ERR)
            {
                if (KEYPOS k = key.KeySTM(ch); k.pressed && k.playerID >= 1 && k.playerID <= playerCount) {
                    pending_moves[k.playerID - 1] = k;
                }
                if (KEYPOS k = key2.KeySTM(ch); k.pressed && k.playerID >= 1 && k.playerID <= playerCount) {
                    pending_moves[k.playerID - 1] = k;
                }
            }

            if (clk::now() >= tick)
            {
                tick += ms;
                erase();

                for(int i = 0; i < playerCount; ++i){
                    games[i].update(pending_moves[i]);
                    pending_moves[i].pressed = false;
                }

                refresh();
            }
            napms(15);
        }

        endwin(); // end ncurses

        // to do: fetch reasons (wall vs. tail collision) and print for each player?
        std::cout << "Game ended - both players either hit a wall or the snake tail." << std::endl;
    }
};