// std::vector<CEngineTextureDecal>::_M_clear() -- STLport 4.6: destroy every decal (its blend list frees its block), then free the own block
// Leaf: ?_M_clear@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B1C0, 58 bytes, thiscall.
// Identity: called by vector<CEngineTextureDecal>::_M_insert_overflow 0x0070B240 and operator= 0x0077B860.
// Callee: free 0x00BFEA14 (both levels; the blends need no destructor call).
#include "engine/CEngineTextureDecal.h"
template void std::vector<CEngineTextureDecal>::_M_clear();
