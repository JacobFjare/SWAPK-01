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
    int offset = 0;
    int score = 0;
    void draw_pos(int x, int y, const char *s)
    {
        mvaddstr(y + 1, (x + 1) * 2, s);
    }

public:
    Draw() = default;
  
    explicit Draw(int xoff)
    :offset(xoff)
    {
        
    }
    
   void draw(std::vector<Point> snake_points, struct Fruit *fruit, int score)
    {
        // draw walls
        for (auto x = -1; x <= W; x++)
        {
            draw_pos(x + offset, -1, "##");
            draw_pos(x + offset, H, "##");
        }
        for (auto y = 0; y < H; y++)
        {
            draw_pos(-1 + offset, y, "##");
            draw_pos(W + offset, y, "##");
        }
        // draw snake
        // draw head
        draw_pos((snake_points[0]).x + offset, (snake_points[0]).y, "A");
        // draw body
        for (int i = 1; i < snake_points.size(); ++i)
        {
            draw_pos((snake_points[i]).x + offset, (snake_points[i]).y, "*");
        }
        // draw fruit
        // just to test - place fruit at 0/0 when it was eaten
        if (!(fruit->pos_x == 0 && fruit->pos_y == 0))
        {
            int x = fruit->pos_x;
            int y = fruit->pos_y;
            draw_pos(x + offset, y, "f");
        }
   
    }
};