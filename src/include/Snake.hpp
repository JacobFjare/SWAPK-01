#pragma once
#include "Draw.hpp"
#include <deque>

class Snake
{
public:
    // give snakeBody as argument?
    Snake(std::deque<Draw::Point> snakeBody) : _snake_body(snakeBody), _last_direction(DIRECTION::RIGHT) {};

    // Copy constructor - think about if moving is better
    Snake(const Snake &other) : _snake_body(other._snake_body), _last_direction(other._last_direction) {};
    // Assignment operator

    // checks if the snake tries to move in the opposite direction which is impossible
    bool is_opposite_dir(const DIRECTION &dir) const
    {
        if ((dir == DIRECTION::DOWN && _last_direction == DIRECTION::UP) || (dir == DIRECTION::UP && _last_direction == DIRECTION::DOWN) || (dir == DIRECTION::LEFT && _last_direction == DIRECTION::RIGHT) || (dir == DIRECTION::RIGHT && _last_direction == DIRECTION::LEFT))
        {
            return true;
        }
        return false;
    }

    DIRECTION determine_next_dir(const DIRECTION &dir)
    {
        DIRECTION nextDir = _last_direction;
        if (!dir == DIRECTION::NO && !is_opposite_dir(dir))
        {
            nextDir = dir;
        }
        return nextDir;
    }

    // determine the next point the snake will move to
    Draw::Point determine_next_point(Draw::Point snakeHead, DIRECTION dir)
    {
        int curr_x = snakeHead.x;
        int curr_y = snakeHead.y;
        int next_x = snakeHead.x;
        int next_y = snakeHead.y;
        switch (dir)
        {
        case DIRECTION::LEFT:
            next_x = curr_x - 1;
            break;
        case DIRECTION::RIGHT:
            next_x = curr_x + 1;
            break;
        case DIRECTION::UP:
            next_y = curr_y - 1;
            break;
        case DIRECTION::DOWN:
            next_y = curr_y + 1;
            break;
        }
        Draw::Point nextPosition{next_x, next_y};
        return nextPosition;
    }

    bool check_food_hit(Draw::Point next_head_position, Draw::Point fruit)
    {
        if (next_head_position.x == fruit.x && next_head_position.y == fruit.y)
        {
            return true;
        }
        return false;
    }

    void move(const DIRECTION &dir, Draw::Point fruit)
    {
        DIRECTION next_dir = determine_next_dir(dir);
        Draw::Point next_head_position = determine_next_point(_snake_body.front(), next_dir);
        bool hit_food = check_food_hit(next_head_position, fruit);
        _snake_body.push_front(next_head_position);
        if (!hit_food)
        {
            _snake_body.pop_back(); // snake grows if it hit food
        }
        _last_direction = next_dir;
    }

    const std::deque<Draw::Point> &get_snake_body() const
    {
        return _snake_body;
    }

    const Draw::Point &get_snake_head() const
    {
        return _snake_body.front();
    }

private:
    std::deque<Draw::Point> _snake_body;
    DIRECTION _last_direction;
};

// We could implement the deque ourselves later:
// interesting because it uses templates and pmr
/*template<typename T, std::pmr::polymorphic_allocator<T>>
class snakeDeque
{

};*/