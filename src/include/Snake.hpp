#pragma once
#include "Draw.hpp"
#include "Fruit.hpp"
#include "SnakeList.hpp"
#include "Point.hpp"
#include <algorithm>
#include <variant>

using SnakeBody = std::variant<SnakeList>;
class Snake
{
public:
    // give snakeBody as argument?
    // Snake(SnakeList snake_list) : snake_body_(std::move(snake_list)), last_direction_(DIRECTION::RIGHT) {};
    Snake(SnakeList snake_list) : snake_body_var_(std::move(snake_list)), last_direction_(DIRECTION::RIGHT) {};

    // use default for moving (copying is not possible as snake body can only be moved)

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
            // snake_body_.pop_back(); // new head, tail point is removed
            std::visit([](auto &sb)
                       { sb.pop_back(); }, snake_body_var_);
        }
        else
        {
            (*fruit)(); // functor call - but there is probably a better solution
        }
    }

    bool move(const DIRECTION &dir, struct Fruit *fruit)
    {
        DIRECTION next_dir = determine_next_dir(dir);
        Point snake_head = get_snake_head();
        Point next_head_position = determine_next_point(snake_head, next_dir);
        // snake_body_.push_front(next_head_position);
        std::visit([next_head_position](auto &sb)
                   { sb.push_front(next_head_position); }, snake_body_var_);
        bool hit_fruit = check_fruit_hit(next_head_position, fruit);
        handle_fruit(hit_fruit, fruit);
        last_direction_ = next_dir;
        return hit_fruit;
    }

    // can be used by game class to pass points to the draw class
    std::vector<Point> get_snake_points()
    {
        std::vector<Point> snake_points;
        ForwardIterator begin = std::visit([](auto &sb)
                                           { return sb.begin(); }, snake_body_var_);
        ForwardIterator end = std::visit([](auto &sb)
                                         { return sb.end(); }, snake_body_var_);
        std::copy(begin, end, std::back_inserter(snake_points));
        return snake_points;
    }

    const Point get_snake_head()
    {
        ForwardIterator begin = std::visit([](auto &sb)
                                           { return sb.begin(); }, snake_body_var_);
        return *(begin);
    }

    bool contains_point(const Point &fruit_point)
    {
        ForwardIterator begin = std::visit([](auto &sb)
                                           { return sb.begin(); }, snake_body_var_);
        ForwardIterator end = std::visit([](auto &sb)
                                         { return sb.end(); }, snake_body_var_);
        if (std::any_of(begin, end, [fruit_point](Point p)
                        { return p.x == fruit_point.x && p.y == fruit_point.y; }))
        {
            return true;
        }
        return false;
    }

private:
    // SnakeList snake_body_;
    SnakeBody snake_body_var_;
    DIRECTION last_direction_;
};