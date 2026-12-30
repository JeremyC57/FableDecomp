// std::fill(int* first, int* last, int const& x) -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAHH@std@@YIXPAH0ABH@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00565A70, 31 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 4`.
// Identity: its two calls stand in std::vector<int>::_M_fill_insert 0x005686C0.
// Body: the STLport 4.6 template of stlport/fable_containers.h, explicitly instantiated for int.
#include "stlport/fable_containers.h"
template void std::fill<int*, int>(int*, int*, int const&);
