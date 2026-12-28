// std::pair<C3DVector, CCharString>::pair(const C3DVector&, const CCharString&) -- a position and its text (STLport 4.6 _pair.h, stlport/fable_containers.h), explicit instantiation
// Leaf: ??0?$pair@VC3DVector@@VCCharString@@@std@@QAE@ABVC3DVector@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065470C, 41 bytes, thiscall, `ret 8`, compiled for size; two calls, at 0x0064DE90 and 0x0064DFA1 in CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A. Callee: CCharString's copy constructor 0x0099EC30.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The type is that of CDrawMiniMap::RegionExits in Ego_r.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#pragma optimize("s", on)

template std::pair<C3DVector, CCharString>::pair(const C3DVector&, const CCharString&);
