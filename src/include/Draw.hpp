#pragma once
#include "Key.hpp"
#include "Fruit.hpp"
#include "Point.hpp"
#include <vector>

template <int W, int H>
class Draw
{

private:
    static constexpr int W_ = W;
    static constexpr int H_ = H;

    int score = 0;
    void draw_pos(int x, int y, const char *s)
    {
        mvaddstr(y + 1, (x + 1) * 2, s);
    }

public:
    Draw() = default;

    void draw(std::vector<Point> snake_points, struct Fruit *fruit, int score)
    {
        //do to remove erase and refresh outside from draw class 
        erase();
        // draw walls
        for (auto x = -1; x <= W; x++)
        {
            draw_pos(x, -1, "##");
            draw_pos(x, H, "##");
        }
        for (auto y = 0; y < H; y++)
        {
            draw_pos(-1, y, "##");
            draw_pos(W, y, "##");
        }
        // draw snake
        // draw head
        draw_pos((snake_points[0]).x, (snake_points[0]).y, "A");
        // draw body
        for (int i = 1; i < snake_points.size(); ++i)
        {
            draw_pos((snake_points[i]).x, (snake_points[i]).y, "*");
        }
        //  draw fruit
        //  just to test - place fruit at 0/0 when it was eaten
        if (!(fruit->pos_x == 0 && fruit->pos_y == 0))
        {
            int x = fruit->pos_x;
            int y = fruit->pos_y;
            draw_pos(x, y, "f");
        }
       

        refresh();
    }
};