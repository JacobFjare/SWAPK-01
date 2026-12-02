#pragma once
#include <boost/assert.hpp>
#include <concepts>

template <std::integral NumberOfPlayer, NumberOfPlayer Count>
class Key
{
    //metaprogramming check for 1 minimum player and whole number
    static_assert(Count >= 1, "Atleast 1 player must be present");
    private:
    static constexpr NumberOfPlayer Count_ = Count;

    public:
    Key() = default;
    
};