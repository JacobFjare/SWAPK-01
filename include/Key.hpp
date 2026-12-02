#pragma once
#include <boost/assert.hpp>
#include <concepts>
#include <ncurses.h>    //linux stdin


enum DIRECTION { NONE = 0, UP, DOWN, LEFT, RIGHT };


struct KEYPOS
{
    DIRECTION dir = 0;
    int playerID = 0;
};


template <std::integral NumberOfPlayer, NumberOfPlayer Count>
class Key
{
    //metaprogramming check for 1 minimum player and whole number
    static_assert(Count >= 1, "Atleast 1 player must be present");
    private:
    static constexpr NumberOfPlayer Count_ = Count;
    KEYPOS positionAndID;

    public:
    Key() = default;

    KEYPOS KeySTM()
    {
        KEYPOS pos;
        nodelay(stdscr, TRUE);  //non blocking 
        int ch = getch();
        if(ch != ERR) {     //something went wrong
            // to do
        }

        switch(ch)
        {
            case 'w': case 'W':
                pos.dir = UP;
                pos.playerID = 1;
                break;
            case 'a': case 'A':
                pos.dir = LEFT;
                pos.playerID = 1;
                break;
            case 's': case 'S':
                pos.dir = DOWN;
                pos.playerID = 1;
                break;
            case 'd': case 'D':
                pos.dir = RIGHT;
                pos.playerID = 1;
                break;
        }
            //metaprogramming for multipler
            if constexpr (Count_ >= 2) 
            {
                //arrow keys implementation
                switch(ch)
                {
                    case KEY_UP: 
                    pos.
                }
            }
            

        }
    }
    
};