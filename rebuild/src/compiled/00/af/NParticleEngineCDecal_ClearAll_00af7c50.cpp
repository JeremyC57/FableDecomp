// NParticleEngine::CDecal::ClearAll() -- release parent handles and clear every primitive-id group.
// Leaf: ?ClearAll@CDecal@NParticleEngine@@QAEXXZ
// Retail: 0x00AF7C50, 37 bytes, thiscall.
// Identity: FableWin.pdb 02F19740; its body clears ParentHandleList then PrimIDList.
// Layout: Ego_r member order and native +0x68/+0x5c accesses agree with the shared header.
// Calls: vector<CEnginePrimitiveHandle>::erase at 00440D70; vector<CArray<long> >::erase at 00AF7910.
// Option S thin row: inline in retail, decal.hpp 117-120 in FableWin.pdb; the unit is the row of ClearDecal 0x00AF5430, which has it in place.
#include "../src/compiled/00/af/NParticleEngineCParticleSystem_ClearDecal_00af5430.cpp"
