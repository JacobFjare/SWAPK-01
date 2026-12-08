#pragma once

// use struct or class?
struct Fruit
{
    int pos_x;
    int pos_y;

    // if called with no arguments - fruit will "disappear"
    void operator()()
    {
        // changes the position
        pos_x = 0;
        pos_y = 0;
    };
};