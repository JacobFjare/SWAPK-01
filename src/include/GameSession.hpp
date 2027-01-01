#pragma once

#include <array>
#include <chrono>
#include <deque>
#include <iostream>
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include <stop_token>
#include <future>

#include <boost/signals2.hpp>
#include <ncurses.h>

#include "../config.hpp"
#include "Draw.hpp"
#include "Game.hpp"
#include "Key.hpp"
#include "Point.hpp"
#include "SnakeRingBuffer.hpp"
#include "SnakeLinkedList.hpp"
#include "scoreboard.hpp"
#include "StatsResource.hpp"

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
    //Limits game to 1-4 players
    static_assert(
        playerCount >= 1 &&
        playerCount <= Count<ControlSchemes>::value,
        "Player count must be between 1 and the number of available control schemes"
    );

    template<int Index>
    static void handle_input(int key_code, std::array<KEYPOS, playerCount>& pending_moves)
    {
        using Controls = typename TypeAt<Index, ControlSchemes>::type;

        const DIRECTION dir = Controls::translate(key_code);

        if (dir != NO)
        {
            pending_moves[Index] = KEYPOS{dir, true};
            return;
        }

        if constexpr (Index + 1 < playerCount)
        {
            handle_input<Index + 1>(key_code, pending_moves);
        }
    }

public:
    void run()
    {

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

        // Create starting snake body

        // custom resource that is passed to the snake body implementations to log memory (de)allocation
        std::ofstream log_stream("logs/logFile.txt");
        StatsResource stats(log_stream);
       
        
       /* This shows how to use a predefined monotonic PMR memory pool and pushing back elements
        This may be appropiate for the snake's implementation in future use. This is purely for illustrative purposes.
       */
       char arr[64*1024]; //64KB

       std::pmr::monotonic_buffer_resource arr_mem{arr, sizeof(arr), std::pmr::null_memory_resource()};
       std::pmr::unsynchronized_pool_resource pool{&arr_mem};
       std::pmr::vector<Point> pooled_mock(&pool);
       pooled_mock.push_back(Point{3,5});
       pooled_mock.push_back(Point{4,5});
       pooled_mock.push_back(Point{5,5});
       
        // Construct game instances

        using GameType = Game<width, height, playerCount>;
        // Deque preserves game addresses when appending new games.
        std::deque<GameType> games;

        /*The snake body can be a linked list (SnakeLinkedList) or a ring buffer (SnakeRingBuffer).
        Snake stores it in a std::variant<SnakeLinkedList, SnakeRingBuffer>*/
        // Ring buffer is created once before the loop and and copied to each game
        SnakeRingBuffer starting_body(stats, 4);
        starting_body.push_back(Point{3, 5});
        starting_body.push_back(Point{4, 5});
        starting_body.push_back(Point{5, 5});

        for (int i = 0; i < playerCount; i++)
        {
            // Linked list is created once per iteration and moved into the game
            /*SnakeLinkedList starting_body(&stats);
            starting_body.push_front(Point{3, 5});
            starting_body.push_front(Point{4, 5});
            starting_body.push_front(Point{5, 5});
            games.emplace_back(std::move(starting_body), renderer, scoreboard, i * (width + 6), height + 3, i + 1);*/

            games.emplace_back(starting_body, renderer, scoreboard, i * (width + 6), height + 3, i + 1);
        }

        // Connect game signals
        // A word on namespace. Previously used boost::signals2::signal now demonstrates namespace to shorten/simply the declaration.
        // Doing this vs using "using" it removes doubt that its a global signal because the "::" prefix is still used
        //boost::signals2::signal<bool(), AliveStatus> game_alive;
        namespace sig = boost::signals2;
        sig::signal<bool(), AliveStatus> game_alive;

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

        std::array<KEYPOS, playerCount> pending_moves{};

        // Initialize game clock

        using clock = std::chrono::steady_clock;

        constexpr std::array<int, 5> intervals_ms{1000, 750, 500, 250, 125};

        static_assert(
            speed >= 1 && speed <= intervals_ms.size(),
            "Speed must be between 1 and 5"
        );

        constexpr auto tick_interval = std::chrono::milliseconds{intervals_ms[speed - 1]};

        // Local variables are destroyed in reverse construction order.
        // Declare tick_ready before clock_thread to ensure it remains
        // alive until the worker has finished and been joined.
        std::atomic<bool> tick_ready{false};
        std::promise<void> stop_clock;
        std::future<void> shutdown = stop_clock.get_future();

        // jthread automatically joins, RAII
        std::jthread clock_thread(
            [&tick_ready, tick_interval, shutdown = std::move(shutdown)]
            (std::stop_token stop)
        {
            auto next_tick = clock::now() + tick_interval;

            // The destructor of jthread does request_stop()
            while (!stop.stop_requested())
            {
                // Can wake early and break if game is terminated
                if (shutdown.wait_until(next_tick) == std::future_status::ready)
                {
                    break;
                }

                tick_ready.store(true);

                next_tick += tick_interval;
            }
        });

        // Run game loop

        while (game_alive())
        {

            int key_code;
            // Keep the most recent input for each player until the next tick.
            while ((key_code = getch()) != ERR)
            {
                handle_input<0>(key_code, pending_moves);
            }

            // Exchange gets value in tick_ready and replaces it with false
            if (tick_ready.exchange(false))
            {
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

        // Wake the clock thread and signal game termination.
        stop_clock.set_value();

        // Restore terminal

        endwin(); // end ncurses

        // to do: fetch reasons (wall vs. tail collision) and print for each player?
        std::cout << "Game ended - both players either hit a wall or the snake tail." << std::endl;
    }
};