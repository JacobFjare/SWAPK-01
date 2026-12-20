#pragma once

struct fruitUDL
{
    int val = 0;
    constexpr explicit operator int() const{return val;}

};

constexpr fruitUDL operator"" _fruit(unsigned long long int val) noexcept
{
    return fruitUDL{static_cast<int>(val)};
}