// std::vector<CExplosionRing>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCExplosionRing@@V?$allocator@VCExplosionRing@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3088, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x004E2F56 of this vector; CExplosionDef::operator= 0x004E2ECF calls it for ExplosionRings (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExplosionRing.h"
#pragma optimize("s", on)
template void std::vector<CExplosionRing>::_M_clear();
