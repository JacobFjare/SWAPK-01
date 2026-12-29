#pragma once
#include "Draw.hpp"
#include "Fruit.hpp"
#include "SnakeLinkedList.hpp"
#include "SnakeRingBuffer.hpp"
#include "Point.hpp"
#include <algorithm>
#include <variant>
#include <boost/signals2/signal.hpp>
#include "Game.hpp"
#include <functional>

using SnakeBody = std::variant<SnakeLinkedList, SnakeRingBuffer>;
class Snake
{
public:
    Snake(SnakeBody snake_body) : snake_body_var_(std::move(snake_body)), last_direction_(DIRECTION::RIGHT) {};

    // rule of zero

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

    // Callback methods
    void set_on_wall_collision(std::function<void()> cb)
    {
        on_wall_collision_ = std::move(cb);
    }

    void set_on_tail_collision(std::function<void()> cb)
    {
        on_tail_collision_ = std::move(cb);
    }

    // Snake move
    void move(const DIRECTION &dir, struct Fruit &fruit, int W, int H, boost::signals2::signal<void()> &fruit_sig)
    {
        DIRECTION next_dir = determine_next_dir(dir);
        Point next_head_position = determine_next_point(get_snake_head(), next_dir);
        check_wall_collision(W, H);
        check_tail_collision(next_head_position);
        check_fruit_hit(fruit, next_head_position, fruit_sig);
        std::visit([next_head_position](auto &sb)
                   { sb.insert(next_head_position); }, snake_body_var_);
        last_direction_ = next_dir;
    }

private:
    SnakeBody snake_body_var_;
    DIRECTION last_direction_;
    std::function<void()> on_wall_collision_;
    std::function<void()> on_tail_collision_;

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
    void check_tail_collision(Point p)
    {
        if (std::visit([p](auto &sb)
                       { return sb.contains_except_tail(p); }, snake_body_var_))
        {
            if (on_tail_collision_)
                on_tail_collision_();
        }
    }

    void check_wall_collision(int W, int H)
    {
        Point pos_snake_head = get_snake_head();

        using std::placeholders::_1;

        const bool x_is_wall = std::bind(std::logical_or<bool>(), std::bind(std::greater_equal<int>(), _1, W - 1), std::bind(std::less_equal<int>(), _1, 0))(pos_snake_head.x);
        const bool y_is_wall = std::bind(std::logical_or<bool>(), std::bind(std::greater_equal<int>(), _1, H - 1), std::bind(std::less_equal<int>(), _1, 0))(pos_snake_head.y);

        if (x_is_wall || y_is_wall)
        {
            // sets collision state in the game class
            if (on_wall_collision_)
                on_wall_collision_();
        }
    }

    void check_fruit_hit(Fruit &fruit, Point next_head_position, boost::signals2::signal<void()> &fruit_sig)
    {
        if (next_head_position.x == fruit.pos_x && next_head_position.y == fruit.pos_y)
        {
            fruit(); // functor call
            fruit_sig();
        }
        else
        {
            try
            {
                std::visit([](auto &sb)
                           { sb.erase(); }, snake_body_var_); // snake doesn't grow on next move
            }
            //...catch by reference
            catch (const std::exception &e)
            {
                std::cout << e.what() << std::endl;
            }
        }
    }
};