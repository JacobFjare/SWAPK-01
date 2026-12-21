#pragma once
#include <boost/assert.hpp>
#include <concepts>
#include <ncurses.h> //linux stdin

enum DIRECTION
{
    NO = 0,
    UP,
    DOWN,
    LEFT,
    RIGHT
};
enum PLAYERBASE
{
    NONE = 0,
    PlayerONE,
    PlayerTWO,
    PlayerTHREE,
    PlayerFour
};

struct KEYPOS
{
    DIRECTION dir;
    int playerID = 0;
    bool pressed = false;
};
//constants to determine which input for the player
constexpr int WASD = 1;
constexpr int ARROW_KEYS = 2;
template <std::integral NumberOfPlayer, NumberOfPlayer Count>
class Key
{
    // metaprogramming check for 1 minimum player and whole number
    static_assert(Count >= 1, "Atleast 1 player must be present");

private:
    static constexpr NumberOfPlayer Count_ = Count;

public:
    Key() = default;

    KEYPOS KeySTM()
    {
        KEYPOS pos{NO,NONE,false};
        //nodelay(stdscr, TRUE); // non blocking
        keypad(stdscr, TRUE);  //normally special keys turned off. now on.
        int ch = getch();      // returns an integer corresponding to the key pressed
        if (ch == ERR)
        { // something went wrong
            pos.pressed = false;
            return pos; // no move request
        }
        flushinp();
        pos.playerID = NONE; // initial default. gets overridden if needed
        if constexpr(Count_ == WASD)         // constxpr 
            {
                
        switch (ch)
        {
            
            case 'w':
            case 'W':
                pos.dir = UP;
                pos.playerID = PlayerONE;
                pos.pressed = true;
                break;
            case 'a':
            case 'A':
                pos.dir = LEFT;
                pos.playerID = PlayerONE;
                pos.pressed = true;
                break;
            case 's':
            case 'S':
                pos.dir = DOWN;
                pos.playerID = PlayerONE;
                pos.pressed = true;
                break;
            case 'd':
            case 'D':
                pos.dir = RIGHT;
                pos.playerID = PlayerONE;
                pos.pressed = true;
                break;
            default:
                pos.pressed = false;
                pos.dir = NO;
            }
        }

        // metaprogramming for multiplayer
        if constexpr (Count_ == ARROW_KEYS)
        {
            pos.pressed = true;
            // arrow keys implementation
            switch (ch)
            {
            case KEY_UP:
                pos.dir = UP;
                pos.playerID = PlayerTWO;
                pos.pressed = true;
                break;
            case KEY_LEFT:
                pos.dir = LEFT;
                pos.playerID = PlayerTWO;
                pos.pressed = true;
                break;
            case KEY_DOWN:
                pos.dir = DOWN;
                pos.playerID = PlayerTWO;
                pos.pressed = true;
                break;
            case KEY_RIGHT:
                pos.dir = RIGHT;
                pos.playerID = PlayerTWO;
                pos.pressed = true;
                break;
             default:
                pos.pressed = false;
                pos.dir = NO;
            
            }
             
        }

        // extend the player base if needed
       
        // returning an update position and player id if needed
        return pos;
    }
};