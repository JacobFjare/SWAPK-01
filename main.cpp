#include <iostream>
#include "include/Key.hpp"
#include "include/Draw.hpp"
int main () {
    Key<int,1> key;
    std::cout << "We Love Cpp!" << std::endl;

    initscr();
    noecho();
    curs_set(0);
    Draw drawer;
    std::vector<Draw::Point> snake;
    snake.push_back({5, 5});   // head 
    snake.push_back({4, 5});
    snake.push_back({3, 5});   // tail

    Draw::Point Fruit{10,8};

    drawer.draw(snake,Fruit, 0);
    struct KEYPOS m;


    //m = key.KeySTM();
    getch();
    endwin();
    return 0;
}