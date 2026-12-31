#pragma once

#include <cstddef>
//TypeList

template<typename... Types>
struct TypeList {};

//Count

template<typename List>
struct Count;

template<>
struct Count<TypeList<>>
{
    static constexpr std::size_t value = 0;
};

template<typename Head, typename... Tail>
struct Count<TypeList<Head, Tail...>>
{
    static constexpr std::size_t value =
        1 + Count<TypeList<Tail...>>::value;
};

//TypeAt

template<std::size_t Index, typename List>
struct TypeAt;

template<typename Head, typename... Tail>
struct TypeAt<0, TypeList<Head, Tail...>>
{
    using type = Head;
};

template<std::size_t Index, typename Head, typename... Tail>
struct TypeAt<Index, TypeList<Head, Tail...>>
{
    using type =
        typename TypeAt<Index-1, TypeList<Tail...>>::type;
};