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
    Game(Snake &snake, Draw::Point fruit, Draw &draw, Key<int, 1> &key) : _snake(snake), _fruit(fruit), _draw(draw), _key(key), _state(GAMESTATE::RUNNING) {};

    // Copy constructor
    // Assignment operator

    void init_map()
    {
        _draw.draw(_snake.get_snake_body(), _fruit, 0);
    }

    void run()
    {
        while (!(_state == GAMESTATE::ENDED))
        {
            // poll new keys
            struct KEYPOS m;
            m = _key.KeySTM();

            // move snake
            DIRECTION next_dir = m.pressed ? m.dir : DIRECTION::NO;
            _snake.move(next_dir, _fruit);

            // remove fruit if eaten
            if (check_fruit_collision(_snake.get_snake_head()))
            {
                _fruit.x = 0;
                _fruit.y = 0;
            }

            // redraw map
            _draw.draw(_snake.get_snake_body(), _fruit, 0);

            // check game state/ wall collision
            if (check_wall_collision(_snake.get_snake_head()))
            {
                _state = GAMESTATE::ENDED;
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
        if (pos_snake_head.x == _fruit.x && pos_snake_head.y == _fruit.y)
        {
            fruit_collision = true;
        }
        return fruit_collision;
    }

private:
    Snake &_snake;
    Draw::Point _fruit;
    Draw &_draw;
    Key<int, 1> &_key; // hard coded for now, change later
    GAMESTATE _state;
};
