#pragma once
#include "Snake.hpp"
#include "Draw.hpp"
#include "Key.hpp"
#include "Fruit.hpp"
#include "scoreboard.hpp"
#include <boost/signals2/signal.hpp>
#include <utility>

enum GAMESTATE
{
    RUNNING,
    ENDED
};

template <int W, int H, int playerCount>
class Game
{
public:
    // Key is hard coded for now, change later so that game works for different playerCounts
    // passing by reference?
    Game(SnakeBody start_body, Draw<W, H> &draw, Scoreboard &board, int board_offset, int row, int ID)
        : snake_(std::move(start_body)), fruit_({10, 10}), draw_(draw), board_(board), board_offset_(board_offset), row_(row), current_player_id_(ID), state_(GAMESTATE::RUNNING)
    {
        // use std::function for both
        wall_sig.connect([this]
                         { wall_collision = true; });
        tail_sig.connect([this]
                         { tail_collision = true; });
        // signal is useful because multiple classes can react to a fruit collision without having to know the game class
        fruit_sig.connect([this]
                          { board_.add_point(current_player_id_); });
        fruit_sig.connect([this]()
                          { fruit_.set_fruit_position(snake_.get_snake_points(), W); });
    };

    // Copy constructor
    // Assignment operator

    void init_map()
    {
        draw_.draw(snake_.get_snake_points(), fruit_, board_offset_);
        board_.update_score(row_);
    }

    void update(KEYPOS m)
    {
        // move snake
        DIRECTION next_dir = m.pressed ? m.dir : DIRECTION::NO;

        // flushinp();

        //  CHECK: tail signal doesn't work yet
        snake_.move(next_dir, fruit_, W, H, wall_sig, tail_sig, fruit_sig); // to do: make loop terminate immediately when collision occured

        if (wall_collision || tail_collision)
        {
            state_ = GAMESTATE::ENDED;
            wall_collision = 0;
            tail_collision = 0;
            return;
        }

        // redraw map
        draw_.draw(snake_.get_snake_points(), fruit_, board_offset_);

        // scoreboard
        board_.update_score(row_);
    };

    bool game_alive()
    {
        return state_ == GAMESTATE::RUNNING;
    }

private:
    Snake snake_;
    Fruit fruit_;
    Draw<W, H> &draw_;
    Scoreboard &board_;
    int board_offset_;
    int row_ = 19; // row offset initial
    int current_player_id_ = 1;
    boost::signals2::signal<void()> wall_sig;
    boost::signals2::signal<void()> tail_sig;
    boost::signals2::signal<void()> fruit_sig;
    bool wall_collision = false;
    bool tail_collision = false;
    GAMESTATE state_;
};
