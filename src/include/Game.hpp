#pragma once
#include "Snake.hpp"
#include "Draw.hpp"
#include "Key.hpp"
#include "Fruit.hpp"
#include "scoreboard.hpp"
#include <iostream>
#include <boost/bind/bind.hpp>
#include <algorithm>
#include <functional> //for placeholder
#include <random>

enum GAMESTATE
{
    RUNNING,
    ENDED
};
template<int W, int H, int playerCount, typename keyVersion>
class Game
{
public:
    // Key is hard coded for now, change later so that game works for different playerCounts
    // passing by reference?
    Game(Snake &snake, struct Fruit *fruit, Draw<W,H> &draw, keyVersion &key, Scoreboard &board, int row, int ID)
        : snake_(snake), fruit_(fruit), draw_(draw), key_(key), state_(GAMESTATE::RUNNING), board_(board), row_(row),current_player_id_(ID) {};

    // Copy constructor
    // Assignment operator

    void init_map()
    {
        draw_.draw(snake_.get_snake_body(), fruit_, 0);
        board_.update_score(row_);
    }

    void run(KEYPOS m)
    {
        if (!(state_ == GAMESTATE::ENDED))
        {
            // check if fruit needs to be replaced
            static bool ate_fruit = false;
            if (ate_fruit)
            {
                //SO FAR WORKS WITH 1 GAME CLASS FOR EACH PLAYER. 
                board_.add_point(current_player_id_);
                set_fruit_position();
            };

            // poll new keys
            /*
            struct KEYPOS m;
            m = key_.KeySTM();
            */
            // move snake
            DIRECTION next_dir = m.pressed ? m.dir : DIRECTION::NO;
            flushinp();
            ate_fruit = snake_.move(next_dir, fruit_);
            //game controls erase and refresh
            erase();

            // redraw map
            draw_.draw(snake_.get_snake_body(), fruit_, 0);

            //scoreboard
            board_.update_score(row_);

            // check game state/ wall collision
            if (check_wall_collision(snake_.get_snake_head()))
            {
                state_ = GAMESTATE::ENDED;
                delay_output(1000); // so you have the chance to see that you hit the wall
                endwin();
            }

            delay_output(1000);
            //refresh terminal
            refresh();
        }

        // to do: use the map to display game ended
        std::cout << "Game ended - you hit a wall." << std::endl;
    };
    bool game_alive()
    {
        if(GAMESTATE::RUNNING)
        {
            return true;
        }else
        {
            return false;
        }
    }
    bool check_wall_collision(const Point &pos_snake_head)
    {
        bool wall_collision = false;
        if (pos_snake_head.x >= W-1 || pos_snake_head.y >= H-1 || pos_snake_head.x <= 0 || pos_snake_head.y <= 0)
        {
            wall_collision = true;
        }
        return wall_collision;
    }

    void set_fruit_position()
    {
        Point fruit_pos = find_fruit_position();
        fruit_->pos_x = fruit_pos.x;
        fruit_->pos_y = fruit_pos.y;
    }

    static bool occupies_same_position(Point p1, Point p2)
    {
        return p1.x == p2.x && p1.y == p2.y;
    }

    // simplify
    Point find_fruit_position()
    {
        const auto &snake_positions = snake_.get_snake_body();
        Point fruit_point;
        bool found_pos = false;
        while (!found_pos)
        {
            fruit_point.x = generate_random_number();
            fruit_point.y = generate_random_number();
            auto myf = std::bind(occupies_same_position, fruit_point, std::placeholders::_1); // not really necessary here
            int occupied = count_if(snake_positions.begin(), snake_positions.end(), myf);
            if (occupied == 0)
            {
                found_pos = true;
            }
        }
        return fruit_point;
    }

    // not really random right now
    int generate_random_number()
    {
        int min = 1;
        int max = W-1;
        int range = max - min + 1;
        int num = rand() % range + min;
        return num;
    }

private:
    Snake &snake_;
    struct Fruit *fruit_;
    Draw<W,H> &draw_;
    keyVersion &key_; // hard coded for now, change later
    GAMESTATE state_;
    Scoreboard &board_;
    int row_ = 19; //row offset initial
    int current_player_id_ = 1;
};
