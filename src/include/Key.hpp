#pragma once
#include <ncurses.h> //linux stdin
#include "TypeList.hpp"

enum DIRECTION
{
    NO = 0,
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct KEYPOS
{
    DIRECTION dir = NO;
    bool pressed = false;
};

template <int Up, int Left, int Down, int Right>
class Key
{
public:
    //This class only depends on compile time values
    //No need to instantiate objects
    Key() = delete;

    static constexpr DIRECTION translate(int key_code)
    {
        if (key_code >= 'A' && key_code <= 'Z')
        {
            key_code += 'a' - 'A';
        }
                
        switch (key_code)
        {
            case Up:
                return UP;

            case Left:
                return LEFT;

            case Down:
                return DOWN;

            case Right:
                return RIGHT;

            default:
                return NO;
        }
    }
};

using WASD      = Key<'w', 'a', 's', 'd'>;
using ArrowKeys = Key<KEY_UP, KEY_LEFT, KEY_DOWN, KEY_RIGHT>;
using TFGH      = Key<'t', 'f', 'g', 'h'>;
using IJKL      = Key<'i', 'j', 'k', 'l'>;

using ControlSchemes = TypeList<WASD, ArrowKeys, TFGH, IJKL>;