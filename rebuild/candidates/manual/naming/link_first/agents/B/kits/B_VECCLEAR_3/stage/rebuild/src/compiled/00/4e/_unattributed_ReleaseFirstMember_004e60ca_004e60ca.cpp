// std::vector<CEngineGraphic>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCEngineGraphic@@V?$allocator@VCEngineGraphic@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E60CA, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x004E5F70 of this vector; CReplaceableMeshDef::Copy 0x004E5F51 calls it for Meshes.Vector (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineGraphic.h"
#pragma optimize("s", on)
template void std::vector<CEngineGraphic>::_M_clear();
