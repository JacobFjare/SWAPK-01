#pragma once

struct fruitUDL
{
    int val = 0;
    constexpr explicit operator int() const{return val;}
    constexpr fruitUDL operator+= (fruitUDL x) noexcept
    {
        val += x.val;
        return *this;
    }

};

constexpr fruitUDL operator"" _fruit(unsigned long long int val) noexcept
{
    return fruitUDL{static_cast<int>(val)};
}

constexpr fruitUDL UDLPRINT(int y) noexcept
{
    return fruitUDL{y};
}