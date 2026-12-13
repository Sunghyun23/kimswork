// Single source for DSP routing and generated UI diagrams. Original, MIT.
#pragma once
namespace ion {
// Original acyclic algorithms, evaluated OP6 -> OP1. Only higher indices modulate lower.
constexpr unsigned edges[8][6]={{2,0,8,0,32,0},{2,4,0,16,32,0},{2,4,8,16,32,0},{2,0,8,16,32,0},{62,0,0,0,0,0},{6,0,0,48,0,0},{0,0,0,0,0,0},{2,0,24,0,32,0}};
constexpr unsigned carriers[8]={21,9,1,5,1,9,63,5};
constexpr const char* algorithms[8]={"THREE PAIRS","TWIN STACKS","SIX STACK","METAL PAIRS","FIVE TO ONE","SPLIT FAN","ADDITIVE","CROSS BODY"};
}
