#pragma once
#include "Draw.hpp"
#include "Fruit.hpp"
#include "SnakeList.hpp"
#include "SnakeVector.hpp"
#include "Point.hpp"
#include <algorithm>
#include <variant>

using SnakeBody = std::variant<SnakeList, SnakeVector>;
class Snake
{
public:
    Snake(SnakeBody snake_body) : snake_body_var_(std::move(snake_body)), last_direction_(DIRECTION::RIGHT) {};

    // rule of zero - think about this (snake body is moved into snake class)

    // Determining directions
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

    Point determine_next_point(Point snake_head, DIRECTION dir)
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
        Point next_position{next_x, next_y};
        return next_position;
    }

    // Collision handling

    // to do: check collision with itself

    // to do: check collision with wall

    bool check_fruit_hit(Point next_head_position, struct Fruit *fruit)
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
            std::visit([](auto &sb)
                       { sb.erase(); }, snake_body_var_);
        }
        else
        {
            (*fruit)(); // functor call - but there is probably a better solution
        }
    }

    // Access to snake elements
    std::vector<Point> get_snake_points()
    {
        std::vector<Point> snake_points = std::visit([](auto &sb)
                                                     { return sb.get_snake_points(); }, snake_body_var_);
        return snake_points;
    }

    const Point get_snake_head()
    {
        std::vector<Point> snake_points = get_snake_points();
        return snake_points[0];
    }

    bool contains_point(const Point &p)
    {
        return std::visit([p](auto &sb)
                          { return sb.contains_point(p); }, snake_body_var_);
    }

    // Snake move
    bool move(const DIRECTION &dir, struct Fruit *fruit)
    {
        DIRECTION next_dir = determine_next_dir(dir);
        Point snake_head = get_snake_head();
        Point next_head_position = determine_next_point(snake_head, next_dir);
        std::visit([next_head_position](auto &sb)
                   { sb.insert(next_head_position); }, snake_body_var_);
        bool hit_fruit = check_fruit_hit(next_head_position, fruit);
        handle_fruit(hit_fruit, fruit);
        last_direction_ = next_dir;
        return hit_fruit;
    }

private:
    SnakeBody snake_body_var_;
    DIRECTION last_direction_;
};