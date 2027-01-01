#include "include/TypeList.hpp"
#include <type_traits>

using Example = TypeList<int, double, char>;

static_assert(Count<TypeList<>>::value == 0);
static_assert(Count<Example>::value == 3);

static_assert(std::is_same_v<TypeAt<0, Example>::type, int>);
static_assert(std::is_same_v<TypeAt<1, Example>::type, double>);
static_assert(std::is_same_v<TypeAt<2, Example>::type, char>);