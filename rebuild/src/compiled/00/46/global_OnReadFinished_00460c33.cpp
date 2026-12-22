// std::vector<CSoundBankEntry>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00460C33, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x00460ACA of this vector, which CSoundDef::operator= 0x00460A61 calls for SoundBankEntries (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)
template void std::vector<CSoundBankEntry>::_M_clear();
