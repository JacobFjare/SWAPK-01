#pragma once
#include "Key.hpp"
#include "Fruit.hpp"
#include "Point.hpp"
#include <deque>


template<int W, int H>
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
<<<<<<< HEAD
    
    
    void draw(const std::deque<Point> &snake_body, struct Fruit *fruit, int score)
    {
        //do to remove erase and refresh outside from draw class 
        erase();
=======
    explicit Draw(int xoff)
    :offset(xoff)
    {
        
    }
    
    void draw(const std::deque<Point> &snake_body, struct Fruit *fruit, int score)
    {
>>>>>>> feature/draw-multi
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
        for (const auto &p : snake_body)
        {
            draw_pos(p.x + offset, p.y, "*");
        }
        draw_pos(snake_body.front().x  + offset, snake_body.front().y, "A");
        // draw fruit
        // just to test - place fruit at 0/0 when it was eaten
        if (!(fruit->pos_x == 0 && fruit->pos_y == 0))
        {
            int x = fruit->pos_x;
            int y = fruit->pos_y;
            draw_pos(x + offset, y, "f");
        }
<<<<<<< HEAD
       
=======
        
>>>>>>> feature/draw-multi

   
    }
};