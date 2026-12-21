#pragma once
#include "Snake.hpp"
#include "Draw.hpp"
#include "Key.hpp"
#include "Fruit.hpp"
#include "scoreboard.hpp"
#include <iostream>
#include <boost/signals2/signal.hpp>
#include <csignal>

enum GAMESTATE
{
    RUNNING,
    ENDED
};

// integer type which can be accessed as an atomic entity even in the presence of asynchronous interrupts made by signals
volatile std::sig_atomic_t wall_collision = 0;
volatile std::sig_atomic_t tail_collision = 0;
volatile std::sig_atomic_t fruit_collision = 0;

// is called by snake if there is a collision
void handle_wall_collision()
{
    wall_collision = 1;
}

void handle_fruit_collision()
{
    fruit_collision = 1;
}

void handle_tail_collision()
{
    fruit_collision = 1;
}
template <int W, int H, int playerCount, typename keyVersion>
class Game
{
public:
    // Key is hard coded for now, change later so that game works for different playerCounts
    // passing by reference?
    Game(Snake &snake, struct Fruit &fruit, Draw<W, H> &draw, keyVersion &key, Scoreboard &board, int row, int ID)
        : snake_(snake), fruit_(fruit), draw_(draw), key_(key), board_(board), row_(row), current_player_id_(ID) {};

    // Copy constructor
    // Assignment operator

    void init_map()
    {
        draw_.draw(snake_.get_snake_points(), fruit_, 0);
        board_.update_score(row_);
    }

    void run(KEYPOS m)
    {
        // init signals for collision handling
        boost::signals2::signal<void()> wall_sig;
        wall_sig.connect(handle_wall_collision);

        boost::signals2::signal<void()> tail_sig;
        tail_sig.connect(handle_tail_collision);

        boost::signals2::signal<void()> fruit_sig;
        fruit_sig.connect(handle_fruit_collision);

        while (!wall_collision && !tail_collision) // CHECK
        {
            // check if fruit needs to be replaced
            if (fruit_collision) // CHECK - seems to be true on game start
            {
                // SO FAR WORKS WITH 1 GAME CLASS FOR EACH PLAYER.
                board_.add_point(current_player_id_);
                fruit_.set_fruit_position(snake_.get_snake_points(), W);
                fruit_collision = 0;
            };

            // poll new keys
            /*
            struct KEYPOS m;
            m = key_.KeySTM();
            */
            // move snake
            DIRECTION next_dir = m.pressed ? m.dir : DIRECTION::NO;
            // flushinp();
            //  CHECK: tail signal doesn't work yet
            snake_.move(next_dir, fruit_, W, H, wall_sig, tail_sig, fruit_sig); // to do: make loop terminate immediately when collision occured
            // game controls erase and refresh
            // erase();

            // redraw map
            draw_.draw(snake_.get_snake_points(), fruit_, 0);

            // scoreboard
            board_.update_score(row_);

            // delay_output(250);
        }

        // endwin();

        wall_collision = 0;
        tail_collision = 0;

        // to do: use the map to display game ended
        // std::cout << "Game ended - you hit a wall." << std::endl;
    };

    bool game_alive()
    {
        return (!wall_collision && !tail_collision); // or use GAMESTATE?
    }

private:
    Snake &snake_;
    struct Fruit &fruit_;
    Draw<W, H> &draw_;
    keyVersion &key_;
    Scoreboard &board_;
    int row_ = 19; // row offset initial
    int current_player_id_ = 1;
};
