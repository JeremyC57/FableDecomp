// CPersistContext::TransferMap<ETableSprites,long>(std::map<ETableSprites,long>& value) -- binary-only, unnamed transfer of the UI def's sprite map: CRC check, then read it from the load stream or write it to the save stream by mode
// Leaf: ??$TransferMap@JW4ETableSprites@NUISystem@@@CPersistContext@@QAEXAAV?$map@W4ETableSprites@NUISystem@@JU?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006327A0, 55 bytes (+ int3 padding), `ret 4` (the map is the only argument).
// Identity: the only caller is the CUIDef def-Transfer 0x00631C60 (call at 0x00631CD8) on +0x64 = PDB CUIDef::Sprites, a
// map<NUISystem::ETableSprites, long>. Ego_r.pdb's TransferMap<K,V> takes (const char*, map&); this retail instance takes
// only the map and handles only the binary modes, so the name is descriptive (as the landed TransferVectorBinary
// 0x004331F9). The catalog label "CPersistContext_TransferList_CrimeOpinion" is propagated and wrong.
// Callees: CPersistContext::CheckCRC 0x00404500 (the pooled empty literal 0x0122D70E), GFSerialiseMapBinaryOut 0x006327E0
// (mode 3) and GFSerialiseMapBinaryIn 0x00632830 (mode 2), both __fastcall (stream, map).
// Layout: Ego_r.pdb CPersistContext (Mode +0x18, PLoadStream +0x24, PSaveStream +0x28; as the landed 0x004331F9 model).
// Shape: speed TU -- a two-case switch on Mode lowers to `sub eax,2 ; je ; dec eax ; jne`, the mode-3 body laid out first;
// each arm loads the map argument into edx and ends in its own `pop esi ; ret 4`.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY
#include "engine/CPersistContext.h"
namespace NUISystem { enum ETableSprites; }
template void CPersistContext::TransferMap<long, NUISystem::ETableSprites>(std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites>, std::allocator<std::pair<const NUISystem::ETableSprites, long> > >&);
