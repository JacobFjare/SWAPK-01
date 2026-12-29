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
        // snake saves callback methods as std::function<void()> and calls them on collision
        snake_.set_on_wall_collision([this]
                                     { wall_collision = true; });
        snake_.set_on_tail_collision([this]
                                     { tail_collision = true; });
        // bind fruit_signal and slots, snake performs signaling on fruit collision
        // useful, because multiple callback functions can be connected
        fruit_sig.connect([this]
                          { board_.add_point(current_player_id_); });
        fruit_sig.connect([this]()
                          { fruit_.set_fruit_position(snake_.get_snake_points(), W); });
    };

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

        snake_.move(next_dir, fruit_, W, H, fruit_sig);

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
    boost::signals2::signal<void()> fruit_sig;
    bool wall_collision = false;
    bool tail_collision = false;
    GAMESTATE state_;
};
