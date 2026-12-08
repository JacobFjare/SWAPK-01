#pragma once
#include "Snake.hpp"
#include "Draw.hpp"
#include "Key.hpp"
#include <iostream>

enum GAMESTATE
{
    RUNNING,
    ENDED
};

class Game
{
public:
    // Key is hard coded for now, change later so that game works for different playerCounts
    // passing by reference?
    Game(Snake &snake, Draw::Point fruit, Draw &draw, Key<int, 1> &key) : snake_(snake), fruit_(fruit), draw_(draw), key_(key), state_(GAMESTATE::RUNNING) {};

    // Copy constructor
    // Assignment operator

    void init_map()
    {
        draw_.draw(snake_.get_snake_body(), fruit_, 0);
    }

    void run()
    {
        while (!(state_ == GAMESTATE::ENDED))
        {
            // poll new keys
            struct KEYPOS m;
            m = key_.KeySTM();

            // move snake
            DIRECTION next_dir = m.pressed ? m.dir : DIRECTION::NO;
            snake_.move(next_dir, fruit_);

            // remove fruit if eaten
            if (check_fruit_collision(snake_.get_snake_head()))
            {
                fruit_.x = 0;
                fruit_.y = 0;
            }

            // redraw map
            draw_.draw(snake_.get_snake_body(), fruit_, 0);

            // check game state/ wall collision
            if (check_wall_collision(snake_.get_snake_head()))
            {
                state_ = GAMESTATE::ENDED;
                delay_output(1000); // so you have the chance to see that you hit the wall
                endwin();
            }

            delay_output(1000);
        }

        // to do: use the map to display game ended
        std::cout << "Game ended - you hit a wall." << std::endl;
    };

    bool check_wall_collision(const Draw::Point &pos_snake_head)
    {
        bool wall_collision = false;
        if (pos_snake_head.x >= 19 || pos_snake_head.y >= 19 || pos_snake_head.x <= 0 || pos_snake_head.y <= 0)
        {
            wall_collision = true;
        }
        return wall_collision;
    }

    bool check_fruit_collision(const Draw::Point &pos_snake_head)
    {
        bool fruit_collision = false;
        if (pos_snake_head.x == fruit_.x && pos_snake_head.y == fruit_.y)
        {
            fruit_collision = true;
        }
        return fruit_collision;
    }

private:
    Snake &snake_;
    Draw::Point fruit_;
    Draw &draw_;
    Key<int, 1> &key_; // hard coded for now, change later
    GAMESTATE state_;
};
