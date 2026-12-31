#include "include/Key.hpp"

static_assert(WASD::translate('t') == NO);
static_assert(WASD::translate('W') == UP);
static_assert(WASD::translate('w') == UP);
static_assert(ArrowKeys::translate(KEY_LEFT) == LEFT);
static_assert(TFGH::translate('g') == DOWN);
static_assert(IJKL::translate('l') == RIGHT);

static_assert(Count<ControlSchemes>::value == 4);

using PlayerThreeControls = TypeAt<2, ControlSchemes>::type;
static_assert(PlayerThreeControls::translate('t') == UP);