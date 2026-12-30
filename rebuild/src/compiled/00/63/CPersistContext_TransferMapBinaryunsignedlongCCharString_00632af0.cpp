// CPersistContext::TransferMap<unsigned long,CCharString>(std::map<unsigned long,CCharString>& value) -- binary-only, unnamed transfer of the UI def's action map: CRC check, then read it from the load stream or write it to the save stream by mode
// Leaf: ??$TransferMap@VCCharString@@K@CPersistContext@@QAEXAAV?$map@KVCCharString@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCCharString@@@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00632AF0, 55 bytes (+ int3 padding), `ret 4` (the map is the only argument).
// Identity: the only caller is the CUIDef def-Transfer 0x00631C60 (call at 0x006320C2) on +0x1A8 = PDB CUIDef::ActionMap,
// a map<unsigned long, CCharString>. Ego_r.pdb's TransferMap<K,V> takes (const char*, map&); this retail instance takes
// only the map and handles only the binary modes, so the name is descriptive (as the landed TransferVectorBinary
// 0x004331F9). The catalog label "CPersistContext_TransferMap_CharStringPair" is descriptive. Twin of 0x006327A0.
// Callees: CPersistContext::CheckCRC 0x00404500 (the pooled empty literal 0x0122D70E), GFSerialiseMapBinaryOut 0x00632B30
// (mode 3) and GFSerialiseMapBinaryIn 0x00632B90 (mode 2), both __fastcall (stream, map).
// Layout: Ego_r.pdb CPersistContext (Mode +0x18, PLoadStream +0x24, PSaveStream +0x28; as the landed 0x004331F9 model).
// Shape: speed TU -- a two-case switch on Mode lowers to `sub eax,2 ; je ; dec eax ; jne`, the mode-3 body laid out first;
// each arm loads the map argument into edx and ends in its own `pop esi ; ret 4`.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY
#include "engine/CPersistContext.h"
template void CPersistContext::TransferMap<CCharString, unsigned long>(std::map<unsigned long, CCharString, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, CCharString> > >&);
