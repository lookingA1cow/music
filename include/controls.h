#pragma once
#include <iostream>

enum class command { next, prev, toggleState, shuffle, exit };

void Choice();
std::istream &operator>>(std::istream &in, command &c);
