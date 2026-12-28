// std::pair<C3DVector, CCharString>::pair(const pair&) -- the vector's three words, then the string's copy constructor (STLport 4.6 _pair.h, stlport/fable_containers.h), explicit instantiation
// Leaf: ??0?$pair@VC3DVector@@VCCharString@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00654DD4, 41 bytes, thiscall, `ret 4`, compiled for size; five calls, among them 0x006555E2 in __uninitialized_copy 0x006555CE and 0x00656F07 in push_back 0x00656EF2. Callee: CCharString's copy constructor 0x0099EC30.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#pragma optimize("s", on)

template std::pair<C3DVector, CCharString>::pair(const std::pair<C3DVector, CCharString>&);
