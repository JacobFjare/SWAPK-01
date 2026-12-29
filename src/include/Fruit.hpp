#pragma once
#include <vector>
#include "Point.hpp"
#include <algorithm>
#include <random>
struct Fruit
{
    int pos_x;
    int pos_y;

    void set_fruit_position(std::vector<Point> snake_points, int W)
    {
        Point fruit_pos = find_fruit_position(snake_points, W);
        pos_x = fruit_pos.x;
        pos_y = fruit_pos.y;
    }

    // if called with no arguments - fruit will "disappear"
    void operator()()
    {
        // is recognized by Draw as not visible - this could have been solved in a better way, but works for now.
        pos_x = 0;
        pos_y = 0;
    };

private:
    Point find_fruit_position(std::vector<Point> snake_points, int W)
    {
        Point fruit_point;
        bool found_pos = false;
        while (!found_pos)
        {
            fruit_point.x = generate_random_number(W);
            fruit_point.y = generate_random_number(W);
            if (!std::any_of(snake_points.begin(), snake_points.end(), [fruit_point](Point p)
                             { return p.x == fruit_point.x && p.y == fruit_point.y; }))
            {
                found_pos = true;
            }
        }
        return fruit_point;
    }

    // not really random right now
    int generate_random_number(int W)
    {
        int min = 1;
        int max = W - 1;
        int range = max - min + 1;
        int num = rand() % range + min;
        return num;
    }
};