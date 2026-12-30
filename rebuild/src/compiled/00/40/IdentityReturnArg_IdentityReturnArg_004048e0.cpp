// CRGBColour::CRGBColour() -- leaves the four bytes as they are
// Leaf: ??0CRGBColour@@QAE@XZ
// Name: FableWin.pdb and Ego_d.pdb. Retail: Fable.exe (TLC, VC7.1) @ 0x004048E0, 3 bytes.
// Written in the class (FableWin.pdb: lib_colour.hpp, line 36), so the unit writes it as a pick-any copy. The linker gave the bytes
// `mov eax,ecx ; ret` to other empty constructors too. 0x00B03CA0 hands its address to the constructor loop of two arrays of three colours.
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"

namespace {
// Fidelity: scaffolding, not retail (never called): an array takes the address of the constructor, so the unit writes it.
CRGBColour* MakeThree()
{
    return new CRGBColour[3];
}
}
