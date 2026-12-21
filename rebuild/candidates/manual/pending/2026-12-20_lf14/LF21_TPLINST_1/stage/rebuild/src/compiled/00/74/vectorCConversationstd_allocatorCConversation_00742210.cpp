// std::vector<CIntelligentPointer<CThingAICreature> >::~vector() -- run each element's virtual destructor, then free the block
// Leaf: ??1?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742210, 50 bytes, thiscall, /O2 (16-byte aligned, `mov edi,edi` loop pad): the destroy loop expanded
//   (`push 0 ; call [eax]` per 8-byte element), then `if (start) free(start)` with `add esp,4`.
// Identity (LF21; was the stand-in ?Destroy@Vec@@QAEXXZ, shared by four rows): FableWin.pdb (one PDB)
//   ??1?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ,
//   the tracker's pdb_spelling. Its only caller, the landed CGameScriptInterface::TeleportAllFollowersToHeroPosition 0x008A7A70 (call
//   0x008A7C55), destroys a local vector<CIntelligentPointer<CThingAICreature> > and binds this spelling here; its own copy of it is
//   comdat_cmp IDENTICAL. Byte twin 0x00440C40 is ~vector<CEnginePrimitiveHandle> by its own callers (the caller decides).
//   The symbol map's ?_Tidy@ CAND is a Dinkumware spelling (not used).
// Shape: the header's STLport ~vector, explicitly instantiated at /O2 (the landed 0x00440C40 form).
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingAICreature;

template std::vector<CIntelligentPointer<CThingAICreature> >::~vector();
