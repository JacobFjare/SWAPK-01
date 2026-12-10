#pragma once
#include "Draw.hpp"
#include "Fruit.hpp"
#include <deque>

class Snake
{
public:
    // give snakeBody as argument?
    Snake(std::deque<Draw::Point> snakeBody) : snake_body_(snakeBody), last_direction_(DIRECTION::RIGHT) {};

    // Copy constructor - think about if moving is better
    Snake(const Snake &other) : snake_body_(other.snake_body_), last_direction_(other.last_direction_) {};
    // Assignment operator

    // checks if the snake tries to move in the opposite direction which is impossible
    bool is_opposite_dir(const DIRECTION &dir) const
    {
        if ((dir == DIRECTION::DOWN && last_direction_ == DIRECTION::UP) || (dir == DIRECTION::UP && last_direction_ == DIRECTION::DOWN) || (dir == DIRECTION::LEFT && last_direction_ == DIRECTION::RIGHT) || (dir == DIRECTION::RIGHT && last_direction_ == DIRECTION::LEFT))
        {
            return true;
        }
        return false;
    }

    DIRECTION determine_next_dir(const DIRECTION &dir)
    {
        DIRECTION nextDir = last_direction_;
        if (!dir == DIRECTION::NO && !is_opposite_dir(dir))
        {
            nextDir = dir;
        }
        return nextDir;
    }

    // determine the next point the snake will move to
    Draw::Point determine_next_point(Draw::Point snake_head, DIRECTION dir)
    {
        int curr_x = snake_head.x;
        int curr_y = snake_head.y;
        int next_x = snake_head.x;
        int next_y = snake_head.y;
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
        Draw::Point next_position{next_x, next_y};
        return next_position;
    }

    bool check_food_hit(Draw::Point next_head_position, struct Fruit *fruit)
    {
        if (next_head_position.x == fruit->pos_x && next_head_position.y == fruit->pos_y)
        {
            return true;
        }
        return false;
    }

    void handle_fruit(bool hit_fruit, struct Fruit *fruit)
    {
        if (!hit_fruit)
        {
            snake_body_.pop_back(); // snake grows if it hit fruit
        }
        else
        {
            (*fruit)(); // functor call - but there is probably a better solution
        }
    }

    bool move(const DIRECTION &dir, struct Fruit *fruit)
    {
        DIRECTION next_dir = determine_next_dir(dir);
        Draw::Point next_head_position = determine_next_point(snake_body_.front(), next_dir);
        snake_body_.push_front(next_head_position);
        bool hit_fruit = check_food_hit(next_head_position, fruit);
        handle_fruit(hit_fruit, fruit);
        last_direction_ = next_dir;
        return hit_fruit;
    }

    const std::deque<Draw::Point> &get_snake_body() const
    {
        return snake_body_;
    }

    const Draw::Point &get_snake_head() const
    {
        return snake_body_.front();
    }

private:
    std::deque<Draw::Point> snake_body_;
    DIRECTION last_direction_;
};

// We could implement the deque ourselves later:
// interesting because it uses templates and pmr
/*template<typename T, std::pmr::polymorphic_allocator<T>>
class snakeDeque
{

};*/