#include "Key.hpp"
#include <vector>

class Draw
{

    
    private:
    static constexpr int W = 20;
    static constexpr int H = 20;

    int score = 0;
    void draw_pos(int x, int y, const char* s)
    {
        mvaddstr(y+1, (x+1)*2, s);
    }

    struct Fruit;
    public:
    Draw() = default;
        struct Point {int x, y;};


    void draw(const std::vector<Point> Snake, Point Fruit, int score)
    {
        erase();
        for(auto x = -1; x <= W; x++ )
        {
            draw_pos(x, -1, "##"); 
            draw_pos(x, H, "##");
        }
        for(auto y = 0; y < H; y++)
        {
            draw_pos(-1, y, "##"); 
            draw_pos(W, y, "##");        }

        for(const auto & p : Snake)
        {
            draw_pos(p.x,p.y, "*");
        }

        draw_pos(Fruit.x, Fruit.y, "f");

        draw_pos(Snake.front().x,Snake.front().y,"A");

        mvprintw(H+2, 2, "Score: %d", score);

        refresh();
    }
};