#pragma once
#include "Key.hpp"
#include "Fruit.hpp"
#include "Point.hpp"
#include "SnakeList.hpp"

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

    void draw(SnakeList *snake_list, struct Fruit *fruit, int score)
    {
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
        ForwardIterator itr = snake_list->begin();
        // draw head - to do: find out why head doesn't get drawn in first frame
        draw_pos((*itr).x, (*itr).y, "A");
        ++itr;
        // draw body
        while (itr != snake_list->end())
        {
            draw_pos((*itr).x, (*itr).y, "*");
            ++itr;
        }
        //  draw fruit
        //  just to test - place fruit at 0/0 when it was eaten
        if (!(fruit->pos_x == 0 && fruit->pos_y == 0))
        {
            int x = fruit->pos_x;
            int y = fruit->pos_y;
            draw_pos(x, y, "f");
        }
        // draw score
        mvprintw(H + 2, 2, "Score: %d", score);

        refresh();
    }
};