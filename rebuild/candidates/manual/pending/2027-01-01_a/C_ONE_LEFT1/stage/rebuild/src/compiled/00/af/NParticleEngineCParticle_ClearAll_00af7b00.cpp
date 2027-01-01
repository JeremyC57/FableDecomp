// NParticleEngine::CParticle::ClearAll() -- release parent handles and clear every primitive-id group.
// Leaf: ?ClearAll@CParticle@NParticleEngine@@QAEXXZ
// Retail: 0x00AF7B00, 55 bytes, thiscall.
// Identity: FableWin.pdb 02F18EA0; its body clears ParentHandleList then PrimIDList.
// Layout: Ego_r member order and native +0x90/+0x84 accesses agree with the shared header.
// Calls: vector<CEnginePrimitiveHandle>::erase at 00440D70; vector<CArray<long> >::erase at 00AF7910.
// Option S thin row: inline in retail, particle.hpp 159-162 in FableWin.pdb; the unit is the row of ClearParticle 0x00AF5090, which has it in place.
#include "../src/compiled/00/af/NParticleEngineCParticleSystem_ClearParticle_00af5090.cpp"
